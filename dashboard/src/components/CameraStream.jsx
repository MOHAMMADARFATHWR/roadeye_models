import React, { useRef, useEffect } from 'react';
import { Camera, Eye, Crosshair } from 'lucide-react';

export default function CameraStream() {
  const canvasRef = useRef(null);

  // Render synthetic 640x480 perception overlays (bounding boxes, pothole mask, lane lines)
  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;
    const ctx = canvas.getContext('2d');
    let frame = 0;

    const render = () => {
      frame++;
      ctx.clearRect(0, 0, canvas.width, canvas.height);

      // Dark road video frame background
      ctx.fillStyle = '#111827';
      ctx.fillRect(0, 0, canvas.width, canvas.height);

      // Draw horizon & ground road polygon
      ctx.fillStyle = '#1f2937';
      ctx.beginPath();
      ctx.moveTo(0, 240);
      ctx.lineTo(640, 240);
      ctx.lineTo(640, 480);
      ctx.lineTo(0, 480);
      ctx.fill();

      // Drivable Area Mask (Green Overlay)
      ctx.fillStyle = 'rgba(0, 245, 212, 0.15)';
      ctx.beginPath();
      ctx.moveTo(280, 240);
      ctx.lineTo(360, 240);
      ctx.lineTo(540, 480);
      ctx.lineTo(100, 480);
      ctx.closePath();
      ctx.fill();

      // Draw Lane Lines (Cyan Glow)
      ctx.strokeStyle = '#00f2fe';
      ctx.lineWidth = 4;
      ctx.beginPath();
      ctx.moveTo(280, 240);
      ctx.lineTo(100 + Math.sin(frame / 20) * 10, 480);
      ctx.stroke();

      ctx.beginPath();
      ctx.moveTo(360, 240);
      ctx.lineTo(540 + Math.sin(frame / 20) * 10, 480);
      ctx.stroke();

      // Vehicle Bounding Box (YOLO11 Indian Road Model)
      const boxX = 270 + Math.sin(frame / 15) * 15;
      ctx.strokeStyle = '#ff2a6d';
      ctx.lineWidth = 3;
      ctx.strokeRect(boxX, 260, 110, 90);

      // Bounding Box Label
      ctx.fillStyle = '#ff2a6d';
      ctx.fillRect(boxX, 238, 110, 22);
      ctx.fillStyle = '#ffffff';
      ctx.font = '11px JetBrains Mono';
      ctx.fillText('AutoRickshaw 94%', boxX + 4, 253);

      // Pothole Segmentation Polygon (Yellow Warning)
      if (Math.sin(frame / 30) > 0.2) {
        ctx.fillStyle = 'rgba(255, 183, 3, 0.4)';
        ctx.strokeStyle = '#ffb703';
        ctx.lineWidth = 2;
        ctx.beginPath();
        ctx.ellipse(320, 400, 45, 25, 0, 0, 2 * Math.PI);
        ctx.fill();
        ctx.stroke();

        ctx.fillStyle = '#ffb703';
        ctx.fillText('POTHOLE L1 (6.2m)', 280, 365);
      }

      requestAnimationFrame(render);
    };

    const animId = requestAnimationFrame(render);
    return () => cancelAnimationFrame(animId);
  }, []);

  return (
    <div className="glass-panel rounded-2xl p-4 border border-slate-800 flex flex-col gap-3">
      <div className="flex items-center justify-between">
        <div className="flex items-center gap-2 text-sm font-semibold text-white">
          <Camera className="w-4 h-4 text-cyan-400" />
          <span>FRONT CAMERA PERCEPTION STREAM (ESP32-CAM / VISION PILOT)</span>
        </div>
        <div className="flex items-center gap-3 text-xs font-mono">
          <span className="flex items-center gap-1.5 text-emerald-400">
            <Eye className="w-3.5 h-3.5" /> 640x480 @ 25 FPS
          </span>
          <span className="px-2 py-0.5 rounded bg-cyan-950 text-cyan-400 border border-cyan-800">
            YOLO11 + UNet ONNX
          </span>
        </div>
      </div>

      <div className="relative rounded-xl overflow-hidden bg-black border border-slate-800 aspect-video flex items-center justify-center">
        <canvas ref={canvasRef} width={640} height={480} className="w-full h-full object-cover" />
        <div className="absolute top-3 left-3 bg-black/60 backdrop-blur-md px-3 py-1.5 rounded-lg border border-white/10 text-xs font-mono flex items-center gap-2">
          <Crosshair className="w-3.5 h-3.5 text-rose-500 animate-spin" />
          <span>TRACKING: <span className="text-rose-400 font-bold">1 TARGET AHEAD</span></span>
        </div>
      </div>
    </div>
  );
}
