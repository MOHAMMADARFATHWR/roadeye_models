import React from 'react';
import { ShieldCheck, Cpu, Radio, AlertTriangle } from 'lucide-react';

export default function Header() {
  return (
    <header className="glass-panel rounded-2xl p-4 flex flex-wrap items-center justify-between border border-slate-800 shadow-xl">
      <div className="flex items-center gap-3">
        <div className="w-10 h-10 rounded-xl bg-gradient-to-tr from-cyan-500 to-blue-600 flex items-center justify-center glow-cyan">
          <ShieldCheck className="w-6 h-6 text-black font-bold" />
        </div>
        <div>
          <h1 className="text-xl font-bold tracking-wide text-white flex items-center gap-2">
            RoadEye ADAS <span className="text-xs px-2 py-0.5 rounded-full bg-cyan-950 text-cyan-400 border border-cyan-800 font-mono">SIH 2026</span>
          </h1>
          <p className="text-xs text-slate-400">Level-3 Autonomous Safety Architecture for Indian Roads</p>
        </div>
      </div>

      <div className="flex items-center gap-6 text-sm font-mono">
        <div className="flex items-center gap-2">
          <Radio className="w-4 h-4 text-emerald-400 animate-pulse" />
          <span className="text-slate-300">ROS2 Humble: <span className="text-emerald-400 font-semibold">ONLINE</span></span>
        </div>
        <div className="flex items-center gap-2">
          <Cpu className="w-4 h-4 text-cyan-400" />
          <span className="text-slate-300">Compute: <span className="text-cyan-400 font-semibold">RPi 5 (8GB)</span></span>
        </div>
        <button 
          onClick={() => alert("SOS Emergency Trigger Test Activated!")}
          className="px-4 py-2 rounded-xl bg-gradient-to-r from-red-600 to-rose-700 text-white font-sans font-semibold text-xs tracking-wider uppercase hover:brightness-110 active:scale-95 transition-all shadow-lg glow-red flex items-center gap-2">
          <AlertTriangle className="w-4 h-4" /> Trigger SOS Test
        </button>
      </div>
    </header>
  );
}
