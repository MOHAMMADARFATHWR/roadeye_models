import React from 'react';
import { Gauge, Activity, Navigation, Zap } from 'lucide-react';

export default function TelemetryGauges({ telemetry }) {
  const { speedKmh, rpm, lidarDistM, riskScore, coolantTemp, batteryVolt } = telemetry;

  return (
    <div className="grid grid-cols-2 md:grid-cols-4 gap-4">
      {/* Speed Gauge */}
      <div className="glass-panel p-4 rounded-2xl flex flex-col justify-between relative overflow-hidden group border border-slate-800">
        <div className="flex items-center justify-between text-slate-400 text-xs font-medium">
          <span>VEHICLE SPEED</span>
          <Gauge className="w-4 h-4 text-cyan-400" />
        </div>
        <div className="my-2">
          <span className="text-4xl font-extrabold font-mono text-white tracking-tight">{speedKmh}</span>
          <span className="text-xs font-mono text-cyan-400 ml-1">KM/H</span>
        </div>
        <div className="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
          <div 
            className="bg-gradient-to-r from-cyan-500 to-blue-500 h-full transition-all duration-300"
            style={{ width: `${Math.min(100, (speedKmh / 140) * 100)}%` }}
          />
        </div>
      </div>

      {/* RPM Gauge */}
      <div className="glass-panel p-4 rounded-2xl flex flex-col justify-between relative overflow-hidden group border border-slate-800">
        <div className="flex items-center justify-between text-slate-400 text-xs font-medium">
          <span>ENGINE RPM</span>
          <Activity className="w-4 h-4 text-emerald-400" />
        </div>
        <div className="my-2">
          <span className="text-4xl font-extrabold font-mono text-white tracking-tight">{rpm}</span>
          <span className="text-xs font-mono text-emerald-400 ml-1">RPM</span>
        </div>
        <div className="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
          <div 
            className="bg-gradient-to-r from-emerald-500 to-teal-400 h-full transition-all duration-300"
            style={{ width: `${Math.min(100, (rpm / 6000) * 100)}%` }}
          />
        </div>
      </div>

      {/* LiDAR Distance */}
      <div className="glass-panel p-4 rounded-2xl flex flex-col justify-between relative overflow-hidden group border border-slate-800">
        <div className="flex items-center justify-between text-slate-400 text-xs font-medium">
          <span>LiDAR TARGET DIST</span>
          <Navigation className="w-4 h-4 text-amber-400" />
        </div>
        <div className="my-2">
          <span className="text-4xl font-extrabold font-mono text-white tracking-tight">{lidarDistM}</span>
          <span className="text-xs font-mono text-amber-400 ml-1">METERS</span>
        </div>
        <div className="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
          <div 
            className="bg-gradient-to-r from-amber-500 to-yellow-400 h-full transition-all duration-300"
            style={{ width: `${Math.min(100, (lidarDistM / 20) * 100)}%` }}
          />
        </div>
      </div>

      {/* Spatial Risk Score */}
      <div className="glass-panel p-4 rounded-2xl flex flex-col justify-between relative overflow-hidden group border border-slate-800">
        <div className="flex items-center justify-between text-slate-400 text-xs font-medium">
          <span>FUSED RISK SCORE</span>
          <Zap className="w-4 h-4 text-rose-400" />
        </div>
        <div className="my-2">
          <span className={`text-4xl font-extrabold font-mono tracking-tight ${riskScore > 60 ? 'text-rose-500' : 'text-cyan-400'}`}>
            {riskScore}
          </span>
          <span className="text-xs font-mono text-slate-400 ml-1">/100</span>
        </div>
        <div className="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
          <div 
            className={`h-full transition-all duration-300 ${riskScore > 60 ? 'bg-rose-500' : 'bg-cyan-400'}`}
            style={{ width: `${riskScore}%` }}
          />
        </div>
      </div>
    </div>
  );
}
