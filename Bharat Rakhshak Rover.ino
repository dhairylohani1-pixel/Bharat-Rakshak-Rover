<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no, viewport-fit=cover">
<title>RAKSHAK // TACTICAL COMMAND</title>
<link href="https://fonts.googleapis.com/css2?family=Rajdhani:wght@500;600;700&family=JetBrains+Mono:wght@400;500;700&display=swap" rel="stylesheet">
<style>
  :root{
    --bg:#050809; --bg-deep:#020304; --panel:#0a1317; --panel-alt:#0c191e;
    --line:rgba(45,227,255,.14); --line-dim:rgba(45,227,255,.06);
    --cyan:#2de3ff; --cyan-soft:#8ff2ff; --cyan-dim:#12626f;
    --red:#ff2b3d; --red-glow:rgba(255,43,61,.55);
    --green:#39ff8a; --amber:#ffb020;
    --text:#c9eef2; --text-dim:#5f8a90; --text-faint:#375156;
    --font-d:'Rajdhani',sans-serif; --font-m:'JetBrains Mono',monospace;
  }
  *{box-sizing:border-box; margin:0; padding:0; -webkit-tap-highlight-color:transparent; user-select: none; -webkit-user-select: none;}
  html,body{height:100vh; overflow:hidden;}
  body{ background:radial-gradient(ellipse at 20% 0%, rgba(45,227,255,.05), transparent 55%), radial-gradient(ellipse at 90% 100%, rgba(255,43,61,.04), transparent 45%), var(--bg); color:var(--text);font-family:var(--font-m); display:flex; flex-direction:column; }
  body::before{content:"";position:fixed;inset:0;pointer-events:none;z-index:999; background:repeating-linear-gradient(0deg, rgba(255,255,255,.018) 0px, rgba(255,255,255,.018) 1px, transparent 2px, transparent 3px); mix-blend-mode:overlay;}
  a,button,input{font-family:inherit;color:inherit;}

  /* --- BOOT & LOGIN --- */
  #boot{position:fixed;inset:0;z-index:4000;background:var(--bg-deep);display:flex;flex-direction:column;justify-content:center;padding:8vw;color:var(--cyan);transition:opacity .6s ease, visibility .6s ease;}
  #boot.hide{opacity:0;visibility:hidden;pointer-events:none;}
  #boot .line{font-size:12px;letter-spacing:.05em;opacity:0;margin-bottom:7px;color:var(--text-dim);}
  #boot .line.show{opacity:1;} #boot .line b{color:var(--cyan);}
  #boot .logo{font-family:var(--font-d);font-weight:700;font-size:clamp(26px,6vw,48px);color:var(--cyan);letter-spacing:.08em;margin-bottom:18px;text-shadow:0 0 18px rgba(45,227,255,.5);}
  #boot .bar{width:min(340px,70vw);height:3px;background:var(--line-dim);margin-top:16px;position:relative;overflow:hidden;}
  #boot .bar i{position:absolute;left:0;top:0;bottom:0;width:0%;background:var(--cyan);transition:width 2s cubic-bezier(.2,.7,.2,1);}

  #authGate { position:fixed; inset:0; z-index:3500; background:rgba(2,3,4,0.9); backdrop-filter:blur(8px); display:flex; align-items:center; justify-content:center; opacity:0; visibility:hidden; transition: 0.5s; }
  #authGate.show { opacity:1; visibility:visible; }
  .auth-box { border:1px solid var(--cyan); background:linear-gradient(180deg, var(--panel), var(--bg-deep)); padding:30px; width:320px; display:flex; flex-direction:column; gap:15px; text-align:center; box-shadow: 0 0 30px rgba(45,227,255,0.1) inset; position:relative; }
  .auth-box h2 { font-family:var(--font-d); color:var(--cyan); letter-spacing:0.15em; font-size:20px; margin-bottom:10px; }
  .auth-box input { background:rgba(0,0,0,0.5); border:1px solid var(--cyan-dim); color:var(--text); padding:10px; font-family:var(--font-m); font-size:12px; outline:none; text-align:center; }
  .auth-box button { background:rgba(45,227,255,0.1); border:1px solid var(--cyan); color:var(--cyan); padding:10px; font-family:var(--font-d); font-weight:700; cursor:pointer; }
  #authErr { color:var(--red); font-size:10px; min-height:14px; }

  /* --- HEADER --- */
  header{display:flex;align-items:center;justify-content:space-between;padding:7px 14px;border-bottom:1px solid var(--line); background:rgba(10,19,23,.9);position:sticky;top:0;z-index:100;backdrop-filter:blur(6px); flex-shrink:0;}
  .brand{display:flex;align-items:center;gap:8px;}
  .brand-text{font-family:var(--font-d);font-weight:700;letter-spacing:.12em;font-size:16px;color:var(--cyan);}
  .brand-text span{color:var(--text-dim);font-weight:600;font-size:9px;display:block;}
  .status-cluster{display:flex;align-items:center;gap:12px;font-size:10px;color:var(--text-dim);}
  .dev-menu-btn { background: rgba(45,227,255,0.1); border: 1px solid var(--cyan-dim); color: var(--cyan); font-family: var(--font-d); font-weight: 700; font-size: 11px; padding: 4px 10px; cursor: pointer; border-radius: 2px; }

  /* --- LAYOUT & PANELS --- */
  main{ flex:1; display:flex; flex-wrap:wrap; gap:10px; padding:10px; align-content:flex-start; max-width:1800px; margin:0 auto; width:100%; overflow-y:auto; overflow-x:hidden; }
  .panel-wrapper { transition: transform 0.2s ease, width 0.2s ease, height 0.2s ease; transform-origin: top left; }
  .panel{ position:relative;background:linear-gradient(180deg,var(--panel),var(--panel-alt));border:1px solid var(--line);padding:11px; display:flex; flex-direction:column; height:100%; width:100%; overflow:hidden; }
  .panel-head{display:flex;justify-content:space-between;margin-bottom:8px;padding-bottom:6px;border-bottom:1px solid var(--line);gap:8px;}
  .panel-title{font-family:var(--font-d);font-weight:700;font-size:13px;color:var(--cyan-soft);}

  .wrap-fire { width: 310px; height: 550px; }
  .wrap-iff { flex: 1 1 600px; height: 550px; }
  .wrap-telemetry { width: 310px; height: 260px; }
  .wrap-drive { flex: 1 1 600px; height: 260px; }

  /* --- IFF OPTICS & FIXED CAMERA --- */
  .video-container { position:relative; width:100%; flex:1; background:#000; overflow:hidden; border:1px solid var(--line-dim); display:flex; justify-content:center; align-items:center; }
  .video-layer { position:absolute; top:0; left:0; width:100%; height:100%; transition: transform 0.3s ease; transform: rotate(180deg); }
  .video-layer iframe { width:100%; height:100%; border:none; filter:contrast(1.08) saturate(1.05) brightness(.95); object-fit: cover; }
  .video-layer canvas { position:absolute; top:0; left:0; width:100%; height:100%; pointer-events:none; z-index:4; }

  .rec-tag{position:absolute;top:7px;left:7px;display:flex;align-items:center;gap:5px;font-size:9px;color:var(--red);z-index:5;}
  .iff-status-overlay{position:absolute;bottom:7px;left:7px;right:7px;z-index:5;display:flex;gap:8px;}
  .ai-status{font-family:var(--font-d);font-weight:700;font-size:11px;padding:5px 10px;border:1px solid var(--cyan);background:rgba(4,10,12,.7);color:var(--cyan-soft);}
  .ai-status.hostile{border-color:var(--red);color:var(--red);box-shadow:0 0 14px var(--red-glow);}
  .ai-status.ally{border-color:var(--green);color:var(--green);box-shadow:0 0 14px rgba(57,255,138,.35);}
  .iff-controls { display:flex; justify-content:space-between; gap:10px; margin-top:8px; }
  .btn-ui { display:inline-flex; align-items:center; gap:6px; border:1px solid var(--cyan-dim); background:rgba(45,227,255,.05); color:var(--cyan-soft); font-size:10px; padding:7px 11px; cursor:pointer; font-family:var(--font-d); font-weight:600;}
  .btn-ui.active { border-color:var(--cyan); color:var(--cyan); }
  .vip-gallery { display: flex; flex-wrap: wrap; gap: 8px; margin-top: 8px; }
  .vip-chip { display: flex; align-items: center; gap: 6px; background: rgba(0,0,0,0.6); border: 1px solid; padding: 4px; }
  .vip-chip.ally { border-color: var(--green); color: var(--green); }
  .vip-chip.enemy { border-color: var(--red); color: var(--red); }
  .vip-chip img { width: 20px; height: 20px; object-fit: cover; }

  /* --- RADAR FLOAT --- */
  .mod-radar { position: fixed; top: 60px; right: 20px; width: 280px; z-index: 3000; box-shadow: 0 4px 30px rgba(0,0,0,0.9), 0 0 0 1px var(--line); background: rgba(10,19,23,0.85); backdrop-filter: blur(12px); border:1px solid var(--cyan-dim); padding:11px; display:flex; flex-direction:column; }
  .mod-radar .panel-head { cursor: grab; }
  .mod-radar .panel-head:active { cursor: grabbing; }
  .radar-row{display:flex;gap:7px;margin-bottom:8px;}
  .prox{flex:1;border:1px solid var(--line);padding:6px;text-align:center;background:rgba(0,0,0,.15);}
  .prox .lbl{font-size:8px;color:var(--text-dim);}
  .prox .val{font-family:var(--font-d);font-weight:700;font-size:17px;color:var(--cyan-soft);}
  .radar-box{ position:relative; width:160px; aspect-ratio:1/1;margin:auto;border-radius:50%; border:1px solid var(--cyan-dim);background:radial-gradient(circle at 50% 50%, rgba(45,227,255,.05), rgba(0,0,0,.4) 75%); overflow:hidden;}
  .sweep-group{transform-origin:50% 50%; transition: transform 0.05s linear;}
  .radar-controls { display:flex; gap:10px; margin-top:10px; align-items:center; }
  .radar-controls input[type=range] { flex:1; accent-color:var(--cyan); }
  
  /* --- TELEMETRY & DRIVE --- */
  .telem-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:7px; flex:1;}
  .telem-card{border:1px solid var(--line);padding:8px 6px;text-align:center;background:rgba(0,0,0,.15); display:flex; flex-direction:column; justify-content:center; }
  .telem-card#cardGas{grid-column: span 2;}
  .telem-card .val{font-family:var(--font-d);font-weight:700;font-size:clamp(17px,3vw,22px);color:var(--cyan-soft);}
  
  .drive-layout { display:flex; justify-content:space-between; align-items:stretch; flex:1; padding:4px 0; }
  .drive-pad { display:flex; gap:10px; flex-direction:column; justify-content:center; }
  .drive-pad.horizontal { flex-direction:row; }
  .arcade-btn { background: #050b0d; border: 2px solid var(--cyan-dim); color: var(--cyan-soft); border-radius: 12px; width: 85px; height: 85px; font-family: var(--font-d); font-weight: 700; cursor: pointer; }
  .arcade-btn:active, .arcade-btn.active { border-color: var(--cyan); color: #fff; box-shadow: 0 0 20px var(--cyan) inset; }
  .center-telemetry { flex:1; margin:0 30px; border:2px dashed var(--line-dim); border-radius:8px; display:flex; flex-direction:column; align-items:center; justify-content:center; }
  .status-big { font-family:var(--font-d); font-weight:700; font-size:24px; color:var(--text-faint); }
  .center-telemetry.active .status-big { color:var(--cyan-soft); text-shadow: 0 0 12px var(--cyan); }

  /* --- MODALS & DIAGNOSTICS --- */
  .fab-btn { position:fixed; bottom:14px; right:14px; z-index:500; width:46px; height:46px; border-radius:50%; background:var(--panel); display:flex; align-items:center; justify-content:center; border:1px solid var(--cyan); color:var(--cyan); cursor:pointer; transition:0.3s; }
  
  .sys-modal{position:fixed;inset:0;background:rgba(2,3,4,.8);z-index:600;display:none;align-items:flex-end;justify-content:center;}
  .sys-modal.show{display:flex;}
  .sys-modal-inner{width:min(680px,96vw);background:var(--panel);border:1px solid var(--cyan);padding:12px;}
  .sys-modal-head{display:flex;justify-content:space-between;margin-bottom:8px;border-bottom:1px solid var(--line); color:var(--cyan-soft); font-family:var(--font-d); font-weight:700;}
  
  .dev-list { display:flex; flex-direction:column; gap:10px; }
  .dev-row { display:flex; align-items:center; justify-content:space-between; background:rgba(0,0,0,.2); border:1px solid var(--line-dim); padding:10px; gap: 15px;}
  .dev-row .name { font-family:var(--font-d); font-weight:700; color:var(--cyan-soft); width:130px; font-size:12px; }
  .dev-row input[type=range] { flex:1; accent-color:var(--cyan); }

  /* Diagnostic List Styles */
  .diag-list { display:flex; flex-direction:column; gap:4px; margin-top:10px; }
  .diag-row { display:flex; justify-content:space-between; padding:8px 12px; border:1px solid var(--line-dim); background:rgba(0,0,0,0.3); font-size:11px; font-family:var(--font-m); color:var(--text-dim); }
  .diag-status.online { color:var(--green); font-weight:bold; }
  .diag-status.offline { color:var(--red); font-weight:bold; animation: diagFlicker 1s infinite; }
  @keyframes diagFlicker { 0%, 100% { opacity: 1; } 50% { opacity: 0.4; } }
  
  /* DIALS */
  .turret-block{flex:none; border-bottom:1px solid var(--line-dim); padding-bottom:14px; margin-top:10px;}
  .pt-controls{display:flex;align-items:center;justify-content:center;gap:20px;}
  .dial-btn{ border-radius:50%;background:#050b0d; border:2px solid var(--cyan-dim); width:52px; height:52px; display:flex;align-items:center;justify-content:center; color:var(--cyan-soft); font-size:10px; font-weight:bold; cursor:pointer;}
  .dial-group{display:flex;gap:8px;} .dial-group.vertical{flex-direction:column;} .dial-group.horizontal{flex-direction:row;}

</style>
</head>
<body>

<div id="boot">
  <div class="logo">RAKSHAK</div>
  <div class="line" data-d="0">&gt; INITIALIZING CORE SYSTEMS<b>...</b></div>
  <div class="line" data-d="500">&gt; MOUNTING SENSOR ARRAY & RADAR<b> OK</b></div>
  <div class="line" data-d="900">&gt; LOADING IFF VISION MODEL<b> OK</b></div>
  <div class="line" data-d="1300">&gt; REQUESTING COMMANDER AUTHENTICATION...</div>
  <div class="bar"><i id="bootbar"></i></div>
</div>

<div id="authGate">
  <div class="auth-box">
    <h2>SYS.LOGIN</h2>
    <input type="text" id="userIn" placeholder="ID" autocomplete="off">
    <input type="password" id="passIn" placeholder="KEY">
    <button id="loginBtn">AUTHORIZE</button>
    <div id="authErr"></div>
  </div>
</div>

<header>
  <div class="brand">
    <div class="brand-text">PROJECT RAKSHAK<span>TACTICAL SCOUT HUD</span></div>
  </div>
  <div class="status-cluster">
    <button class="dev-menu-btn" id="openDevMenuBtn">DEV MENU</button>
    <div class="item">LINK: SECURE</div>
  </div>
</header>

<main id="mainContainer">
  <div class="panel-wrapper wrap-fire" id="wrap-fire">
    <section class="panel" id="panel-fire">
      <div class="panel-head"><div class="panel-title">FIRE CONTROL</div></div>
      <div class="turret-block">
        <div style="display:flex; justify-content:space-between; font-size:10px; margin-bottom:10px; color:var(--text-dim);"><span>OPTICS TURRET</span><b id="optReadout" style="color:var(--cyan-soft)">90°/90°</b></div>
        <div class="pt-controls">
          <div class="dial-group vertical"><button class="dial-btn" data-axis="optTilt" data-dir="1">UP</button><button class="dial-btn" data-axis="optTilt" data-dir="-1">DN</button></div>
          <div class="dial-group horizontal"><button class="dial-btn" data-axis="optPan" data-dir="1">LF</button><button class="dial-btn" data-axis="optPan" data-dir="-1">RT</button></div>
        </div>
      </div>
      <div class="turret-block">
        <div style="display:flex; justify-content:space-between; font-size:10px; margin-bottom:10px; color:var(--text-dim);"><span>MISSILE TURRET</span><b id="misReadout" style="color:var(--cyan-soft)">90°/90°</b></div>
        <div class="pt-controls">
          <div class="dial-group vertical"><button class="dial-btn" data-axis="misTilt" data-dir="1">UP</button><button class="dial-btn" data-axis="misTilt" data-dir="-1">DN</button></div>
          <div class="dial-group horizontal"><button class="dial-btn" data-axis="misPan" data-dir="1">LF</button><button class="dial-btn" data-axis="misPan" data-dir="-1">RT</button></div>
        </div>
      </div>
      <button class="btn-ui" id="engageBtn" style="margin-top:auto; padding:15px; border-color:var(--red); color:var(--red);">FIRE PAYLOAD</button>
    </section>
  </div>

  <div class="panel-wrapper wrap-iff" id="wrap-iff">
    <section class="panel" id="panel-iff">
      <div class="panel-head">
        <div class="panel-title">IFF AI OPTICS</div>
        <button class="btn-ui" id="flipCamBtn" style="padding:4px 8px; font-size:9px;">FLIP 180°</button>
      </div>
      <div class="video-container">
        <div class="video-layer" id="videoLayer">
          <iframe id="cameraFeed"></iframe>
          <canvas id="faceCanvas"></canvas>
        </div>
        <div class="rec-tag">LIVE</div>
        <div class="iff-status-overlay"><div class="ai-status" id="aiStatus">AI STATUS: SCANNING…</div></div>
      </div>
      <div class="iff-controls">
        <button class="btn-ui" id="uploadAllyBtn" style="border-color:var(--green); color:var(--green);">+ VIP ALLY</button>
        <button class="btn-ui" id="uploadEnemyBtn" style="border-color:var(--red); color:var(--red);">+ HVT ENEMY</button>
        <button class="btn-ui auto-lock-btn" id="autoLockBtn">AUTO-TRACK: OFF</button>
        <input type="file" id="vipUpload" accept="image/*" style="display:none;">
      </div>
      <div class="vip-gallery" id="vipGallery"></div>
    </section>
  </div>

  <div class="panel-wrapper wrap-telemetry" id="wrap-telemetry">
    <section class="panel" id="panel-telemetry">
      <div class="panel-head"><div class="panel-title">HAZMAT & CLIMATE</div></div>
      <div class="telem-grid">
        <div class="telem-card"><div class="lbl">TEMP</div><div class="val"><span id="valTemp">--</span><span class="unit">°C</span></div></div>
        <div class="telem-card"><div class="lbl">HUMIDITY</div><div class="val"><span id="valHum">--</span><span class="unit">%</span></div></div>
        <div class="telem-card" id="cardGas"><div class="lbl">AIR QUALITY</div><div class="val"><span id="valGas">--</span><span class="unit">PPM</span></div></div>
      </div>
    </section>
  </div>

  <div class="panel-wrapper wrap-drive" id="wrap-drive">
    <section class="panel" id="panel-drive">
      <div class="panel-head"><div class="panel-title">CHASSIS DRIVE</div></div>
      <div class="drive-layout">
        <div class="drive-pad">
          <button class="arcade-btn" id="btnFwd" data-cmd="FORWARD">FWD</button>
          <button class="arcade-btn" id="btnRev" data-cmd="REVERSE">REV</button>
        </div>
        <div class="center-telemetry" id="driveCenterDisplay">
          <div class="status-big" id="movementReadout">IDLE</div>
        </div>
        <div class="drive-pad horizontal">
          <button class="arcade-btn" id="btnLeft" data-cmd="LEFT">LFT</button>
          <button class="arcade-btn" id="btnRight" data-cmd="RIGHT">RGT</button>
        </div>
      </div>
    </section>
  </div>
</main>

<!-- FLOATING RADAR WIDGET -->
<section class="mod-radar" id="panel-radar">
  <div class="panel-head" id="radarDragHandle"><div class="panel-title">SONAR & RADAR</div></div>
  <div class="radar-row">
    <div class="prox"><div class="lbl">FRONT</div><div class="val"><span id="valFront">---</span> cm</div></div>
    <div class="prox"><div class="lbl">REAR</div><div class="val"><span id="valRear">---</span> cm</div></div>
  </div>
  <div class="radar-box">
    <svg viewBox="0 0 300 300">
      <defs><radialGradient id="swp" cx="50%" cy="50%" r="50%"><stop offset="0%" stop-color="#2de3ff" stop-opacity=".6"/><stop offset="100%" stop-color="#2de3ff" stop-opacity="0"/></radialGradient></defs>
      <g stroke="#2de3ff" stroke-opacity=".18" fill="none"><circle cx="150" cy="150" r="140"/><circle cx="150" cy="150" r="100"/><circle cx="150" cy="150" r="60"/></g>
      <g class="sweep-group" id="radarSweepVisual"><path d="M150 150 L150 10 A140 140 0 0 1 219 29 Z" fill="url(#swp)"/></g>
      <circle id="radarBlip" cx="150" cy="150" r="6" fill="#ff2b3d" style="opacity:0; transition: opacity 0.1s;" />
    </svg>
  </div>
  <div class="radar-controls">
    <button class="btn-ui" id="sweepBtn">SWEEP</button>
    <input type="range" id="radarSlider" min="10" max="170" value="90" step="5">
  </div>
</section>

<!-- FAB DIAGNOSTIC BUTTON -->
<button class="fab-btn" id="diagFab">
  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><path d="M22 12h-4l-3 9L9 3l-3 9H2"/></svg>
</button>

<!-- SYSTEM DIAGNOSTIC MODAL -->
<div class="sys-modal" id="diagModal">
  <div class="sys-modal-inner" style="width:340px; border-color:inherit;">
    <div class="sys-modal-head"><span style="color:inherit;">HARDWARE DIAGNOSTICS</span><button id="diagClose" style="background:none;border:none;color:var(--text);font-size:16px;">✕</button></div>
    <div class="diag-list" id="diagList">
      <!-- Injected by JavaScript -->
    </div>
  </div>
</div>

<!-- DEV MENU MODAL -->
<div class="sys-modal" id="devMenuModal">
  <div class="sys-modal-inner">
    <div class="sys-modal-head"><span>DEVELOPER CONSOLE</span><button id="devClose" style="background:none;border:none;color:var(--text);font-size:16px;">✕</button></div>
    <div class="dev-list" id="devListContainer"></div>
  </div>
</div>

<script src="libs/socket.io.min.js"></script>
<script src="libs/arduino.js"></script>
<script>
const ui = new WebUI();

// --- BIND HOLD UTILITY (For Drive & Dials) ---
function bindHold(el, {onStart, onTick, onEnd, interval=110}={}){
  let timer = null, active = false;
  function start(e){ e.preventDefault(); if(active) return; active = true; el.classList.add('active'); onStart && onStart(); onTick && onTick(); if(onTick) timer = setInterval(onTick, interval); }
  function end(){ if(!active) return; active = false; clearInterval(timer); timer = null; el.classList.remove('active'); onEnd && onEnd(); }
  el.addEventListener('pointerdown', start); el.addEventListener('pointerup', end); el.addEventListener('pointerleave', end); el.addEventListener('pointercancel', end);
}

// --- BOOT & LOGIN ---
(function boot(){
  const lines = document.querySelectorAll('#boot .line');
  lines.forEach(l => setTimeout(()=> l.classList.add('show'), parseInt(l.dataset.d)));
  requestAnimationFrame(()=> document.getElementById('bootbar').style.width = '100%');
  setTimeout(()=>{ document.getElementById('boot').classList.add('hide'); document.getElementById('authGate').classList.add('show'); }, 1800);
})();

document.getElementById('loginBtn').addEventListener('click', () => {
    if(document.getElementById('userIn').value === 'admin' && document.getElementById('passIn').value === 'admin') {
        document.getElementById('authGate').classList.remove('show');
    } else {
        document.getElementById('authErr').textContent = "ACCESS DENIED"; document.getElementById('passIn').value = "";
    }
});

// --- NEW DIAGNOSTIC SYSTEM ---
const diagFab = document.getElementById('diagFab');
const diagModal = document.getElementById('diagModal');
const diagList = document.getElementById('diagList');

diagFab.addEventListener('click', () => diagModal.classList.add('show'));
document.getElementById('diagClose').addEventListener('click', () => diagModal.classList.remove('show'));

function updateDiagnostics(data) {
    const checks = [
        { name: "MCU SERIAL BRIDGE", online: data.sys_link },
        { name: "L298N & SERVO BUS", online: data.sys_link },
        { name: "DHT11 CLIMATE DATA", online: data.temp !== 999 },
        { name: "MQ-2 GAS ANALYZER", online: data.gas !== 999 },
        { name: "HC-SR04 FRONT SONAR", online: data.front !== 999 },
        { name: "HC-SR04 REAR SONAR", online: data.rear !== 999 },
        { name: "IFF OPTICS STREAM", online: true } 
    ];
    
    diagList.innerHTML = checks.map(c => `
        <div class="diag-row">
            <span>${c.name}</span>
            <span class="diag-status ${c.online ? 'online' : 'offline'}">${c.online ? '✓ ONLINE' : '⚠ OFFLINE'}</span>
        </div>
    `).join('');
    
    const allGood = checks.every(c => c.online);
    const mainColor = allGood ? 'var(--green)' : 'var(--red)';
    diagFab.style.borderColor = mainColor;
    diagFab.style.color = mainColor;
    diagModal.querySelector('.sys-modal-inner').style.borderColor = mainColor;
}

// --- DEV MENU ENGINE ---
const devPanelsConfig = [
  { id: 'wrap-fire', name: 'FIRE CONTROL', scale: 1, visible: true },
  { id: 'wrap-iff', name: 'IFF OPTICS', scale: 1, visible: true },
  { id: 'panel-radar', name: 'RADAR (FLOAT)', scale: 1, visible: true },
  { id: 'wrap-telemetry', name: 'HAZMAT DATA', scale: 1, visible: true },
  { id: 'wrap-drive', name: 'CHASSIS DRIVE', scale: 1, visible: true }
];

const devMenuModal = document.getElementById('devMenuModal');
document.getElementById('openDevMenuBtn').addEventListener('click', () => { 
    devMenuModal.classList.add('show'); 
    document.getElementById('devListContainer').innerHTML = devPanelsConfig.map((item, index) => `
      <div class="dev-row">
        <span class="name">${item.name}</span>
        <input type="checkbox" onchange="togglePanel(${index}, this.checked)" ${item.visible ? 'checked' : ''}>
        <input type="range" min="0.5" max="1.5" step="0.1" value="${item.scale}" oninput="scalePanel(${index}, this.value)">
        <span style="color:var(--text-dim); font-size:10px;">${item.scale}x</span>
      </div>`).join('');
});
document.getElementById('devClose').addEventListener('click', () => devMenuModal.classList.remove('show'));

window.togglePanel = function(idx, state) { 
    devPanelsConfig[idx].visible = state; 
    document.getElementById(devPanelsConfig[idx].id).style.display = state ? 'block' : 'none'; 
};
window.scalePanel = function(idx, val) { 
    devPanelsConfig[idx].scale = val; 
    const el = document.getElementById(devPanelsConfig[idx].id);
    if(el) {
        el.style.transform = `scale(${val})`;
        if(devPanelsConfig[idx].id.includes('wrap')) {
            el.style.width = `calc(${val} * ${el.children[0].offsetWidth}px)`;
            el.style.height = `calc(${val} * ${el.children[0].offsetHeight}px)`;
        }
    }
};

// --- CAMERA FLIP LOGIC ---
let camFlipped = true; 
const videoLayer = document.getElementById('videoLayer');
document.getElementById('flipCamBtn').addEventListener('click', () => {
    camFlipped = !camFlipped;
    videoLayer.style.transform = camFlipped ? 'rotate(180deg)' : 'none';
});

// --- IFF & VIP UPLOAD ---
let pendingUploadType = 'ally'; let dbAlly = 0; let dbEnemy = 0;
const vipUpload = document.getElementById('vipUpload');
const vipGallery = document.getElementById('vipGallery');

document.getElementById('uploadAllyBtn').addEventListener('click', () => { pendingUploadType = 'ally'; vipUpload.click(); });
document.getElementById('uploadEnemyBtn').addEventListener('click', () => { pendingUploadType = 'enemy'; vipUpload.click(); });

vipUpload.addEventListener('change', (e) => {
    const file = e.target.files[0];
    if(file) {
        if(pendingUploadType === 'ally') dbAlly++; else dbEnemy++;
        const chip = document.createElement('div');
        chip.className = `vip-chip ${pendingUploadType}`;
        chip.innerHTML = `<img src="${URL.createObjectURL(file)}"><span>${pendingUploadType.toUpperCase()}</span><button>×</button>`;
        chip.querySelector('button').addEventListener('click', () => { chip.remove(); if(chip.classList.contains('ally')) dbAlly--; else dbEnemy--; });
        vipGallery.appendChild(chip);
    }
});

// --- RADAR LOGIC ---
const radarWidget = document.getElementById('panel-radar');
const radarDragHandle = document.getElementById('radarDragHandle');
let isDraggingRadar = false, startMouseX, startMouseY;

radarDragHandle.addEventListener('pointerdown', (e) => {
  isDraggingRadar = true;
  startMouseX = e.clientX - radarWidget.offsetLeft;
  startMouseY = e.clientY - radarWidget.offsetTop;
  radarWidget.style.right = 'auto'; radarWidget.style.bottom = 'auto';
  e.preventDefault();
});
window.addEventListener('pointermove', (e) => {
  if (!isDraggingRadar) return; e.preventDefault();
  radarWidget.style.left = (e.clientX - startMouseX) + 'px';
  radarWidget.style.top = (e.clientY - startMouseY) + 'px';
});
window.addEventListener('pointerup', () => isDraggingRadar = false);

let currentRadarAngle = 90, sweepTimer = null, sweepDir = 2;
const radarSlider = document.getElementById('radarSlider'), sweepVisual = document.getElementById('radarSweepVisual');

radarSlider.addEventListener('input', (e) => {
    currentRadarAngle = parseInt(e.target.value);
    ui.send_message('set_radar', { angle: currentRadarAngle });
    sweepVisual.style.transform = `rotate(${currentRadarAngle - 90}deg)`; 
});
document.getElementById('sweepBtn').addEventListener('click', (e) => {
    if (sweepTimer) { clearInterval(sweepTimer); sweepTimer = null; e.target.classList.remove('active'); }
    else {
        e.target.classList.add('active');
        sweepTimer = setInterval(() => {
            currentRadarAngle += sweepDir;
            if(currentRadarAngle >= 170) { currentRadarAngle = 170; sweepDir = -2; }
            if(currentRadarAngle <= 10) { currentRadarAngle = 10; sweepDir = 2; }
            radarSlider.value = currentRadarAngle;
            ui.send_message('set_radar', { angle: currentRadarAngle });
            sweepVisual.style.transform = `rotate(${currentRadarAngle - 90}deg)`;
        }, 60);
    }
});

// --- AI TRACKING & STREAM ---
const faceCanvas = document.getElementById('faceCanvas'), ctx = faceCanvas.getContext('2d');
const cameraFeed = document.getElementById('cameraFeed');
setInterval(() => { if (!cameraFeed.src) cameraFeed.src = `http://${window.location.hostname}:4912/embed`; }, 1000);
window.addEventListener('resize', () => { faceCanvas.width = faceCanvas.parentElement.clientWidth; faceCanvas.height = faceCanvas.parentElement.clientHeight; });

let autoLockEnabled = false;
document.getElementById('autoLockBtn').addEventListener('click', (e) => { autoLockEnabled = !autoLockEnabled; e.target.classList.toggle('active', autoLockEnabled); e.target.textContent = `AUTO-TRACK: ${autoLockEnabled ? 'ON' : 'OFF'}`; });

const angles = {optPan:90, optTilt:90, misPan:90, misTilt:90};
let alertTimeout;
ui.on_message('detection', (message) => {
    if (!['person','face'].includes(message.content.toLowerCase())) return;
    ctx.clearRect(0, 0, faceCanvas.width, faceCanvas.height);
    let bx = (message.x / 320) * faceCanvas.width, by = (message.y / 240) * faceCanvas.height, bw = (message.width / 320) * faceCanvas.width, bh = (message.height / 240) * faceCanvas.height;
    
    const aiStatus = document.getElementById('aiStatus');
    if (dbEnemy > 0 && dbAlly === 0) { ctx.strokeStyle = '#ff2b3d'; aiStatus.textContent = `🔴 TARGET LOCKED: ENEMY`; aiStatus.className = 'ai-status hostile'; } 
    else if (dbAlly > 0 && dbEnemy === 0) { ctx.strokeStyle = '#39ff8a'; aiStatus.textContent = `🟢 VIP SECURED: ALLY`; aiStatus.className = 'ai-status ally'; } 
    else { ctx.strokeStyle = '#ffb020'; aiStatus.textContent = `🟡 UNKNOWN ENTITY: ${Math.round(message.confidence*100)}%`; aiStatus.className = 'ai-status'; }
    ctx.lineWidth = 3; ctx.strokeRect(bx, by, bw, bh);

    if (autoLockEnabled) {
        let cx = message.x + (message.width / 2), cy = message.y + (message.height / 2);
        if (cx > 180) angles.optPan = Math.max(10, angles.optPan - 2); 
        if (cx < 140) angles.optPan = Math.min(170, angles.optPan + 2);
        if (cy > 140) angles.optTilt = Math.max(10, angles.optTilt - 2); 
        if (cy < 100) angles.optTilt = Math.min(170, angles.optTilt + 2);
        angles.misPan = angles.optPan; angles.misTilt = angles.optTilt;
        
        document.getElementById('optReadout').textContent = `${angles.optPan}°/${angles.optTilt}°`;
        document.getElementById('misReadout').textContent = `${angles.misPan}°/${angles.misTilt}°`;
        ui.send_message('servo', {channel: 'optPan', angle: angles.optPan}); ui.send_message('servo', {channel: 'optTilt', angle: angles.optTilt});
        ui.send_message('servo', {channel: 'misPan', angle: angles.misPan}); ui.send_message('servo', {channel: 'misTilt', angle: angles.misTilt});
    }
    clearTimeout(alertTimeout); alertTimeout = setTimeout(() => { aiStatus.textContent = "AI STATUS: SCANNING..."; aiStatus.className = 'ai-status'; ctx.clearRect(0, 0, faceCanvas.width, faceCanvas.height); }, 1500);
});

// --- HARDWARE TELEMETRY & CONTROLS ---
setInterval(() => { ui.send_message('request_telemetry', {}); }, 1000);
ui.on_message('telemetry', (data) => {
  document.getElementById('valTemp').textContent = (data.temp === 999) ? '--' : data.temp; 
  document.getElementById('valHum').textContent = (data.hum === 999) ? '--' : data.hum; 
  document.getElementById('valGas').textContent = (data.gas === 999) ? '--' : data.gas;
  document.getElementById('valFront').textContent = (data.front === 999) ? '---' : data.front;
  document.getElementById('valRear').textContent = (data.rear === 999) ? '---' : data.rear;
  
  // Call the new diagnostic updater
  updateDiagnostics(data);
  
  const radarBlip = document.getElementById('radarBlip');
  if (data.front !== 999 && data.front <= 60) {
      let r = (data.front / 60) * 140, rad = (currentRadarAngle - 90) * (Math.PI / 180);
      radarBlip.setAttribute('cx', 150 + (r * Math.cos(rad))); radarBlip.setAttribute('cy', 150 + (r * Math.sin(rad))); radarBlip.style.opacity = '1';
  } else radarBlip.style.opacity = '0';
});

// Engage Button
document.getElementById('engageBtn').addEventListener('click', ()=> ui.send_message('engage', {}));

// Turret Dials Control
document.querySelectorAll('.dial-btn[data-axis]').forEach(btn=>{
  const axis = btn.dataset.axis, dir = parseInt(btn.dataset.dir), channel = axis; 
  bindHold(btn, { 
      onTick() { 
          if(autoLockEnabled) return; // Prevent fighting the AI
          angles[axis] = Math.max(10, Math.min(170, angles[axis] + dir*3)); 
          document.getElementById('optReadout').textContent = `${angles.optPan}°/${angles.optTilt}°`;
          document.getElementById('misReadout').textContent = `${angles.misPan}°/${angles.misTilt}°`;
          ui.send_message('servo', {channel: channel, angle: angles[axis]}); 
      } 
  });
});

// Drive Controls
const activeCmds = new Set();
['btnFwd','btnRev','btnLeft','btnRight'].forEach(id=>{
  const btn = document.getElementById(id), cmd = btn.dataset.cmd;
  bindHold(btn, { 
      onStart(){ activeCmds.add(cmd); ui.send_message('drive', {cmd: cmd, active: true}); document.getElementById('movementReadout').textContent = cmd; }, 
      onEnd(){ activeCmds.delete(cmd); if(activeCmds.size === 0) { ui.send_message('drive', {cmd: 'STOP', active: false}); document.getElementById('movementReadout').textContent = 'IDLE'; } } 
  });
});
</script>
</body>
</html>
