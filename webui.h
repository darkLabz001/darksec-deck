#pragma once
// Dark hacker-themed C5 deck control dashboard (tabbed)
const char INDEX_HTML[] PROGMEM = R"HTMLDOC(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<title>DARKSEC // C5 DECK</title>
<style>
:root{--bg:#05070a;--panel:#0b0f14;--edge:#16202b;--grn:#39ff14;--grn2:#0aff9d;--red:#ff2e4e;--dim:#5c7080;--txt:#c8f7d8}
*{box-sizing:border-box}html,body{margin:0;height:100%}
body{background:radial-gradient(1200px 600px at 50% -10%,rgba(57,255,20,.06),transparent 60%),
 repeating-linear-gradient(0deg,rgba(255,255,255,.015) 0 1px,transparent 1px 3px),var(--bg);
 color:var(--txt);font-family:ui-monospace,"JetBrains Mono","Courier New",monospace;padding:14px;max-width:820px;margin:0 auto}
.hdr{display:flex;align-items:center;gap:12px;border:1px solid var(--edge);border-radius:12px;padding:12px 14px;
 background:linear-gradient(180deg,#0c1218,#070a0e);box-shadow:0 0 0 1px #000 inset,0 0 24px rgba(57,255,20,.05)}
.mark{width:40px;height:40px;flex:0 0 40px;border:2px solid var(--red);border-radius:50%;display:grid;place-items:center;
 color:var(--red);font-weight:700;font-size:11px;text-shadow:0 0 8px rgba(255,46,78,.6);box-shadow:0 0 14px rgba(255,46,78,.25)}
.title{font-size:18px;letter-spacing:2px;color:#fff}.title b{color:var(--red)}
.sub{font-size:11px;color:var(--dim);letter-spacing:1px}
.cursor{display:inline-block;width:9px;height:15px;background:var(--grn);margin-left:3px;animation:blink 1s steps(1) infinite;vertical-align:-2px}
@keyframes blink{50%{opacity:0}}
.stat{display:flex;gap:8px;flex-wrap:wrap;margin:12px 0}
.chip{border:1px solid var(--edge);border-radius:8px;padding:6px 10px;font-size:11px;background:#080c10;color:var(--dim)}
.chip b{color:var(--grn2)}.chip.hot b{color:var(--red)}
.tabs{display:flex;gap:6px;flex-wrap:wrap;margin:12px 0 4px}
.tabs button{background:#080c10;color:var(--dim);border:1px solid var(--edge);border-radius:9px 9px 0 0;
 padding:9px 13px;font:inherit;font-size:12px;letter-spacing:1px;cursor:pointer}
.tabs button.on{background:var(--grn);color:#04120a;font-weight:700;border-color:var(--grn)}
.tabs button.danger.on{background:var(--red);border-color:var(--red);color:#fff}
.tab{display:none}.tab.on{display:block}
.bar{display:flex;gap:8px;margin:4px 0 6px;flex-wrap:wrap}
.seg{display:flex;border:1px solid var(--edge);border-radius:8px;overflow:hidden}
.seg button{background:#080c10;color:var(--dim);border:0;padding:8px 12px;font:inherit;cursor:pointer}
.seg button.on{background:var(--grn);color:#04120a;font-weight:700}
.btn{flex:1;min-width:110px;background:linear-gradient(180deg,#0f1a12,#0a1410);color:var(--grn);border:1px solid #1c3a24;
 border-radius:10px;padding:12px;font:inherit;letter-spacing:2px;cursor:pointer;text-shadow:0 0 8px rgba(57,255,20,.4);font-size:12px}
.btn:active{transform:translateY(1px)}.btn.busy{color:var(--dim);border-color:var(--edge);text-shadow:none}
.btn.red{color:var(--red);border-color:#40202a;background:linear-gradient(180deg,#1a0f12,#140a0d);text-shadow:0 0 8px rgba(255,46,78,.4)}
.panel{border:1px solid var(--edge);border-radius:12px;margin-top:12px;background:var(--panel);overflow:hidden}
.panel.danger{border-color:#3a1620}
.panel h2{margin:0;padding:9px 12px;font-size:12px;letter-spacing:2px;color:var(--grn2);background:#080c10;border-bottom:1px solid var(--edge)}
.panel.danger h2{color:var(--red);background:#120a0d;border-color:#3a1620}
.pad{padding:12px}
table{width:100%;border-collapse:collapse;font-size:12px}
th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #0e161d;white-space:nowrap}
th{color:var(--dim);font-weight:400;font-size:10px;letter-spacing:1px}
td.ssid{color:#fff;max-width:140px;overflow:hidden;text-overflow:ellipsis}
.enc{font-size:10px;padding:1px 6px;border-radius:6px;border:1px solid #23303c;color:var(--dim)}
.enc.open{color:var(--red);border-color:#40202a}
.sig{letter-spacing:-1px}.g{color:var(--grn)}.y{color:#ffd23f}.r{color:var(--red)}
label{display:block;font-size:10px;letter-spacing:1px;color:var(--dim);margin:8px 0 4px}
select,input,textarea{width:100%;background:#05080b;color:var(--grn2);border:1px solid var(--edge);border-radius:8px;padding:9px;font:inherit}
textarea{min-height:70px;resize:vertical}
.row2{display:flex;gap:8px}.row2>div{flex:1}
.note{font-size:10px;color:#6b4550;border:1px solid #3a1620;border-radius:8px;padding:7px 9px;margin-bottom:10px;background:#120a0d}
.note.info{color:#4a6b70;border-color:#16323a;background:#0a1216}
.foot{margin-top:12px;font-size:11px;color:var(--dim);border-top:1px dashed var(--edge);padding-top:8px}
.log{font-size:11px;color:var(--grn2);white-space:pre-wrap;word-break:break-word;min-height:16px}
.live{display:none;align-items:center;gap:8px;margin-bottom:10px;color:var(--red);font-size:12px}
.live.on{display:flex}.dot{width:9px;height:9px;border-radius:50%;background:var(--red);animation:blink .7s steps(1) infinite}
a{color:var(--grn)}
</style></head><body>
<div class="hdr"><div class="mark">DS</div><div style="flex:1">
  <div class="title">DARK<b>SEC</b> // C5 DECK<span class="cursor"></span></div>
  <div class="sub">ESP32-C5 &bull; DUAL-BAND OPS DECK</div></div></div>
<div class="stat">
  <div class="chip">CHIP <b id="chip">--</b></div>
  <div class="chip">CH <b id="chan">--</b></div>
  <div class="chip">CLIENTS <b id="cli">--</b></div>
  <div class="chip hot">OP <b id="atk">IDLE</b></div>
  <div class="chip">TX <b id="tx">--</b></div>
  <div class="chip">GPS <b id="gps">OFF</b></div>
</div>

<div class="tabs">
  <button data-t="recon" class="on">RECON</button>
  <button data-t="off" class="danger">OFFENSE</button>
  <button data-t="mon">MONITOR</button>
  <button data-t="ble">BLE</button>
  <button data-t="war">WARDRIVE</button>
  <button data-t="sync">SYNC</button>
  <button data-t="loot">LOOT</button>
</div>

<!-- RECON -->
<div class="tab on" id="t-recon">
  <div class="bar">
    <div class="seg" id="band"><button data-b="0" class="on">2.4G</button><button data-b="1">5G</button><button data-b="2">BOTH</button></div>
    <button class="btn" id="scan">&gt; SCAN</button>
  </div>
  <div class="panel"><h2>NETWORKS <span id="cnt" style="color:var(--dim)"></span></h2>
    <div style="overflow-x:auto"><table><thead><tr><th>SSID</th><th>BSSID</th><th>SIG</th><th>CH</th><th>BAND</th><th>ENC</th></tr></thead>
    <tbody id="rows"><tr><td colspan="6" style="color:var(--dim)">// no scan yet</td></tr></tbody></table></div>
  </div>
</div>

<!-- OFFENSE -->
<div class="tab" id="t-off">
  <div class="panel danger"><h2>&#9760; OFFENSIVE OPS</h2><div class="pad">
    <div class="note">AUTHORIZED TESTING ONLY &mdash; use only on networks you own or are contracted to assess.</div>
    <div class="live" id="live"><span class="dot"></span><span id="livetxt">operation active</span>
      <button class="btn red" style="flex:0;min-width:90px;padding:7px 12px" id="stop2">STOP</button></div>
    <label style="margin-top:0">TARGET AP (from scan)</label>
    <select id="tgt"><option value="">-- run SCAN first --</option></select>
    <label>DEAUTH MODE</label>
    <div class="seg" id="mode" style="margin-bottom:10px"><button data-m="0" class="on">BROADCAST</button><button data-m="1">CLIENT-SPECIFIC</button></div>
    <div id="clientDiv" style="display:none"><label>TARGET CLIENT MAC</label><input id="client" type="text" placeholder="AA:BB:CC:DD:EE:FF"></div>
    <div class="row2">
      <div><label>SECS</label><input id="dsecs" type="number" value="30" min="1" max="600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn red" id="deauth" style="width:100%">&gt; DEAUTH</button></div>
    </div>
    <button class="btn red" id="autohs" style="width:100%;margin-top:8px">&gt; AUTO-HANDSHAKE (deauth+capture)</button>
    <label>BEACON SSIDS (1/line)</label>
    <textarea id="ssids">FBI_Surveillance_Van
DARKSEC_HONEYPOT
Free_WiFi
Definitely_Not_A_Trap</textarea>
    <div class="row2"><div><label>SECS</label><input id="bsecs" type="number" value="60" min="1" max="600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn red" id="beacon" style="width:100%">&gt; BEACON</button></div></div>
    <label>WIFI JAMMER (multi-channel deauth)</label>
    <div class="row2"><div><label>SECS</label><input id="jsecs" type="number" value="60" min="1" max="600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn red" id="jammer" style="width:100%">&gt; JAMMER</button></div></div>
    <button class="btn red" id="stop" style="width:100%;margin-top:10px">&#9632; STOP ALL OPS</button>
  </div></div>
  <div class="panel"><h2>CLIENTS / STATIONS</h2>
    <div style="overflow-x:auto"><table><thead><tr><th>CLIENT MAC</th><th>CONNECTED TO</th><th>SIG</th><th>PKTS</th></tr></thead>
    <tbody id="clirows"><tr><td colspan="4" style="color:var(--dim)">// none yet</td></tr></tbody></table></div>
  </div>
</div>

<!-- MONITOR -->
<div class="tab" id="t-mon">
  <div class="panel"><h2>&#128225; MONITOR / DEFENSE</h2><div class="pad">
    <div class="row2"><div><label>SECS</label><input id="msecs" type="number" value="300" min="10" max="900"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn" id="monitor" style="width:100%;color:var(--grn2)">&gt; START MONITOR</button></div></div>
    <label>PMKID CAPTURE</label>
    <div class="row2"><div><label>SECS</label><input id="psecs" type="number" value="120" min="1" max="600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn" id="pmkid" style="width:100%;color:var(--grn2)">&gt; PMKID</button></div></div>
    <label>FLOCK / EVIL-TWIN DETECT</label>
    <div class="row2"><div><label>SECS</label><input id="fsecs" type="number" value="60" min="1" max="600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn" id="flock" style="width:100%;color:var(--grn2)">&gt; FLOCK</button></div></div>
    <div id="alert" style="display:none;margin-top:10px;padding:8px;border:1px solid var(--red);border-radius:8px;color:var(--red);background:#160a0d">
      &#9888; DEAUTH ATTACK DETECTED &mdash; <span id="dcount">0</span> frames</div>
    <div class="stat" style="margin:10px 0 0">
      <div class="chip">PKTS <b id="cpkts">0</b></div><div class="chip">PROBES <b id="cprobes">0</b></div>
      <div class="chip">HANDSHAKES <b id="ceapol">0</b></div><div class="chip">FLOCKS <b id="cflock">0</b></div></div>
  </div></div>
  <div class="panel"><h2>CAPTURED HANDSHAKES / PMKID</h2>
    <div style="overflow-x:auto"><table><thead><tr><th>AP</th><th>CLIENT</th><th>TYPE</th></tr></thead>
    <tbody id="eaprows"><tr><td colspan="3" style="color:var(--dim)">// none yet</td></tr></tbody></table></div></div>
  <div class="panel"><h2>PROBE REQUESTS</h2>
    <div style="overflow-x:auto"><table><thead><tr><th>CLIENT MAC</th><th>SSID</th><th>HITS</th></tr></thead>
    <tbody id="probrows"><tr><td colspan="3" style="color:var(--dim)">// none yet</td></tr></tbody></table></div></div>
  <div class="panel"><h2>&#9760; FLOCK / EVIL-TWIN</h2>
    <div style="overflow-x:auto"><table><thead><tr><th>SSID</th><th>BSSIDS</th></tr></thead>
    <tbody id="flockrows"><tr><td colspan="2" style="color:var(--dim)">// none yet</td></tr></tbody></table></div></div>
</div>

<!-- BLE -->
<div class="tab" id="t-ble">
  <div class="panel"><h2>&#128242; BLUETOOTH LE SCAN</h2><div class="pad">
    <div class="row2"><div><label>SECS</label><input id="blesecs" type="number" value="30" min="5" max="300"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn" id="blescan" style="width:100%;color:var(--grn2)">&gt; SCAN BLE</button></div></div>
    <div class="note info" style="margin-top:10px">Detects nearby BLE devices &amp; flags unknown <b>trackers following you</b> (AirTag/Find My, Tile, SmartTag).</div>
  </div></div>
  <div class="panel danger"><h2>&#9888; TRACKERS DETECTED</h2>
    <div style="overflow-x:auto"><table><thead><tr><th>ADDR</th><th>TYPE</th><th>SIG</th><th>SEEN</th></tr></thead>
    <tbody id="trkrows"><tr><td colspan="4" style="color:var(--dim)">// none</td></tr></tbody></table></div></div>
  <div class="panel"><h2>BLE DEVICES <span id="blecnt" style="color:var(--dim)"></span></h2>
    <div style="overflow-x:auto"><table><thead><tr><th>ADDR</th><th>NAME</th><th>SIG</th><th>SEEN</th></tr></thead>
    <tbody id="blerows"><tr><td colspan="4" style="color:var(--dim)">// no scan yet</td></tr></tbody></table></div></div>
</div>

<!-- WARDRIVE -->
<div class="tab" id="t-war">
  <div class="panel"><h2>&#128663; WARDRIVE (Wigle CSV)</h2><div class="pad">
    <div class="stat" style="margin:0 0 10px">
      <div class="chip">GPS <b id="wgps">--</b></div>
      <div class="chip">APS LOGGED <b id="waps">0</b></div>
      <div class="chip">TRACK <b id="wtrk">0</b></div>
    </div>
    <canvas id="wmap" width="600" height="300" style="width:100%;height:auto;background:
      linear-gradient(0deg,#060a0e,#04070a);border:1px solid var(--edge);border-radius:10px;
      image-rendering:pixelated;display:block;margin-bottom:10px"></canvas>
    <div class="row2"><div><label>SECS</label><input id="wsecs" type="number" value="600" min="30" max="3600"></div>
      <div style="display:flex;align-items:flex-end"><button class="btn" id="wardrive" style="width:100%;color:var(--grn2)">&gt; START WARDRIVE</button></div></div>
    <button class="btn" id="usegps" style="width:100%;margin-top:8px">&#128205; USE PHONE GPS</button>
    <div class="note info" style="margin-top:10px">Opens the secure GPS bridge (<b>https://192.168.4.1:8443</b>). Your phone will warn about the
      self-signed certificate &mdash; tap <b>Advanced &rarr; Proceed/Visit</b>, then <b>Allow</b> location. Leave that tab open while driving.</div>
    <label>MANUAL COORDS (fallback)</label>
    <div class="row2"><div><input id="mlat" type="text" placeholder="lat e.g. 27.95"></div>
      <div><input id="mlon" type="text" placeholder="lon e.g. -82.46"></div></div>
    <button class="btn" id="setgps" style="width:100%;margin-top:8px">SET COORDS</button>
    <button class="btn red" id="stopwar" style="width:100%;margin-top:10px">&#9632; STOP WARDRIVE</button>
  </div></div>
</div>

<!-- SYNC -->
<div class="tab" id="t-sync">
  <div class="panel"><h2>&#128640; DARKSECLABS SYNC</h2><div class="pad">
    <div class="note info">Pushes your wardrive + BLE findings to <b>darkseclabs.com</b> for points.
      The deck has no internet, so this uses your phone's data connection &mdash; the browser fetches the
      WiGLE CSV from the deck and uploads it with your device API key (from your profile on the site).</div>
    <label>DEVICE API KEY (darkseclabs.com &rarr; profile &rarr; device API key)</label>
    <input id="dkey" type="text" placeholder="paste your API key" autocomplete="off" spellcheck="false">
    <div class="row2">
      <div><button class="btn" id="savekey" style="width:100%">SAVE KEY</button></div>
      <div><button class="btn" id="sync" style="width:100%;color:var(--grn2)">&gt; SYNC TO DARKWARS</button></div>
    </div>
    <div class="stat" style="margin:10px 0 0">
      <div class="chip">SITE <b id="syncsite">--</b></div>
      <div class="chip">RESULT <b id="syncres">--</b></div>
      <div class="chip">ROWS <b id="syncrows">0</b></div>
    </div>
    <div class="note" id="syncerr" style="display:none;margin-top:10px"></div>
  </div></div>

  <div class="panel"><h2>&#128279; DIRECT UPLOAD (deck does it itself)</h2><div class="pad">
    <div class="note info">Give the deck internet &mdash; your home WiFi or a phone hotspot &mdash; and it uploads the
      WiGLE CSV <b>from the device</b> to darkseclabs.com and WiGLE. It connects, uploads, then disconnects, so the
      dashboard may blink while it talks.</div>
    <label>WIFI SSID (home / hotspot)</label>
    <input id="wssid" type="text" placeholder="MyNetwork" autocomplete="off" spellcheck="false">
    <label>WIFI PASSWORD</label>
    <input id="wpass" type="password" placeholder="&#9679;&#9679;&#9679;&#9679;&#9679;&#9679;&#9679;&#9679;" autocomplete="off">
    <div class="row2">
      <div><button class="btn" id="netcon" style="width:100%;color:var(--grn2)">&gt; CONNECT</button></div>
      <div><button class="btn red" id="netdis" style="width:100%">DISCONNECT</button></div>
    </div>
    <label>WIGLE API NAME (api.wigle.net &rarr; account &rarr; API)</label>
    <input id="wglname" type="text" autocomplete="off" spellcheck="false">
    <label>WIGLE API KEY</label>
    <input id="wglkey" type="password" autocomplete="off">
    <div class="row2">
      <div><button class="btn" id="netsave" style="width:100%">SAVE WIFI + WIGLE</button></div>
    </div>
    <div class="stat" style="margin:10px 0 0">
      <div class="chip">DECK NET <b id="dnet">--</b></div>
      <div class="chip">IP <b id="dip">--</b></div>
      <div class="chip">RESULT <b id="upr">--</b></div>
    </div>
    <div class="row2">
      <div><button class="btn" id="updw" style="width:100%;color:var(--grn2)">&gt; UPLOAD &rarr; DARKWARS</button></div>
      <div><button class="btn" id="upwgl" style="width:100%;color:var(--grn2)">&gt; UPLOAD &rarr; WIGLE</button></div>
    </div>
    <div class="note" id="uperr" style="display:none;margin-top:10px"></div>
  </div></div>
</div>

<!-- LOOT -->
<div class="tab" id="t-loot">
  <div class="panel"><h2>&#128190; SD / LOOT <span id="sdstat" style="color:var(--dim)"></span></h2>
    <div style="overflow-x:auto"><table><thead><tr><th>FILE</th><th>SIZE</th><th></th></tr></thead>
    <tbody id="sdrows"><tr><td colspan="3" style="color:var(--dim)">// no card / no files</td></tr></tbody></table></div></div>
</div>

<div class="foot"><div class="log" id="log">// deck online</div></div>
<script>
let band=0,deauthMode=0,lastAps=[];
const $=s=>document.querySelector(s);
function log(m){$('#log').textContent='// '+m;}
document.querySelectorAll('.tabs button').forEach(b=>b.onclick=()=>{
  document.querySelectorAll('.tabs button').forEach(x=>x.classList.remove('on'));b.classList.add('on');
  document.querySelectorAll('.tab').forEach(t=>t.classList.remove('on'));
  document.getElementById('t-'+b.dataset.t).classList.add('on');});
document.querySelectorAll('#band button').forEach(b=>b.onclick=()=>{band=+b.dataset.b;
  document.querySelectorAll('#band button').forEach(x=>x.classList.remove('on'));b.classList.add('on');});
document.querySelectorAll('#mode button').forEach(b=>b.onclick=()=>{deauthMode=+b.dataset.m;
  document.querySelectorAll('#mode button').forEach(x=>x.classList.remove('on'));b.classList.add('on');
  $('#clientDiv').style.display=deauthMode?'block':'none';});
function sigCls(r){return r>=-60?'g':r>=-75?'y':'r';}
function bars(r){let n=r>=-55?4:r>=-67?3:r>=-78?2:r>=-88?1:0;return '█'.repeat(n)+'░'.repeat(4-n);}
function esc(s){return (s||'').replace(/[<>&]/g,c=>({'<':'&lt;','>':'&gt;','&':'&amp;'}[c]));}
function kb(n){return n<1024?n+'B':n<1048576?(n/1024).toFixed(1)+'K':(n/1048576).toFixed(2)+'M';}

let trk=[],apMarks=[],lastWd=0,lastPos=null;
async function status(){try{let s=await(await fetch('/api/status')).json();
  $('#chip').textContent=s.chip;$('#chan').textContent=s.ch;$('#cli').textContent=s.clients;
  $('#tx').textContent=s.tx;$('#atk').textContent=s.wardrive?'WARDRIVE':s.atk;
  $('#gps').textContent=s.gps?'LOCK':'OFF';$('#wgps').textContent=s.gps?(s.lat+', '+s.lon):'no fix';$('#waps').textContent=s.wd_aps;
  const on=(s.atk!=='IDLE')||s.wardrive;$('#live').classList.toggle('on',on);$('#atk').parentElement.classList.toggle('hot',on);
  if(s.gps){const p={la:+s.lat,lo:+s.lon};
    if(!lastPos||Math.abs(p.la-lastPos.la)>1e-6||Math.abs(p.lo-lastPos.lo)>1e-6){trk.push(p);lastPos=p;if(trk.length>2000)trk.shift();}
    if(s.wd_aps>lastWd){apMarks.push(p);}}
  lastWd=s.wd_aps;$('#wtrk').textContent=trk.length;drawMap();
}catch(e){}}

function drawMap(){const cv=$('#wmap');if(!cv)return;const x=cv.getContext('2d');const W=cv.width,H=cv.height;
  x.clearRect(0,0,W,H);
  x.strokeStyle='#0e1a22';x.lineWidth=1;for(let i=0;i<=8;i++){x.beginPath();x.moveTo(i*W/8,0);x.lineTo(i*W/8,H);x.stroke();
    x.beginPath();x.moveTo(0,i*H/8);x.lineTo(W,i*H/8);x.stroke();}
  const pts=trk.concat(apMarks);if(pts.length<1){x.fillStyle='#5c7080';x.font='12px monospace';x.fillText('// GPS trail appears here once you have a fix + movement',12,H/2);return;}
  let laMin=1e9,laMax=-1e9,loMin=1e9,loMax=-1e9;pts.forEach(p=>{laMin=Math.min(laMin,p.la);laMax=Math.max(laMax,p.la);loMin=Math.min(loMin,p.lo);loMax=Math.max(loMax,p.lo);});
  const pad=18,dLa=(laMax-laMin)||1e-4,dLo=(loMax-loMin)||1e-4;
  const sc=Math.min((W-2*pad)/dLo,(H-2*pad)/dLa);
  const tx=p=>pad+(p.lo-loMin)*sc, ty=p=>H-pad-(p.la-laMin)*sc;
  // trail
  x.strokeStyle='#39ff14';x.lineWidth=2;x.beginPath();trk.forEach((p,i)=>{i?x.lineTo(tx(p),ty(p)):x.moveTo(tx(p),ty(p));});x.stroke();
  // AP discovery marks
  x.fillStyle='#ff2e4e';apMarks.forEach(p=>{x.beginPath();x.arc(tx(p),ty(p),2.5,0,7);x.fill();});
  // current pos
  if(lastPos){x.fillStyle='#0aff9d';x.beginPath();x.arc(tx(lastPos),ty(lastPos),5,0,7);x.fill();
    x.strokeStyle='#0aff9d';x.globalAlpha=.4;x.beginPath();x.arc(tx(lastPos),ty(lastPos),10,0,7);x.stroke();x.globalAlpha=1;}
}

async function blescan(){const secs=$('#blesecs').value;log('BLE scan '+secs+'s...');
  try{await fetch(`/api/ble?secs=${secs}`);}catch(e){}log('scanning BLE — watch for trackers');}
async function blePoll(){try{let d=await(await fetch('/api/ble/list')).json();
  $('#blecnt').textContent='['+d.n+']';
  let trk2=d.devices.filter(x=>x.kind!=='BLE'&&x.kind!=='NAMED');
  $('#trkrows').innerHTML=trk2.length?trk2.map(x=>`<tr><td style="color:#8fb0c4">${x.addr}</td><td class="r">${x.kind}</td>
    <td class="sig ${sigCls(x.rssi)}">${x.rssi}</td><td>${x.hits}</td></tr>`).join('')
    :'<tr><td colspan="4" style="color:var(--dim)">// none</td></tr>';
  $('#blerows').innerHTML=d.devices.length?d.devices.map(x=>`<tr><td style="color:#8fb0c4">${x.addr}</td>
    <td class="ssid">${x.name?esc(x.name):'<i style="color:#5c7080">[no name]</i>'}</td>
    <td class="sig ${sigCls(x.rssi)}">${x.rssi}</td><td>${x.hits}</td></tr>`).join('')
    :'<tr><td colspan="4" style="color:var(--dim)">// no scan yet</td></tr>';
}catch(e){}}

async function scan(){const b=$('#scan');if(b.classList.contains('busy'))return;
  b.classList.add('busy');b.textContent='> SCANNING...';log('scanning '+['2.4G','5G','both'][band]+' ...');
  try{let d=await(await fetch('/api/scan?band='+band)).json();lastAps=d.aps;
    $('#rows').innerHTML=d.aps.map(a=>`<tr><td class="ssid">${a.ssid?esc(a.ssid):'<i style="color:#5c7080">&lt;hidden&gt;</i>'}</td>
      <td style="color:#8fb0c4;font-size:11px">${a.bssid}</td><td class="sig ${sigCls(a.rssi)}">${bars(a.rssi)} ${a.rssi}</td>
      <td>${a.ch}</td><td>${a.band}</td><td><span class="enc ${a.open?'open':''}">${a.enc}</span></td></tr>`).join('')
      ||'<tr><td colspan="6" style="color:var(--dim)">// nothing found</td></tr>';
    $('#cnt').textContent='['+d.aps.length+']';
    $('#tgt').innerHTML='<option value="">-- select target --</option>'+d.aps.map(a=>
      `<option value="${a.bssid}|${a.ch}">${a.ch>14?'5G':'2.4'} ch${a.ch} ${a.rssi} ${esc(a.ssid)||'[hidden]'}</option>`).join('');
    log('found '+d.aps.length+' networks in '+d.ms+'ms');
  }catch(e){log('scan error: '+e);}b.classList.remove('busy');b.textContent='> SCAN';}

async function deauth(){const v=$('#tgt').value;if(!v){log('select target AP');return;}const [bssid,ch]=v.split('|');const secs=$('#dsecs').value;
  if(deauthMode && !$('#client').value){log('enter client MAC');return;}
  const url=deauthMode?`/api/deauth?bssid=${bssid}&ch=${ch}&client=${$('#client').value}&secs=${secs}`:`/api/deauth?bssid=${bssid}&ch=${ch}&secs=${secs}`;
  log('deauth '+bssid+' ...');try{await fetch(url);}catch(e){}log('deauth active');}
async function autohs(){const v=$('#tgt').value;if(!v){log('select target AP');return;}const [bssid,ch]=v.split('|');const secs=$('#dsecs').value;
  log('auto-handshake '+bssid+' ...');try{await fetch(`/api/autohs?bssid=${bssid}&ch=${ch}&secs=${secs}`);}catch(e){}log('auto-handshake → SD');}
async function beacon(){const s=encodeURIComponent($('#ssids').value);const secs=$('#bsecs').value;log('beacon spam...');try{await fetch(`/api/beacon?ssids=${s}&secs=${secs}`);}catch(e){}}
async function jammer(){const secs=$('#jsecs').value;log('jammer (all ch)...');try{await fetch(`/api/jammer?secs=${secs}`);}catch(e){}log('JAMMER ACTIVE');}
async function monitor(){const secs=$('#msecs').value;log('monitor...');try{await fetch(`/api/monitor?secs=${secs}`);}catch(e){}}
async function pmkid(){const secs=$('#psecs').value;log('PMKID...');try{await fetch(`/api/pmkid?secs=${secs}`);}catch(e){}}
async function flock(){const secs=$('#fsecs').value;log('flock...');try{await fetch(`/api/flock?secs=${secs}`);}catch(e){}}
async function wardrive(){const secs=$('#wsecs').value;log('wardriving → wardrive.csv (open GPS bridge for coords)');try{await fetch(`/api/wardrive?secs=${secs}`);}catch(e){}}
async function setgps(){const la=$('#mlat').value,lo=$('#mlon').value;if(!la||!lo){log('enter lat & lon');return;}
  const t=new Date().toISOString().slice(0,19).replace('T',' ');await fetch(`/api/gps?lat=${la}&lon=${lo}&t=${encodeURIComponent(t)}`).catch(()=>{});log('coords set');}
async function stop(){try{await fetch('/api/stop');}catch(e){}log('stopped — files saved');sd();}

async function capture(){try{let c=await(await fetch('/api/capture')).json();
  $('#cpkts').textContent=c.pkts;$('#cprobes').textContent=c.probes.length;$('#ceapol').textContent=c.eapol.length;$('#cflock').textContent=c.flock.length;
  $('#dcount').textContent=c.deauth;$('#alert').style.display=c.deauth>20?'block':'none';
  $('#eaprows').innerHTML=c.eapol.map(e=>`<tr><td style="color:#8fb0c4">${e.ap}</td><td style="color:#8fb0c4">${e.client}</td>
    <td><span class="enc ${e.kind==='PMKID'?'open':''}">${e.kind}</span></td></tr>`).join('')||'<tr><td colspan="3" style="color:var(--dim)">// none yet</td></tr>';
  $('#probrows').innerHTML=c.probes.map(p=>`<tr><td style="color:#8fb0c4">${p.mac}</td><td class="ssid">${p.ssid?esc(p.ssid):'<i style="color:#5c7080">[broadcast]</i>'}</td><td>${p.hits}</td></tr>`).join('')||'<tr><td colspan="3" style="color:var(--dim)">// none yet</td></tr>';
  $('#flockrows').innerHTML=c.flock.map(f=>`<tr><td class="ssid r">${esc(f.ssid)}</td><td class="r">${f.bssids} BSSIDs</td></tr>`).join('')||'<tr><td colspan="2" style="color:var(--dim)">// none yet</td></tr>';
  if(c.clients)$('#clirows').innerHTML=c.clients.map(x=>`<tr><td style="color:#8fb0c4">${x.mac}</td><td style="color:#8fb0c4">${x.bssid}</td>
    <td class="sig ${sigCls(x.rssi)}">${x.rssi}</td><td>${x.hits}</td></tr>`).join('')||'<tr><td colspan="4" style="color:var(--dim)">// none yet</td></tr>';
}catch(e){}}

async function sd(){try{let s=await(await fetch('/api/sd')).json();
  $('#sdstat').textContent=s.ready?(s.pcap?'· REC '+kb(s.bytes):'· ready'):'· NO CARD';
  $('#sdrows').innerHTML=s.files.length?s.files.map(f=>{let nm=f.name.split('/').pop();
    return `<tr><td style="color:var(--grn2)">${nm}</td><td>${kb(f.size)}</td><td><a href="/api/sd/get?f=${nm}" download>↓ GET</a></td></tr>`;}).join('')
    :'<tr><td colspan="3" style="color:var(--dim)">// no files yet</td></tr>';}catch(e){}}

$('#scan').onclick=scan;$('#deauth').onclick=deauth;$('#autohs').onclick=autohs;$('#beacon').onclick=beacon;$('#jammer').onclick=jammer;
$('#monitor').onclick=monitor;$('#pmkid').onclick=pmkid;$('#flock').onclick=flock;
$('#wardrive').onclick=wardrive;
$('#usegps').onclick=()=>{window.open('https://192.168.4.1:8443/','_blank');log('opened secure GPS bridge — accept cert + allow location');};
$('#setgps').onclick=setgps;
$('#blescan').onclick=blescan;
$('#stop').onclick=stop;$('#stop2').onclick=stop;$('#stopwar').onclick=stop;

async function cfgLoad(){try{let c=await(await fetch('/api/config')).json();
  $('#syncsite').textContent=c.site.replace('https://','');$('#dkey').value=c.apikey||'';}catch(e){}}
$('#savekey').onclick=async()=>{const k=$('#dkey').value.trim();if(!k){log('enter API key first');return;}
  await fetch('/api/sync?key='+encodeURIComponent(k)).catch(()=>{});log('API key saved on deck');};
$('#sync').onclick=async()=>{const b=$('#sync');if(b.classList.contains('busy'))return;
  b.classList.add('busy');b.textContent='> SYNCING...';$('#syncerr').style.display='none';$('#syncres').textContent='--';
  try{
    const key=$('#dkey').value.trim();if(!key)throw new Error('paste your device API key first');
    const csv=await(await fetch('/api/wd/csv?ble=1')).text();
    const rows=csv.trim().split('\n').filter(l=>l&&!l.startsWith('WigleWifi')&&!l.startsWith('MAC,')).length;
    if(!rows)throw new Error('no data yet — run a wardrive (or BLE scan with GPS) first');
    $('#syncrows').textContent=rows;log('uploading '+rows+' rows to darkseclabs...');
    const r=await fetch('https://darkseclabs.com/api/upload/wigle',
      {method:'POST',headers:{'X-API-Key':key,'Content-Type':'text/plain'},body:csv});
    const d=await r.json();
    if(!d.ok)throw new Error(d.error||('HTTP '+r.status));
    $('#syncres').textContent='+'+d.points_earned+' pts';
    log('SYNC OK: +'+d.new_networks+' AP +'+d.new_ble+' BLE → +'+d.points_earned+' pts');
    if(d.wigle&&!d.wigle.ok)log('wigle: '+d.wigle.message);
  }catch(e){$('#syncerr').style.display='block';$('#syncerr').textContent='ERROR: '+e.message;log('sync failed: '+e.message);}
  b.classList.remove('busy');b.textContent='> SYNC TO DARKWARS';};

async function netLoad(){try{let n=await(await fetch('/api/net')).json();
  $('#dnet').textContent=n.connected?'UP':'DOWN';$('#dip').textContent=n.connected?n.ip:'--';
  $('#wssid').value=n.ssid||'';$('#wglname').value=n.wglname||'';$('#wglkey').value='';
}catch(e){}}
$('#netsave').onclick=async()=>{const q='ssid='+encodeURIComponent($('#wssid').value)+'&pass='+encodeURIComponent($('#wpass').value)+
  '&wglname='+encodeURIComponent($('#wglname').value)+'&wglkey='+encodeURIComponent($('#wglkey').value);
  await fetch('/api/net/set?'+q).catch(()=>{});log('saved WiFi + WiGLE keys');$('#wpass').value='';netLoad();};
$('#netcon').onclick=async()=>{log('connecting deck to WiFi...');$('#dnet').textContent='...';
  await fetch('/api/net/connect').catch(()=>{});log('deck connect done');netLoad();};
$('#netdis').onclick=async()=>{await fetch('/api/net/disconnect').catch(()=>{});netLoad();};
async function up(url,label){$('#uperr').style.display='none';$('#upr').textContent='...';log(label+' uploading from deck — takes ~10-40s');
  try{let d=await(await fetch(url)).json();
    if(d.ok){$('#upr').textContent=label==='DARKWARS'?('+'+d.pts+' pts'):('HTTP '+d.http);log(label+' upload OK');}
    else{$('#upr').textContent='FAIL';$('#uperr').style.display='block';
      $('#uperr').textContent='ERROR: '+(d.error||('HTTP '+d.http))+((d.detail)?(' — '+d.detail):'');}
  }catch(e){$('#upr').textContent='FAIL';$('#uperr').style.display='block';$('#uperr').textContent='ERROR: '+e.message;}
  netLoad();}
$('#updw').onclick=()=>up('/api/upload/darkwars','DARKWARS');
$('#upwgl').onclick=()=>up('/api/upload/wigle','WIGLE');

status();sd();cfgLoad();netLoad();setInterval(status,2000);setInterval(capture,2500);setInterval(sd,4000);setInterval(blePoll,2500);
</script></body></html>
)HTMLDOC";
