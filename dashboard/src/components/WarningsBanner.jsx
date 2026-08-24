import React from 'react';
import { AlertTriangle, AlertOctagon, Info } from 'lucide-react';

export default function WarningsBanner({ alert }) {
  if (!alert) return null;

  const isCritical = alert.severity >= 3;

  return (
    <div className={`rounded-2xl p-4 flex items-center justify-between shadow-2xl transition-all duration-300 ${
      isCritical 
        ? 'bg-gradient-to-r from-red-950 via-rose-900 to-red-950 border border-red-500 glow-red animate-pulse' 
        : 'bg-gradient-to-r from-amber-950 via-yellow-900 to-amber-950 border border-amber-500 shadow-amber-900/30'
    }`}>
      <div className="flex items-center gap-4">
        <div className={`p-3 rounded-xl ${isCritical ? 'bg-red-600 text-white' : 'bg-amber-500 text-black'}`}>
          {isCritical ? <AlertOctagon className="w-7 h-7" /> : <AlertTriangle className="w-7 h-7" />}
        </div>
        <div>
          <div className="flex items-center gap-2">
            <span className="text-xs font-mono px-2 py-0.5 rounded bg-black/40 text-white border border-white/10 uppercase">
              SEVERITY L{alert.severity}
            </span>
            <span className="text-xs text-slate-300 font-mono">TTC: {alert.timeToCollision}s</span>
          </div>
          <h2 className="text-lg font-bold tracking-wide text-white mt-0.5">{alert.message}</h2>
        </div>
      </div>

      <div className="hidden md:flex items-center gap-6 font-mono text-xs text-slate-300">
        <div>
          <span className="text-slate-400 block">TARGET DIST</span>
          <span className="text-white font-bold">{alert.distanceToTarget}m</span>
        </div>
        <div>
          <span className="text-slate-400 block">AUDIO TRIGGER</span>
          <span className="text-emerald-400 font-bold">ACTIVE</span>
        </div>
      </div>
    </div>
  );
}
