import React, { useState, useEffect } from 'react';
import Header from './components/Header';
import TelemetryGauges from './components/TelemetryGauges';
import WarningsBanner from './components/WarningsBanner';
import CameraStream from './components/CameraStream';
import GpsMap from './components/GpsMap';
import SensorHealth from './components/SensorHealth';

export default function App() {
  const [activeTab, setActiveTab] = useState('overview');
  const [telemetry, setTelemetry] = useState({
    speedKmh: 54.2,
    rpm: 2350,
    lidarDistM: 8.4,
    riskScore: 24.5,
    lat: 15.3647,
    lng: 75.1240,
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
    fps: 30.0,
    systemLoad: 28.4,
    temp: 42.5,
  });

  useEffect(() => {
    const interval = setInterval(() => {
      setTelemetry((prev) => ({
        ...prev,
        speedKmh: +(52 + Math.sin(Date.now() / 1000) * 8).toFixed(1),
        rpm: Math.round(2200 + Math.sin(Date.now() / 1000) * 300),
        lidarDistM: +(7.5 + Math.sin(Date.now() / 1500) * 3).toFixed(1),
        riskScore: +(20 + Math.sin(Date.now() / 800) * 15).toFixed(1),
        lat: +(15.3647 + Math.sin(Date.now() / 5000) * 0.001).toFixed(5),
        lng: +(75.1240 + Math.cos(Date.now() / 5000) * 0.001).toFixed(5),
      }));
    }, 100);

    return () => clearInterval(interval);
  }, []);

  const tabs = [
    { id: 'overview', label: 'Overview' },
    { id: 'camera', label: 'Live Camera' },
    { id: 'alerts', label: 'ADAS Alerts' },
    { id: 'map', label: 'Map Navigation' },
    { id: 'vehicle', label: 'Vehicle Health' },
    { id: 'sensors', label: 'Sensor Health' },
    { id: 'replay', label: 'Replay Drive' },
    { id: 'logs', label: 'ROS Logs' },
    { id: 'calibration', label: 'Calibration' },
    { id: 'settings', label: 'Settings' },
  ];

  return (
    <div className="min-h-screen bg-slate-950 text-slate-100 flex flex-col p-4 gap-4 max-w-[1920px] mx-auto font-sans">
      <Header />

      {/* Navigation Tab Bar */}
      <div className="flex gap-2 border-b border-slate-800 pb-2 overflow-x-auto">
        {tabs.map((tab) => (
          <button
            key={tab.id}
            onClick={() => setActiveTab(tab.id)}
            className={`px-4 py-2 rounded-lg font-medium text-sm transition-all whitespace-nowrap ${
              activeTab === tab.id
                ? 'bg-cyan-600 text-white shadow-lg shadow-cyan-600/30'
                : 'bg-slate-900 text-slate-400 hover:text-slate-200 hover:bg-slate-800'
            }`}
          >
            {tab.label}
          </button>
        ))}
      </div>

      <WarningsBanner alert={activeWarning} />

      {/* Tab Content Rendering */}
      {activeTab === 'overview' && (
        <div className="grid grid-cols-1 lg:grid-cols-12 gap-4 flex-1">
          <div className="lg:col-span-7 flex flex-col gap-4">
            <CameraStream />
            <TelemetryGauges telemetry={telemetry} />
          </div>
          <div className="lg:col-span-5 flex flex-col gap-4">
            <GpsMap lat={telemetry.lat} lng={telemetry.lng} />
            <SensorHealth health={sensorHealth} />
          </div>
        </div>
      )}

      {activeTab === 'camera' && (
        <div className="flex flex-col gap-4">
          <CameraStream />
        </div>
      )}

      {activeTab === 'alerts' && (
        <div className="bg-slate-900 p-6 rounded-xl border border-slate-800 flex flex-col gap-3">
          <h2 className="text-xl font-bold text-cyan-400">ADAS Event Log History</h2>
          <div className="space-y-2">
            <div className="p-3 bg-red-950/40 border border-red-800/50 rounded-lg text-red-300 text-sm">
              [14:22:05] FCW: Vehicle detected 4.2m ahead (TTC 1.8s) — Warning Triggered
            </div>
            <div className="p-3 bg-amber-950/40 border border-amber-800/50 rounded-lg text-amber-300 text-sm">
              [14:20:12] POTHOLE: Depth 8cm, Severity 7.2/10 detected at 52 km/h
            </div>
            <div className="p-3 bg-blue-950/40 border border-blue-800/50 rounded-lg text-blue-300 text-sm">
              [14:18:40] LDW: Vehicle boundary offset -0.32m left — LKA Recommendation
            </div>
          </div>
        </div>
      )}

      {activeTab === 'map' && (
        <div className="h-[600px] bg-slate-900 rounded-xl border border-slate-800 overflow-hidden">
          <GpsMap lat={telemetry.lat} lng={telemetry.lng} />
        </div>
      )}

      {activeTab === 'vehicle' && (
        <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
          <div className="bg-slate-900 p-6 rounded-xl border border-slate-800">
            <div className="text-slate-400 text-sm">Speed</div>
            <div className="text-4xl font-bold text-cyan-400">{telemetry.speedKmh} km/h</div>
          </div>
          <div className="bg-slate-900 p-6 rounded-xl border border-slate-800">
            <div className="text-slate-400 text-sm">Engine RPM</div>
            <div className="text-4xl font-bold text-emerald-400">{telemetry.rpm} RPM</div>
          </div>
          <div className="bg-slate-900 p-6 rounded-xl border border-slate-800">
            <div className="text-slate-400 text-sm">Coolant Temp</div>
            <div className="text-4xl font-bold text-amber-400">{telemetry.coolantTemp} °C</div>
          </div>
        </div>
      )}

      {activeTab === 'sensors' && <SensorHealth health={sensorHealth} />}

      {['replay', 'logs', 'calibration', 'settings'].includes(activeTab) && (
        <div className="bg-slate-900 p-8 rounded-xl border border-slate-800 text-center text-slate-400">
          <h3 className="text-lg font-semibold text-slate-200 uppercase tracking-wide">
            RoadEye v2 {tabs.find((t) => t.id === activeTab)?.label} Module Active
          </h3>
          <p className="text-sm mt-2">Connected via ROS2 bridge / WebSockets at ws://localhost:9090</p>
        </div>
      )}
    </div>
  );
}
