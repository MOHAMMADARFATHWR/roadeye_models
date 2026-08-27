import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node  # type: ignore

def generate_launch_description():
    use_sim_camera = LaunchConfiguration('use_sim_camera', default='true')
    use_sim_fallback = LaunchConfiguration('use_sim_fallback', default='true')
    sim_serial = LaunchConfiguration('sim_serial', default='false')
    serial_port = LaunchConfiguration('serial_port', default='/dev/ttyUSB0')
    udp_auth_token = LaunchConfiguration('udp_auth_token', default='ROADEYE_AUTH_KEY_2026_x89f')

    return LaunchDescription([
        DeclareLaunchArgument('use_sim_camera', default_value='true', description='Use synthetic camera stream'),
        DeclareLaunchArgument('use_sim_fallback', default_value='true', description='Enable fallback simulation when hardware drops'),
        DeclareLaunchArgument('sim_serial', default_value='false', description='Simulate serial GSM AT commands'),
        DeclareLaunchArgument('serial_port', default_value='/dev/ttyUSB0', description='Hardware serial port for SIM800L'),
        DeclareLaunchArgument('udp_auth_token', default_value='ROADEYE_AUTH_KEY_2026_x89f', description='UDP telemetry authentication token'),

        # Sensor Bridge Node
        Node(
            package='roadeye_sensor_bridge',
            executable='sensor_bridge_node',
            name='roadeye_sensor_bridge',
            output='screen',
            parameters=[{
                'use_sim_fallback': use_sim_fallback,
                'udp_port': 8888,
                'udp_auth_token': udp_auth_token
            }]
        ),

        # Perception Node
        Node(
            package='roadeye_perception',
            executable='perception_node',
            name='roadeye_perception',
            output='screen',
            parameters=[{
                'model_det_path': 'models/detection/yolo26n_indian_road_best.onnx',
                'model_seg_path': 'models/segmentation/yolo11m-road-seg.onnx',
                'model_pothole_path': 'models/pothole/pothole-detection-yolov8.onnx',
                'model_depth_path': 'models/depth/unet_depthwise_nano_best.onnx',
                'conf_threshold': 0.4,
                'use_sim_camera': use_sim_camera
            }]
        ),

        # Sensor Fusion Node
        Node(
            package='roadeye_sensor_fusion',
            executable='fusion_node',
            name='roadeye_sensor_fusion',
            output='screen',
            parameters=[{'weight_camera': 0.4, 'weight_lidar': 0.6}]
        ),

        # Decision Engine Node
        Node(
            package='roadeye_decision_node',
            executable='decision_node',
            name='roadeye_decision_node',
            output='screen',
            parameters=[{
                'fcw_ttc_threshold_sec': 2.5,
                'aeb_rec_ttc_threshold_sec': 1.2,
                'ldw_lane_offset_threshold_m': 0.55,
                'allow_simulated_safety_actuation': False
            }]
        ),

        # Emergency Crash Handler Node
        Node(
            package='roadeye_emergency',
            executable='emergency_node',
            name='roadeye_emergency',
            output='screen',
            parameters=[{
                'crash_g_threshold': 4.0,
                'emergency_phone_number': '+919876543210',
                'serial_port': serial_port,
                'sim_serial': sim_serial
            }]
        ),

        # Vehicle Interface & Autoware Bridge
        Node(
            package='roadeye_vehicle_interface',
            executable='vehicle_interface_node',
            name='roadeye_vehicle_interface',
            output='screen',
            parameters=[{
                'camera_x_offset': 1.5,
                'camera_y_offset': 0.0,
                'camera_z_offset': 1.2,
                'lidar_x_offset': 1.8,
                'lidar_y_offset': 0.0,
                'lidar_z_offset': 0.4,
                'imu_x_offset': 0.5,
                'imu_y_offset': 0.0,
                'imu_z_offset': 0.3
            }]
        ),
    ])
