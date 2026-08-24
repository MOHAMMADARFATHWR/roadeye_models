import React from 'react';
import { MapPin, Navigation, Compass } from 'lucide-react';

export default function GpsMap({ lat, lng }) {
  return (
    <div className="glass-panel rounded-2xl p-4 border border-slate-800 flex flex-col gap-3 h-[280px]">
      <div className="flex items-center justify-between">
        <div className="flex items-center gap-2 text-sm font-semibold text-white">
          <MapPin className="w-4 h-4 text-emerald-400" />
          <span>NEO-6M GPS REAL-TIME VEHICLE TRACKING</span>
        </div>
        <div className="text-xs font-mono text-slate-400">
          OpenStreetMap / Leaflet GL
        </div>
      </div>

      <div className="relative flex-1 rounded-xl overflow-hidden bg-slate-900 border border-slate-800 flex flex-col items-center justify-center p-4">
        {/* Simulated Map View Grid with GPS Coordinates */}
        <div className="absolute inset-0 bg-[radial-gradient(#1e293b_1px,transparent_1px)] [background-size:16px_16px] opacity-40" />

        <div className="relative z-10 flex flex-col items-center gap-2 text-center">
          <div className="w-12 h-12 rounded-full bg-cyan-500/20 border border-cyan-400 flex items-center justify-center glow-cyan animate-pulse">
            <Navigation className="w-6 h-6 text-cyan-400 transform rotate-45" />
          </div>
          <div>
            <div className="text-xs font-mono text-cyan-400 font-bold tracking-wider">
              LAT: {lat} N | LNG: {lng} E
            </div>
            <div className="text-[11px] text-slate-400 font-mono mt-0.5">
              NEW DELHI ADAS TEST CORRIDOR — SPEED: 54 KM/H
            </div>
          </div>
        </div>

        <div className="absolute bottom-3 right-3 bg-black/70 backdrop-blur border border-slate-800 px-3 py-1 rounded font-mono text-[11px] text-emerald-400 flex items-center gap-1.5">
          <Compass className="w-3.5 h-3.5" /> HEADING: 042° NE
        </div>
      </div>
    </div>
  );
}
