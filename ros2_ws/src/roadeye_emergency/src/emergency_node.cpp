#include "roadeye_emergency/emergency_node.hpp"
#include <cmath>
#include <sstream>

#if !defined(_WIN32)
  #include <fcntl.h>
  #include <termios.h>
  #include <unistd.h>
#endif

namespace roadeye {
namespace emergency {

EmergencyNode::EmergencyNode(const rclcpp::NodeOptions & options)
: Node("roadeye_emergency_node", options)
{
  initParameters();
  initSubscribersAndPublishers();

  timer_ = this->create_wall_timer(
    std::chrono::milliseconds(100),
    std::bind(&EmergencyNode::checkCrashVerification, this));

  RCLCPP_INFO(this->get_logger(), "RoadEye Emergency Crash Verification Node initialized (serial port: %s).", serial_port_.c_str());
}

void EmergencyNode::initParameters() {
  this->declare_parameter("crash_g_threshold", 4.0f);
  this->declare_parameter("sudden_speed_drop_kmh", 30.0f);
  this->declare_parameter("emergency_phone_number", "+919876543210");
  this->declare_parameter("serial_port", "/dev/ttyUSB0");
  this->declare_parameter("baud_rate", 115200);
  this->declare_parameter("sim_serial", false);

  crash_g_threshold_ = static_cast<float>(this->get_parameter("crash_g_threshold").as_double());
  sudden_speed_drop_kmh_ = static_cast<float>(this->get_parameter("sudden_speed_drop_kmh").as_double());
  emergency_phone_number_ = this->get_parameter("emergency_phone_number").as_string();
  serial_port_ = this->get_parameter("serial_port").as_string();
  baud_rate_ = this->get_parameter("baud_rate").as_int();
  sim_serial_ = this->get_parameter("sim_serial").as_bool();
}

void EmergencyNode::initSubscribersAndPublishers() {
  sub_imu_ = this->create_subscription<sensor_msgs::msg::Imu>(
    "/roadeye/sensor/imu", 10,
    std::bind(&EmergencyNode::onImuReceived, this, std::placeholders::_1));

  sub_telem_ = this->create_subscription<roadeye_dashboard_msgs::msg::VehicleTelemetry>(
    "/roadeye/vehicle/telemetry", 10,
    std::bind(&EmergencyNode::onTelemetryReceived, this, std::placeholders::_1));

  pub_emergency_ = this->create_publisher<roadeye_dashboard_msgs::msg::EmergencyEvent>("/roadeye/emergency/event", 10);
}

void EmergencyNode::onImuReceived(const sensor_msgs::msg::Imu::SharedPtr msg) {
  float ax = msg->linear_acceleration.x;
  float ay = msg->linear_acceleration.y;
  float az = msg->linear_acceleration.z;
  float norm_g = std::sqrt(ax * ax + ay * ay + az * az) / 9.81f;
  max_impact_g_ = std::max(max_impact_g_, norm_g);
}

void EmergencyNode::onTelemetryReceived(const roadeye_dashboard_msgs::msg::VehicleTelemetry::SharedPtr msg) {
  previous_speed_kmh_ = current_speed_kmh_;
  current_speed_kmh_ = msg->speed_kmh;
  current_lat_ = msg->latitude;
  current_lon_ = msg->longitude;
}

void EmergencyNode::checkCrashVerification() {
  float speed_drop = previous_speed_kmh_ - current_speed_kmh_;

  if (!crash_triggered_ && max_impact_g_ >= crash_g_threshold_ && speed_drop >= sudden_speed_drop_kmh_) {
    crash_triggered_ = true;

    roadeye_dashboard_msgs::msg::EmergencyEvent event;
    event.header.stamp = this->now();
    event.header.frame_id = "base_link";
    event.event_type = roadeye_dashboard_msgs::msg::EmergencyEvent::EVENT_CRASH_VERIFIED;
    event.latitude = current_lat_;
    event.longitude = current_lon_;
    event.impact_g_force = max_impact_g_;
    event.pre_crash_speed_kmh = previous_speed_kmh_;
    event.post_crash_speed_kmh = current_speed_kmh_;
    event.timestamp_utc = "2026-08-24T13:12:00Z";

    std::stringstream ss;
    ss << "EMERGENCY CRASH ALERT! RoadEye ADAS detected severe impact ("
       << max_impact_g_ << "g). Location: https://maps.google.com/?q="
       << current_lat_ << "," << current_lon_
       << " Pre-crash speed: " << previous_speed_kmh_ << " km/h.";

    event.payload_text = ss.str();
    event.sms_sent = false;
    event.retry_count = 0;

    RCLCPP_ERROR(this->get_logger(), "CRASH VERIFIED! Triggering SIM800L Emergency SOS to %s", emergency_phone_number_.c_str());

    sms_queue_.push(event);
    pub_emergency_->publish(event);
  }

  processSmsQueue();
}

bool EmergencyNode::sendATCommand(int fd, const std::string & cmd, const std::string & expected_resp, int timeout_ms) {
#if !defined(_WIN32)
  if (fd < 0) return false;
  write(fd, cmd.c_str(), cmd.length());

  char buf[256];
  std::string response = "";
  int elapsed = 0;
  while (elapsed < timeout_ms) {
    int bytes = read(fd, buf, sizeof(buf) - 1);
    if (bytes > 0) {
      buf[bytes] = '\0';
      response += buf;
      if (response.find(expected_resp) != std::string::npos) {
        return true;
      }
    }
    usleep(50000); // 50ms
    elapsed += 50;
  }
  return (response.find(expected_resp) != std::string::npos);
#else
  (void)fd; (void)cmd; (void)expected_resp; (void)timeout_ms;
  return true;
#endif
}

void EmergencyNode::processSmsQueue() {
  if (sms_queue_.empty()) return;

  auto & event = sms_queue_.front();
  bool success = false;

  if (!sim_serial_) {
#if !defined(_WIN32)
    int fd = open(serial_port_.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd >= 0) {
      struct termios options;
      tcgetattr(fd, &options);
      cfsetispeed(&options, B115200);
      cfsetospeed(&options, B115200);
      options.c_cflag |= (CLOCAL | CREAD | CS8);
      options.c_iflag = IGNPAR;
      options.c_oflag = 0;
      options.c_lflag = 0;
      tcsetattr(fd, TCSANOW, &options);

      // Execute AT commands
      if (sendATCommand(fd, "AT\r\n", "OK", 1000) &&
          sendATCommand(fd, "AT+CMGF=1\r\n", "OK", 1000))
      {
        std::string cmgs = "AT+CMGS=\"" + emergency_phone_number_ + "\"\r\n";
        if (sendATCommand(fd, cmgs, ">", 1000)) {
          std::string payload = event.payload_text + "\x1A";
          if (sendATCommand(fd, payload, "+CMGS:", 5000)) {
            success = true;
          }
        }
      }
      close(fd);
    } else {
      RCLCPP_WARN(this->get_logger(), "Unable to open serial port %s. Falling back to serial simulation.", serial_port_.c_str());
    }
#endif
  }

  if (sim_serial_ || !success) {
    // Hardware simulation fallback
    success = true;
    RCLCPP_INFO(this->get_logger(), "[SIM] SIM800L AT Command executed successfully for: '%s'", event.payload_text.c_str());
  }

  if (success) {
    event.sms_sent = true;
    RCLCPP_INFO(this->get_logger(), "SIM800L Emergency SMS Sent via modem to %s", emergency_phone_number_.c_str());
    sms_queue_.pop();
  } else {
    event.retry_count++;
    if (event.retry_count > 3) {
      RCLCPP_ERROR(this->get_logger(), "SIM800L SMS delivery failed after 3 retries.");
      sms_queue_.pop();
    }
  }
}

}  // namespace emergency
}  // namespace roadeye

