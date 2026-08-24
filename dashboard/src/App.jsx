import React, { useState, useEffect } from 'react';
import Header from './components/Header';
import TelemetryGauges from './components/TelemetryGauges';
import WarningsBanner from './components/WarningsBanner';
import CameraStream from './components/CameraStream';
import GpsMap from './components/GpsMap';
import SensorHealth from './components/SensorHealth';

export default function App() {
  const [telemetry, setTelemetry] = useState({
    speedKmh: 54.2,
    rpm: 2350,
    lidarDistM: 8.4,
    riskScore: 24.5,
    lat: 28.6139,
    lng: 77.2090,
    coolantTemp: 88,
    batteryVolt: 13.8,
  });

  const [activeWarning, setActiveWarning] = useState({
    type: 'POTHOLE_AHEAD',
    severity: 2,
    message: 'POTHOLE DETECTED 6.2M AHEAD — REDUCE SPEED',
    timeToCollision: 3.4,
    distanceToTarget: 6.2,
  });

  const [sensorHealth, setSensorHealth] = useState({
    camera: true,
    lidar: true,
    gps: true,
    imu: true,
    obd: true,
    gsm: true,
    fps: 24.8,
    systemLoad: 34.2,
    temp: 45.1,
  });

  // Simulated live telemetry loop
  useEffect(() => {
    const interval = setInterval(() => {
      setTelemetry((prev) => ({
        ...prev,
        speedKmh: +(52 + Math.sin(Date.now() / 1000) * 8).toFixed(1),
        rpm: Math.round(2200 + Math.sin(Date.now() / 1000) * 300),
        lidarDistM: +(7.5 + Math.sin(Date.now() / 1500) * 3).toFixed(1),
        riskScore: +(20 + Math.sin(Date.now() / 800) * 15).toFixed(1),
        lat: +(28.6139 + Math.sin(Date.now() / 5000) * 0.001).toFixed(5),
        lng: +(77.2090 + Math.cos(Date.now() / 5000) * 0.001).toFixed(5),
      }));
    }, 100);

    return () => clearInterval(interval);
  }, []);

  return (
    <div className="min-h-screen bg-darkbg text-slate-100 flex flex-col p-4 gap-4 max-w-[1920px] mx-auto">
      <Header />

      <WarningsBanner alert={activeWarning} />

      <div className="grid grid-cols-1 lg:grid-cols-12 gap-4 flex-1">
        {/* Left Column: Live Camera & Video Perception Feed */}
        <div className="lg:col-span-7 flex flex-col gap-4">
          <CameraStream />
          <TelemetryGauges telemetry={telemetry} />
        </div>

        {/* Right Column: Interactive Map & Sensor Matrix */}
        <div className="lg:col-span-5 flex flex-col gap-4">
          <GpsMap lat={telemetry.lat} lng={telemetry.lng} />
          <SensorHealth health={sensorHealth} />
        </div>
      </div>
    </div>
  );
}
