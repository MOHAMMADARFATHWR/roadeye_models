import React from 'react';
import { Cpu, CheckCircle2, AlertCircle, HardDrive } from 'lucide-react';

export default function SensorHealth({ health }) {
  const sensors = [
    { name: 'ESP32 CAM (640x480)', status: health.camera },
    { name: 'TFMini / LD06 LiDAR', status: health.lidar },
    { name: 'NEO-6M GPS Module', status: health.gps },
    { name: 'MPU6050 6-DOF IMU', status: health.imu },
    { name: 'ELM327 OBD-II Interface', status: health.obd },
    { name: 'SIM800L GSM Emergency', status: health.gsm },
  ];

  return (
    <div className="glass-panel rounded-2xl p-4 border border-slate-800 flex flex-col gap-3 flex-1">
      <div className="flex items-center justify-between">
        <div className="flex items-center gap-2 text-sm font-semibold text-white">
          <Cpu className="w-4 h-4 text-cyan-400" />
          <span>ESP32 SENSOR HUB & SYSTEM HEALTH MATRIX</span>
        </div>
        <span className="text-xs font-mono text-emerald-400">HEALTH: 100%</span>
      </div>

      <div className="grid grid-cols-2 gap-2">
        {sensors.map((s, i) => (
          <div key={i} className="bg-slate-900/80 border border-slate-800/80 p-2.5 rounded-xl flex items-center justify-between">
            <span className="text-xs font-mono text-slate-300">{s.name}</span>
            {s.status ? (
              <CheckCircle2 className="w-4 h-4 text-emerald-400" />
            ) : (
              <AlertCircle className="w-4 h-4 text-rose-500" />
            )}
          </div>
        ))}
      </div>

      <div className="mt-auto pt-2 border-t border-slate-800/80 grid grid-cols-3 gap-2 text-center font-mono text-xs text-slate-400">
        <div>
          <span className="block text-[10px] text-slate-500">SYSTEM LOAD</span>
          <span className="text-cyan-400 font-bold">{health.systemLoad}%</span>
        </div>
        <div>
          <span className="block text-[10px] text-slate-500">SYSTEM TEMP</span>
          <span className="text-amber-400 font-bold">{health.temp}°C</span>
        </div>
        <div>
          <span className="block text-[10px] text-slate-500">PERCEPTION FPS</span>
          <span className="text-emerald-400 font-bold">{health.fps}</span>
        </div>
      </div>
    </div>
  );
}
