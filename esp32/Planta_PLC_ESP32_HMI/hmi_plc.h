// Pagina de la HMI en MODO_PLC (supervision del PLC T100MD). Generada desde hmi_plc.html · Rev. F 05/12/2026
#pragma once
#include <pgmspace.h>
const char HMI_PLC_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang="es"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Ingenio Minero · HMI</title>
<link rel="manifest" href="/manifest.json"><link rel="icon" type="image/png" href="/favicon.png"><link rel="apple-touch-icon" href="/apple-touch-icon.png">
<meta name="theme-color" content="#1c2530">
<style>
:root{--bg:#e6e9ec;--pn:#fff;--ln:#d3d8dd;--tx:#1f2933;--mu:#69737d;--hd:#1c2530;--run:#2f9e44;--off:#9aa3ab;--al:#e03131;--wa:#f08c00;--ac:#0b7285;--man:#7048e8}
*{box-sizing:border-box}html,body{margin:0}body{font:14px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;background:var(--bg);color:var(--tx)}
header{background:var(--hd);color:#e9ecef;padding:12px 16px;display:flex;flex-wrap:wrap;gap:10px 18px;align-items:center}
header .t b{display:block;font-size:16px;letter-spacing:.06em}header .t small{color:#9aa5b1;font-size:12px}
header .sp{flex:1}.pill{display:inline-flex;align-items:center;gap:7px;padding:5px 12px;border-radius:999px;font-weight:700;font-size:13px;background:#2c3844;color:#e9ecef;white-space:nowrap}
.pill i{width:9px;height:9px;border-radius:50%;background:var(--off)}#clk{color:#9aa5b1;font-variant-numeric:tabular-nums;font-size:13px}
#ban{display:none;background:var(--al);color:#fff;padding:9px 16px;font-weight:700}#ban.on{display:block}
nav{display:flex;gap:2px;background:#26323e;padding:0 10px;overflow-x:auto}nav a{color:#b8c2cc;text-decoration:none;padding:11px 14px;font-weight:600;white-space:nowrap;border-bottom:3px solid transparent}
nav a.on{color:#fff;border-bottom-color:#3bc9db}
main{display:none;padding:14px;max-width:1180px;margin:0 auto}main.on{display:grid;gap:12px;grid-template-columns:repeat(12,1fr)}
.c{background:var(--pn);border:1px solid var(--ln);border-radius:8px;padding:12px 14px;grid-column:span 12;min-width:0}
.s3{grid-column:span 3}.s4{grid-column:span 4}.s6{grid-column:span 6}.s8{grid-column:span 8}
@media(max-width:860px){.s3{grid-column:span 6}.s4,.s6,.s8{grid-column:span 12}}
h2{margin:0 0 10px;font-size:12px;letter-spacing:.08em;text-transform:uppercase;color:var(--mu);font-weight:700}
.kpi span{display:block;font-size:11px;letter-spacing:.06em;text-transform:uppercase;color:var(--mu);font-weight:700}.kpi b{font-size:26px;font-variant-numeric:tabular-nums}.kpi small{color:var(--mu)}
.eqs{display:grid;grid-template-columns:repeat(5,1fr);gap:12px;grid-column:span 12}@media(max-width:1100px){.eqs{grid-template-columns:repeat(3,1fr)}}@media(max-width:700px){.eqs{grid-template-columns:1fr}}
.eq{background:var(--pn);border:1px solid var(--ln);border-left:5px solid var(--off);border-radius:8px;padding:12px 14px}
.eq.run{border-left-color:var(--run)}.eq.al{border-left-color:var(--al)}
.eqh{display:flex;justify-content:space-between;align-items:baseline;gap:8px;margin-bottom:8px}.eqh b{font-size:16px}.eqh small{color:var(--mu);display:block;font-size:12px}
.st{font-size:11px;font-weight:800;letter-spacing:.06em;padding:3px 8px;border-radius:4px;background:#eef0f2;color:var(--mu);white-space:nowrap}
.st.run{background:#e6f4ea;color:#1e7b34}.st.al{background:#fdecec;color:#c92a2a}.st.wa{background:#fff4e0;color:#b35c00}.st.man{background:#efe9fd;color:#5f3dc4}
.sig{display:flex;align-items:center;gap:8px;padding:5px 0;border-top:1px solid #f0f2f4;font-size:13px}.sig:first-of-type{border-top:0}
.sig i{width:10px;height:10px;border-radius:50%;background:#d0d5da;flex:0 0 10px}.sig.on i{background:var(--run)}.sig.al i{background:var(--al)}
.sig em{font-style:normal;color:var(--mu);font-size:11px;margin-left:auto;font-variant-numeric:tabular-nums}
svg text{font:600 12px system-ui,sans-serif;fill:#495057}svg .tg{font-size:11px;fill:#868e96}
.sh{fill:#f1f3f5;stroke:#868e96;stroke-width:2}.g.run .sh{stroke:var(--run);fill:#e9f6ec}.g.al .sh{stroke:var(--al);fill:#fdecec}
.belt{stroke:#495057;stroke-width:3;fill:none}.g.run .belt{stroke:var(--run);stroke-dasharray:10 8;animation:mv .8s linear infinite}
@keyframes mv{to{stroke-dashoffset:-18}}@media(prefers-reduced-motion:reduce){.g.run .belt{animation:none}}
.vib{stroke:var(--run);stroke-width:2;fill:none;opacity:0}.g.run .vib{opacity:1}
.ch{stroke:#adb5bd;stroke-width:2;fill:none;stroke-dasharray:4 4}
.led{fill:#d0d5da;stroke:#868e96}.led.on{fill:var(--run)}.led.al{fill:var(--al)}
.row{display:flex;flex-wrap:wrap;gap:8px;align-items:center}
input{font:inherit;padding:8px 10px;border:1px solid var(--ln);border-radius:6px;background:#fff;min-width:0}
button{font:inherit;font-weight:700;padding:9px 14px;border-radius:6px;border:1px solid #adb5bd;background:#f1f3f5;color:var(--tx);cursor:pointer}
button:disabled{opacity:.45;cursor:not-allowed}button.pri{background:var(--ac);border-color:var(--ac);color:#fff}
.tiles{display:grid;grid-template-columns:repeat(auto-fill,minmax(160px,1fr));gap:10px}
.tile{padding:16px 12px;text-align:left;border:2px solid var(--ln);background:#fff;border-radius:8px}
.tile b{display:block;font-size:16px}.tile small{color:var(--mu);font-weight:600}.tile.on{border-color:var(--run);background:#e9f6ec}.tile.stop{border-color:#ffc9c9;background:#fff5f5}.tile.stop b{color:#c92a2a}
.note{color:var(--mu);font-size:12.5px}.msg{font-weight:700;color:var(--al)}
.bar{height:8px;background:#eef0f2;border-radius:4px;overflow:hidden;min-width:80px}.bar i{display:block;height:100%;background:var(--run)}
.bar i.wa{background:var(--wa)}.bar i.al{background:var(--al)}
table{width:100%;border-collapse:collapse;font-size:13px}th,td{text-align:left;padding:7px 6px;border-top:1px solid #eef0f2;vertical-align:middle}th{color:var(--mu);font-size:11px;text-transform:uppercase;letter-spacing:.05em;border-top:0}
td.n{font-variant-numeric:tabular-nums;white-space:nowrap}
.al1{border-left:4px solid var(--al);background:#fff5f5;padding:9px 12px;border-radius:4px;margin-bottom:6px;font-weight:700}
.ok1{color:var(--run);font-weight:700}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:4px 14px}
.who{display:flex;gap:10px;align-items:center;padding:8px 0;border-top:1px solid #eef0f2}.who:first-of-type{border-top:0}
.who span{font-size:10px;font-weight:800;letter-spacing:.08em;padding:3px 7px;border-radius:4px;background:#e3fafc;color:var(--ac);min-width:96px;text-align:center}
.who small{display:block;color:var(--mu)}
.sn{display:inline-grid;place-items:center;width:22px;height:22px;border-radius:50%;background:var(--ac);color:#fff;font-size:12px;margin-right:8px;letter-spacing:0}
.steps{display:grid;grid-template-columns:repeat(5,1fr);gap:8px}@media(max-width:860px){.steps{grid-template-columns:1fr 1fr}}
.stp{border:1px solid var(--ln);border-radius:8px;padding:8px 10px;text-decoration:none;color:var(--tx);background:#fafbfc}.stp b{display:block;font-size:13px}.stp small{color:var(--mu);font-size:12px}
.stp.ok{border-color:#b2dfbf;background:#f1faf3}.stp.ok small{color:#1e7b34}
.cal ol{padding-left:18px;margin:10px 0}.cal ol li{margin:2px 0}
.big{display:flex;align-items:baseline;gap:10px;margin:8px 0}.big span{font-size:11px;font-weight:700;letter-spacing:.06em;text-transform:uppercase;color:var(--mu)}.big b{font-size:30px;font-variant-numeric:tabular-nums}
.bBig{width:100%;padding:16px;font-size:17px;background:var(--wa);border-color:var(--wa);color:#fff;margin:6px 0 10px}
.lamp{display:flex;gap:10px}.lamp div{flex:1;border:2px solid var(--ln);border-radius:8px;padding:10px;text-align:center;font-weight:700}.lamp div small{display:block;color:var(--mu);font-weight:600}
.lamp div.on{border-color:var(--run);background:#e9f6ec}
.in3{display:grid;grid-template-columns:1fr 1fr;gap:8px 12px;margin-top:8px}.in3 label{font-size:12px;color:var(--mu);font-weight:600}.in3 input{width:100%;margin-top:3px}
.tick{color:var(--run);font-weight:800}
</style></head><body>
<header><div class="t"><b>INGENIO MINERO INTELIGENTE</b><small>Planta concentradora · PLC TRILOGIC T100MD-2424+ · HMI ESP32</small></div>
<div class="sp"></div><span class="pill" id="hE"><i></i><span>—</span></span><span class="pill" id="hL"><i></i><span>buscando PLC…</span></span><span id="clk">--:--</span></header>
<div id="ban"></div>
<nav><a href="#planta" data-t="planta">Planta</a><a href="#manual" data-t="manual">Manual</a><a href="#cal" data-t="cal">Calibración</a><a href="#alarmas" data-t="alarmas">Alarmas <span id="nAl"></span></a><a href="#mant" data-t="mant">Mantenimiento</a><a href="#acerca" data-t="acerca">Acerca de</a></nav>

<main id="planta">
 <div class="c s3 kpi"><span>Rocas clasificadas</span><b id="kT">—</b></div>
 <div class="c s3 kpi"><span>Mineral / ganga</span><b id="kMG">—</b> <small id="kLey"></small></div>
 <div class="c s3 kpi"><span>Velocidad CT-03</span><b id="kV">—</b> <small>cm/s</small></div>
 <div class="c s3 kpi"><span>Metal detectado</span><b id="kMe">—</b> <small>piezas</small></div>
 <div class="c"><h2>Línea de proceso</h2>
 <div style="overflow-x:auto"><svg viewBox="0 0 1012 270" width="100%" style="min-width:760px" role="img" aria-label="Diagrama de la línea de proceso">
  <defs><clipPath id="hop"><polygon points="232,48 330,48 300,132 262,132"/></clipPath></defs>
  <g class="g" id="gCT01"><line class="belt" x1="30" y1="215" x2="215" y2="70"/><circle class="sh" cx="30" cy="215" r="9"/><circle class="sh" cx="215" cy="70" r="9"/>
   <text x="60" y="250">CT-01</text><text class="tg" x="60" y="264">cinta de carga · O9</text></g>
  <g class="g" id="gTK"><rect id="tkL" x="230" y="132" width="102" height="0" fill="#a5d8ff" clip-path="url(#hop)"/>
   <polygon class="sh" points="232,48 330,48 300,132 262,132" fill="none" style="fill-opacity:.25"/>
   <circle class="led" id="dLSH" cx="338" cy="66" r="6"/><text class="tg" x="348" y="70">LSH</text>
   <circle class="led" id="dLSL" cx="327" cy="98" r="6"/><text class="tg" x="337" y="102">LSL</text>
   <text x="250" y="34">TK-2</text><text class="tg" id="tkT" x="285" y="34">—</text></g>
  <path class="ch" d="M281 134 L281 150 L330 150"/>
  <g class="g" id="gZR"><rect class="sh" x="330" y="146" width="140" height="24" rx="4" transform="rotate(8 400 158)"/>
   <path class="vib" d="M345 128 l8 6 l-8 6 M470 140 l8 6 l-8 6"/><text x="365" y="205">ZR-01</text><text class="tg" x="345" y="219">zaranda · O3</text></g>
  <path class="ch" d="M470 172 L495 172 L495 190"/>
  <g class="g" id="gAV"><path class="sh" d="M488 190 L620 190 L620 206 L488 206 Z"/>
   <path class="vib" d="M500 222 l6 -5 l6 5 l6 -5 l6 5 M590 222 l6 -5 l6 5 l6 -5 l6 5"/>
   <text x="520" y="250">AV-01</text><text class="tg" x="497" y="264">alimentador · O2</text></g>
  <g id="gMD"><rect class="sh" x="560" y="150" width="46" height="24" rx="4"/><text class="tg" x="566" y="166">MD-01</text><circle class="led" id="dMD" cx="583" cy="140" r="6"/></g>
  <path class="ch" d="M620 198 L645 198 L645 214"/>
  <g class="g" id="gCT03"><line class="belt" x1="640" y1="222" x2="925" y2="222"/><circle class="sh" cx="640" cy="222" r="9"/><circle class="sh" cx="925" cy="222" r="9"/>
   <rect class="sh" x="720" y="168" width="96" height="46" rx="5" style="fill-opacity:.4"/><text x="750" y="188">XRT</text>
   <circle class="led" id="dPR" cx="742" cy="202" r="6"/><circle class="led" id="dCL" cx="792" cy="202" r="6"/><text class="tg" x="730" y="160">I5 pres · I6 color</text>
   <text x="760" y="250">CT-03</text><text class="tg" x="712" y="264">clasificadora XRT · O1</text></g>
  <g class="g" id="gAL"><line id="flap" x1="940" y1="200" x2="975" y2="185" stroke="#495057" stroke-width="5" stroke-linecap="round"/>
   <text class="tg" x="930" y="172">aleta · O7</text></g>
  <rect x="918" y="240" width="40" height="24" fill="none" stroke="#868e96"/><text class="tg" x="922" y="256">ganga</text>
  <rect x="964" y="240" width="44" height="24" fill="none" stroke="#868e96"/><text class="tg" x="966" y="256">mineral</text>
 </svg></div>
 <div class="note">Rocas del mineral (oscuras) → la aleta las desvía a su bandeja · ganga (clara) → sigue recto. Verde = en marcha · rojo = alarma.</div></div>
 <div class="eqs" id="eqs"></div>
 <div class="c s6"><h2>Mando y seguridad</h2><div class="grid2" id="mando"></div></div>
 <div class="c s6"><h2>Última roca</h2><div class="grid2" id="roca"></div></div>
</main>

<main id="manual">
 <div class="c"><div class="eqh"><div><b>Modo manual · mando por equipo</b><small>Selector en MAN y REARME para habilitar. PARO y la seta apagan todo al instante; si el celular pierde la conexión, el PLC apaga lo manual a los 2 s.</small></div><span class="st" id="mSt">—</span></div>
  <div class="row" style="margin:6px 0 12px"><input id="key" class="kop" type="password" placeholder="Clave de operador" style="width:180px"><span class="msg" id="mMsg"></span></div>
  <div class="tiles">
   <button class="tile mb" data-b="1" data-o="1"><b>CT-03</b><small>Clasificadora · O1</small></button>
   <button class="tile mb" data-b="2" data-o="2"><b>AV-01</b><small>Alimentador · O2</small></button>
   <button class="tile mb" data-b="4" data-o="3"><b>ZR-01</b><small>Zaranda · O3</small></button>
   <button class="tile mb" data-b="8" data-o="9"><b>CT-01</b><small>Cinta de carga · O9</small></button>
   <button class="tile" id="bAl"><b>Aleta</b><small>Un golpe · O7</small></button>
   <button class="tile stop" id="bOff"><b>Apagar todo</b><small>Detiene lo manual</small></button>
  </div></div>
 <div class="c s8"><h2>Lectura en vivo</h2><div id="viv"></div></div>
 <div class="c s4"><h2>¿Vas a calibrar?</h2><p class="note" style="margin:0 0 10px">Los ajustes de encoder, cinta, sensores XRT y aleta están en la pestaña <b>Calibración</b>, en orden y con asistentes. Desde ahí también puedes mover CT-03 y dar golpes de aleta.</p><a href="#cal"><button class="pri">Ir a Calibración</button></a></div>
</main>

<main id="cal">
 <div class="c"><div class="eqh"><div><b>Calibración de la planta</b><small>Sigue los pasos en orden: cada uno se apoya en el anterior. Lo que necesita la cinta en marcha se hace en modo MANUAL (selector en MAN + REARME).</small></div><span class="st" id="cRev">—</span></div>
  <div class="row" style="margin:6px 0 10px"><input id="key2" class="kop" type="password" placeholder="Clave de operador" style="width:180px">
   <button class="mq" id="qCT">CT-03 · arrancar</button><button class="mq" id="qAl">Golpe de aleta</button><span class="note" id="qSt"></span><span class="msg" id="cMsg"></span></div>
  <div class="steps" id="steps"></div></div>

 <div class="c s6 cal" id="k1"><h2><span class="sn">1</span>Encoder SE-03 · mm de banda por pulso</h2>
  <div class="kpi"><span>Valor actual</span><b id="c1v">—</b> <small>mm/pulso</small></div>
  <ol class="note"><li>Marca la banda (cinta o tiza) junto a un punto fijo del bastidor.</li><li>Pulsa <b>Iniciar</b>.</li><li>Haz avanzar la banda al menos 1 m (CT-03 · arrancar) y detenla.</li><li>Mide con regla cuánto avanzó la marca, escríbelo en mm y pulsa <b>Calcular</b>.</li></ol>
  <div class="big"><span>Pulsos contados</span><b id="c1n">—</b></div>
  <div class="row"><button id="b1i">Iniciar</button><input id="i1mm" type="number" inputmode="decimal" placeholder="medido (mm)" style="width:130px"><button class="pri" id="b1f">Calcular</button><button id="b1c">Cancelar</button></div>
  <div class="row" style="margin-top:10px"><span class="note">Ajuste directo</span><input id="i1v" class="dv" type="number" step="0.1" inputmode="decimal" style="width:100px"><button id="b1s">Guardar</button></div>
  <p class="note" style="margin:8px 0 0">Truco: una vuelta completa de la banda = su largo total. Este valor convierte pulsos a cm en toda la HMI (velocidad, distancias y metros de banda para mantenimiento).</p></div>

 <div class="c s6 cal" id="k2"><h2><span class="sn">2</span>Cinta CT-03 · velocidad y protecciones</h2>
  <div class="grid2"><div class="kpi"><span>Velocidad actual</span><b id="c2v">—</b> <small>cm/s</small><div class="note" id="c2p"></div></div><div class="kpi"><span>Velocidad nominal</span><b id="c2n">—</b> <small>cm/s</small></div></div>
  <div class="row" style="margin-top:10px"><button class="pri" id="b2n">Tomar la actual como nominal</button><button id="b2x">Borrar nominal</button></div>
  <div class="in3"><label>Aviso sin pulsos (s)<input id="i2ta" class="dv" type="number" step="0.5" min="1" max="20"></label><label>Aviso velocidad baja (% nominal)<input id="i2vb" class="dv" type="number" min="10" max="95"></label></div>
  <div class="row" style="margin-top:8px"><button id="b2s">Guardar límites</button></div>
  <p class="note" style="margin:8px 0 0">Con el motor encendido, si no llegan pulsos del encoder durante ese tiempo aparece <b>CT-03 sin pulsos</b> (banda trabada o encoder desajustado); si la velocidad cae bajo el porcentaje, <b>velocidad baja</b> (banda floja o motor cansado). Son avisos: la parada la decide el operador. Toma la nominal con la banda vacía y a régimen.</p></div>

 <div class="c s6 cal" id="k3"><h2><span class="sn">3</span>Caja XRT · presencia y color</h2>
  <div class="lamp"><div id="c3p">Presencia<small>I5 · roca en la caja</small></div><div id="c3c">Color<small>I6 · roca clara</small></div></div>
  <ol class="note"><li>CT-03 detenida: pon una roca <b>clara</b> bajo la caja → deben encender <b>presencia y color</b>.</li><li>Una roca <b>oscura</b> → solo <b>presencia</b>. Si el color no las distingue, gira el potenciómetro del E3F poco a poco.</li><li>Con la cinta en marcha pasa varias rocas y confirma la clasificación abajo.</li></ol>
  <div id="c3r"></div></div>

 <div class="c s6 cal" id="k4"><h2><span class="sn">4</span>Aleta · distancia haz → aleta (DM[1])</h2>
  <div class="grid2"><div class="kpi"><span>DM[1] en el PLC</span><b id="c4v">—</b> <small>pulsos</small><div class="note" id="c4cm"></div></div><div class="kpi"><span>Desde la última roca</span><b id="c4d">—</b> <small>pulsos</small></div></div>
  <ol class="note"><li>CT-03 en marcha. Deja pasar <b>una sola roca</b> por la caja XRT.</li><li>Pulsa el botón naranja justo cuando la roca llegue a la aleta: el valor se escribe en el PLC.</li></ol>
  <button class="bBig" id="b4l">¡LLEGÓ A LA ALETA!</button>
  <div class="row"><span class="note">Ajuste fino</span><button id="b4m">−1</button><input id="i4v" class="dv" type="number" min="1" max="200" style="width:80px"><button id="b4p">+1</button><button class="pri" id="b4s">Enviar al PLC</button></div>
  <p class="note" style="margin:8px 0 0">Si la aleta golpea tarde, baja el valor; si golpea antes, súbelo. El golpe dura 0,3 s (fijo en el PLC, temporizador T_ALETA, para cuidar el solenoide).</p></div>

 <div class="c cal" id="k5"><h2><span class="sn">5</span>Prueba de sensores y pulsadores</h2>
  <div class="row" style="justify-content:space-between;margin-bottom:6px"><span class="note">Acciona cada uno (mantén 1 s): la fila se marca ✓ cuando el PLC ve los dos estados. Útil después de cablear o transportar la maqueta.</span><button id="b5r">Reiniciar prueba</button></div>
  <table><thead><tr><th>Señal</th><th>Entrada</th><th>Estado ahora</th><th>Probado</th></tr></thead><tbody id="c5"></tbody></table></div>
</main>

<main id="alarmas">
 <div class="c"><h2>Alarmas activas</h2><div id="alAct"></div></div>
 <div class="c"><h2>Historial de eventos</h2><table><thead><tr><th>Fecha y hora</th><th>Evento</th><th>Detalle</th></tr></thead><tbody id="hist"></tbody></table>
  <div class="row" style="margin-top:10px"><a href="/historial.csv"><button>Descargar historial (CSV)</button></a></div></div>
</main>

<main id="mant">
 <div class="c s4 kpi"><span>Horas de motor CT-03</span><b id="mH">—</b> <small>h</small></div>
 <div class="c s4 kpi"><span>Banda recorrida CT-03</span><b id="mM">—</b> <small>m</small></div>
 <div class="c s4 kpi"><span>Ciclos de aleta</span><b id="mC">—</b></div>
 <div class="c"><h2>Plan de mantenimiento preventivo</h2><table><thead><tr><th>Equipo</th><th>Tarea</th><th style="width:22%">Avance</th><th>Uso / intervalo</th><th></th></tr></thead><tbody id="plan"></tbody></table>
  <div class="note" id="mHora"></div></div>
 <div class="c s6"><h2>Comunicación RS-485 · Modbus RTU</h2><div class="grid2" id="com"></div></div>
 <div class="c s6"><h2>Marcas internas del PLC</h2><div class="grid2" id="rly"></div></div>
</main>

<main id="acerca">
 <div class="c s6"><h2>Proyecto</h2><p style="margin:0 0 8px"><b>Ingenio Minero Inteligente</b> — planta concentradora a escala con clasificación de mineral por sensor (XRT simulado por reflectancia infrarroja).</p>
  <p class="note" style="margin:0">Control: PLC TRILOGIC T100MD-2424+ (ladder + TBASIC). Supervisión: ESP32 por RS-485 Modbus RTU. Autómatas Programables II (ETN 801) · 2026.</p></div>
 <div class="c s6"><h2>Créditos</h2>
  <div class="who"><span>AUTOR</span><div><b>Eber Condori Fernández</b><small>Ingeniería Electrónica · UATF · Potosí, Bolivia</small></div></div>
  <div class="who"><span>PATROCINADOR</span><div><b>NEWTEL</b><small>Telecomunicaciones · Potosí</small></div></div>
  <div class="who"><span>COLABORADOR</span><div><b>Claude</b><small>Asistente de inteligencia artificial · Anthropic</small></div></div></div>
</main>

<script>
const $=i=>document.getElementById(i);
const bit=(v,n)=>((v>>(n-1))&1)==1;
const EST=['PARADA','ARRANCANDO','EN MARCHA','VACIANDO','FALLA','MANUAL'],ESC=['','wa','run','wa','al','man'];
const PLAN=[['CT-03','Banda: tensión, alineación y empalme','m'],['CT-03','Motorreductor: ruido, temperatura y acople','h'],['CT-03','Rodamientos de rodillos','h'],
 ['CT-03','Aleta y solenoide: retorno y terminales','ciclos'],['CT-03','Sensores XRT: limpieza de lentes','días'],['CT-03','Encoder: distancia sensor–tornillos','días'],
 ['Tablero','Bornes y fusibles','días'],['CT-01','Banda, rodillos y tensión','días'],['AV-01','Detector de metales: prueba con tornillo','días'],
 ['AV-01','Alimentador: soportes y motor','días'],['ZR-01','Zaranda: malla, fijaciones y motor','días'],['Tablero','Convertidores: 8 V, 6 V, 9 V, 5 V','días'],['TK-2','Sensores de nivel LSH/LSL','días']];
const RLY=['SEGURO','FALLA','RUN','VACIADO','EN_MARCH','PERM_TK2','ALM_MET','EN_CAJA','CLARO_V','MAN_ON','MAN_CT03','MAN_AV','MAN_ZAR','MAN_CT01'];
const EVN={PLC_CONECTADO:'Enlace con el PLC establecido',PLC_SIN_RESPUESTA:'Enlace con el PLC perdido',PLC_CALIBRACION:'Calibración enviada al PLC',MAN_ORDEN:'Orden manual desde la HMI',
 MAN_ALETA:'Golpe de aleta manual',MANTENIMIENTO_REALIZADO:'Mantenimiento realizado',HORA_SINCRONIZADA:'Hora sincronizada',PLC_ESTADO:'Cambio de estado',
 ALARMA:'Alarma activada',ALARMA_FIN:'Alarma normalizada',CALIBRACION:'Calibración guardada'};
let tab='planta',D=null,last=0,busy=false,pc=0;
function sig(on,txt,val,al){return '<div class="sig '+(on?(al?'al':'on'):'')+'"><i></i>'+txt+(val!==undefined?'<em>'+val+'</em>':'')+'</div>'}
function card(id,name,sub,state,cls,rows){return '<div class="eq '+cls+'" id="'+id+'"><div class="eqh"><div><b>'+name+'</b><small>'+sub+'</small></div><span class="st '+cls+'">'+state+'</span></div>'+rows+'</div>'}
function gset(id,c){const g=$(id);if(g)g.setAttribute('class','g '+c)}
function led(id,c){const e=$(id);if(e)e.setAttribute('class','led '+c)}
function render(d){
 const ok=d.ok==1;D=d;
 const st=ok?d.st:-1,i=ok?d.inp:0,o=ok?d.out:0,r=ok?d.rel:0,al=ok?d.alm:0;
 $('hE').className='pill';$('hE').lastChild.textContent=ok?EST[st]||'—':'—';$('hE').firstChild.style.background=ok?({2:'var(--run)',4:'var(--al)',5:'var(--man)',1:'var(--wa)',3:'var(--wa)'}[st]||'var(--off)'):'var(--off)';
 $('hL').lastChild.textContent=ok?'PLC en línea · '+d.baud+' bd':'Sin enlace con el PLC';$('hL').firstChild.style.background=ok?'var(--run)':'var(--al)';
 const A=[];if(!ok)A.push('Sin enlace con el PLC · '+(d.diag||''));
 if(ok){if(bit(al,1))A.push('Parada de emergencia (seta)');if(bit(al,2))A.push('Pull-cord accionado');if(bit(al,3))A.push('Metal detectado en AV-01 — retírelo y pulse REARME');if(bit(al,4))A.push('TK-2 llena (CT-01 detenida)');if(d.aw&1)A.push('CT-03 sin pulsos del encoder: banda trabada o encoder desajustado');if(d.aw&2)A.push('CT-03 velocidad baja: revise tensión de banda y motor');
  if(bit(r,2)&&!bit(al,1)&&!bit(al,2)&&!bit(al,3))A.push('Falla enclavada — pulse REARME');}
 const crit=A.filter(a=>!a.startsWith('TK-2'));$('ban').textContent=crit.join(' · ');$('ban').className=crit.length?'on':'';$('nAl').textContent=A.length?'('+A.length+')':'';
 $('alAct').innerHTML=A.length?A.map(a=>'<div class="al1">'+a+'</div>').join(''):'<span class="ok1">Sin alarmas activas</span>';
 const t=ok?d.tot:0;$('kT').textContent=ok?t:'—';$('kMG').textContent=ok?d.min+' / '+d.gan:'—';$('kLey').textContent=ok&&t?Math.round(d.min*100/t)+' % mineral':'';
 const mm=ok&&d.mm?d.mm:27;$('kV').textContent=ok?(d.vel*mm/10).toFixed(1):'—';$('kMe').textContent=ok?d.met:'—';
 const m1=bit(o,1),m5=bit(o,2),m4=bit(o,3),m2=bit(o,9),ale=bit(o,7),lsh=bit(i,13),lsl=bit(i,14),met=bit(i,15);
 gset('gCT01',m2?'run':'');gset('gZR',m4?'run':'');gset('gAV',m5?'run':'');gset('gCT03',m1?'run':'');gset('gTK',lsh?'al':'');
 led('dLSH',lsh?'al':'');led('dLSL',lsl?'on':'');led('dMD',met?'al':'');led('dPR',bit(i,5)?'on':'');led('dCL',bit(i,6)?'on':'');
 $('flap').setAttribute('transform',ale?'rotate(35 940 200)':'');$('flap').setAttribute('stroke',ale?'var(--run)':'#495057');
 const lv=lsh?90:lsl?60:22;$('tkL').setAttribute('y',132-84*lv/100);$('tkL').setAttribute('height',84*lv/100);$('tkT').textContent=lsh?'llena':lsl?'media':'baja';
 const man=st==5,S=(on,mn)=>on?(man?['MANUAL','man']:['EN MARCHA','run']):['DETENIDO',''];
 const c=[['eCT01','CT-01','Cinta de carga',S(m2),sig(m2,'Motor','O9')+sig(bit(r,6),'Permiso de carga TK-2','r6')],
  ['eTK','TK-2','Tolva de alimentación',lsh?['LLENA','wa']:[lsl?'NIVEL MEDIO':'NIVEL BAJO',''],sig(lsh,'Nivel alto · LSH 85 %','I13')+sig(lsl,'Nivel bajo · LSL 55 %','I14')],
  ['eZR','ZR-01','Zaranda vibratoria',S(m4),sig(m4,'Motor vibrador','O3')],
  ['eAV','AV-01 · MD-01','Alimentador + detector de metal',met?['METAL','al']:S(m5),sig(m5,'Motor vibrador','O2')+sig(met,'Detector de metal','I15',true)+sig(false,'Piezas detectadas',ok?d.met:'—')],
  ['eCT03','CT-03 · XRT','Cinta clasificadora',S(m1),sig(m1,'Motor','O1')+sig(ok&&d.vel>0,'Encoder',ok?d.vel+' pulsos/s':'—')+sig(bit(i,5),'Presencia XRT','I5')+sig(bit(i,6),'Color XRT (roca clara)','I6')+sig(ale,'Aleta · solenoide','O7')]];
 $('eqs').innerHTML=c.map(x=>card(x[0],x[1],x[2],x[3][0],x[3][1],x[4])).join('');
 const sel=bit(i,9)?'AUTO':bit(i,10)?'MAN':'—';
 $('mando').innerHTML=sig(bit(r,1),'Seguridad OK','SEGURO')+sig(bit(r,2),'Falla enclavada','FALLA',true)+sig(bit(i,1),'MARCHA','I1')+sig(!bit(i,2)&&ok,'PARO pulsado','I2',true)
  +sig(!bit(i,7)&&ok,'Seta pulsada','I7',true)+sig(bit(i,8),'REARME','I8')+sig(!bit(i,11)&&ok,'Pull-cord','I11',true)+sig(bit(o,6),'Zumbador','O6')+sig(sel!='—','Selector',sel);
 $('roca').innerHTML=sig(bit(r,8),'Roca en la caja XRT','EN_CAJA')+sig(bit(r,9),'Vista clara (ganga)','CLARO_V')+sig(false,'Largo última roca',ok?d.lar+' pulsos':'—')+sig(false,'Distancia a la aleta',ok?d.dm1+' pulsos':'—');
 // manual
 const mOk=ok&&man&&bit(r,10);$('mSt').textContent=mOk?'HABILITADO':(man?'PULSE REARME':'SELECTOR EN AUTO');$('mSt').className='st '+(mOk?'man':'');
 document.querySelectorAll('.mb').forEach(b=>{b.disabled=!mOk;b.classList.toggle('on',bit(o,+b.dataset.o))});$('bAl').disabled=!mOk;$('bOff').disabled=!mOk;
 $('viv').innerHTML=sig(bit(i,5),'Presencia XRT','I5')+sig(bit(i,6),'Color XRT (clara)','I6')+sig(ok&&d.vel>0,'Velocidad CT-03',ok?(d.vel*mm/10).toFixed(1)+' cm/s':'—')+sig(ale,'Aleta','O7')+sig(false,'Mineral / ganga',ok?d.min+' / '+d.gan:'—');
 calR(d,ok,i,o,r,mOk,mm);
 // mantenimiento: comunicacion y marcas
 $('com').innerHTML=sig(ok,'Enlace',ok?'OK':'sin enlace',!ok)+sig(false,'Velocidad',d.baud?d.baud+' bd':'—')+sig(false,'ID del PLC / mapeo DM','1 / '+d.base)+sig(false,'Lecturas correctas',d.lec)+sig(false,'Errores',d.err)+sig(false,'Último intento',d.diag||'—');
 $('rly').innerHTML=RLY.map((n,k)=>sig(bit(r,k+1),n,'r'+(k+1))).join('');
}
async function get(u,txt){const ac=new AbortController(),tm=setTimeout(()=>ac.abort(),2500);const r=await fetch(u,{signal:ac.signal,cache:'no-store'});clearTimeout(tm);return txt?r.text():r.json()}
async function hist(){try{const s=await get('/ultimos',1);const L=s.trim().split('\n').filter(l=>l&&!l.startsWith('fecha')).slice(-60).reverse();
 $('hist').innerHTML=L.map(l=>{const p=l.split(',');const k=p[2]||'';return '<tr><td class="n">'+(p[0]=='sin_hora'?'(sin hora) '+p[1]+' s':p[0])+'</td><td>'+(EVN[k]||k.replace(/_/g,' ').toLowerCase())+'</td><td>'+(p.slice(3).join(',')||'')+'</td></tr>'}).join('')||'<tr><td colspan="3" class="note">Sin eventos</td></tr>'}catch(e){}}
async function mant(){try{const m=await get('/plc/mant');$('mH').textContent=m.h.toFixed(2);$('mM').textContent=m.m.toFixed(0);$('mC').textContent=m.c;
 $('mHora').textContent=m.hora?'':'La hora se toma del celular al abrir la HMI; las tareas por días cuentan desde que se marcan como realizadas.';
 $('plan').innerHTML=PLAN.map((p,k)=>{const t=m.mt[k],pc=t[0],cl=pc>=100?'al':pc>=80?'wa':'';return '<tr><td><b>'+p[0]+'</b></td><td>'+p[1]+'</td><td><div class="bar"><i class="'+cl+'" style="width:'+(pc<0?0:Math.min(pc,100))+'%"></i></div></td><td class="n">'+(pc<0?'sin registro':t[1].toFixed(p[2]=='días'?1:p[2]=='ciclos'?0:2)+' / '+t[2]+' '+p[2])+'</td><td><button data-i="'+k+'" class="mk">Realizado</button></td></tr>'}).join('');
 document.querySelectorAll('.mk').forEach(b=>b.onclick=async()=>{const n=prompt('Responsable del mantenimiento:');if(n===null)return;await fetch('/mant?i='+b.dataset.i+'&r='+encodeURIComponent(n||'-'),{method:'POST'});mant()})}catch(e){}}
async function loop(){if(busy)return;busy=true;try{render(await get('/plc'));last=Date.now();pc++;
 if(tab=='alarmas'&&pc%8==1)hist();if(tab=='mant'&&pc%8==1)mant()}catch(e){}busy=false;
 if(Date.now()-last>4000&&D){D.ok=0;render(D);$('hL').lastChild.textContent='Sin conexión con el ESP32'}}
function show(){tab=(location.hash||'#planta').slice(1);if(!$(tab)||$(tab).tagName!='MAIN')tab='planta';document.querySelectorAll('main').forEach(m=>m.classList.toggle('on',m.id==tab));
 document.querySelectorAll('nav a').forEach(a=>a.classList.toggle('on',a.dataset.t==tab));pc=0;if(tab=='alarmas')hist();if(tab=='mant')mant()}
let MSG='mMsg';
function key(){const k=$('key').value||$('key2').value;if(!k){$(MSG).textContent='Escriba la clave de operador';$(MSG).style.color='';return null}try{sessionStorage.setItem('kop',k)}catch(e){}return k}
async function man(q,m){MSG=m||'mMsg';const k=key();if(!k)return;try{const r=await fetch('/plc/man?k='+encodeURIComponent(k)+'&'+q,{method:'POST'});const t=await r.text();$(MSG).textContent=t=='ok'?'':t;$(MSG).style.color=''}catch(e){$(MSG).textContent='Sin conexión'}}
// ---------- calibracion ----------
const PRU=[[1,'MARCHA','pulsador verde'],[2,'PARO','pulsador rojo (NC)'],[7,'Seta de emergencia','NC'],[8,'REARME','pulsador azul'],[9,'Selector AUTO',''],[10,'Selector MAN',''],
 [11,'Pull-cord','NC'],[3,'Encoder CT-03','gira la banda'],[5,'Presencia XRT','roca en la caja'],[6,'Color XRT','roca clara'],[13,'Nivel alto TK-2','LSH'],[14,'Nivel bajo TK-2','LSL'],[15,'Detector de metal','tornillo bajo MD-01']];
let SEEN={};
function resetPru(){SEEN={};PRU.forEach(p=>SEEN[p[0]]=[0,0])}resetPru();
function fill(id,v){const e=$(id);if(document.activeElement!==e&&!e.dataset.d)e.value=v}
document.querySelectorAll('.dv').forEach(e=>e.oninput=()=>e.dataset.d=1);
function calR(d,ok,i,o,r,mOk,mm){
 const F=ok&&d.rev=='F',m1=bit(o,1);
 $('cRev').textContent=!ok?'SIN PLC':F?'PLC REV F':'PLC REV E · CARGA REV F';$('cRev').className='st '+(!ok?'al':F?'run':'wa');
 document.querySelectorAll('.mq').forEach(b=>b.disabled=!mOk);$('qCT').textContent=m1?'CT-03 · detener':'CT-03 · arrancar';$('qCT').classList.toggle('pri',m1);
 $('qSt').textContent=mOk?'':'Manual deshabilitado: selector en MAN + REARME';
 // 1 encoder
 $('c1v').textContent=ok?mm.toFixed(2):'—';fill('i1v',ok?mm.toFixed(2):'');
 $('c1n').textContent=!F?'requiere Rev F':d.enc?d.encN:'—';['b1i','b1f','b1c'].forEach(x=>$(x).disabled=!F);$('b1f').disabled=!F||!d.enc;$('b1c').disabled=!F||!d.enc;
 // 2 cinta
 $('c2v').textContent=ok&&m1?(d.vf/10).toFixed(1):'—';$('c2p').textContent=ok?d.vel+' pulsos/s':'';$('c2n').textContent=ok&&d.vnom>0?(d.vnom/10).toFixed(1):'sin definir';
 fill('i2ta',ok?(d.ta/1000):'');fill('i2vb',ok?d.vb:'');
 // 3 XRT
 $('c3p').className=bit(i,5)?'on':'';$('c3c').className=bit(i,6)?'on':'';
 $('c3r').innerHTML=sig(false,'Última roca',ok?({M:'MINERAL (oscura) → aleta',G:'GANGA (clara) → sigue'}[d.ult]||'aún no pasa ninguna'):'—')+sig(false,'Largo de la última roca',ok?d.lar+' pulsos ≈ '+(d.lar*mm/10).toFixed(1)+' cm':'—')+sig(false,'Mineral / ganga',ok?d.min+' / '+d.gan:'—');
 // 4 aleta
 $('c4v').textContent=ok?d.dm1:'—';$('c4cm').textContent=ok?'≈ '+(d.dm1*mm/10).toFixed(1)+' cm de banda':'';$('c4d').textContent=!F?'Rev F':d.dsal<0?'—':d.dsal;fill('i4v',ok?d.dm1:'');$('b4l').disabled=!F;
 // 5 prueba
 if(ok)PRU.forEach(p=>{const v=p[0]==3?(d.vel>0?1:0):(bit(i,p[0])?1:0);SEEN[p[0]][v]=1;if(p[0]==3&&d.vel>0)SEEN[3]=[1,1]});
 let n=0;$('c5').innerHTML=PRU.map(p=>{const s=SEEN[p[0]],t=s[0]&&s[1];if(t)n++;const on=p[0]==3?ok&&d.vel>0:bit(i,p[0]);
  return '<tr><td><b>'+p[1]+'</b> <span class="note">'+p[2]+'</span></td><td class="n">I'+p[0]+'</td><td>'+sig(on,on?(p[0]==3?d.vel+' pulsos/s':'1 · con señal'):'0 · sin señal')+'</td><td>'+(t?'<span class="tick">✓ probado</span>':'<span class="note">pendiente</span>')+'</td></tr>'}).join('');
 // pasos
 const S=[['Encoder',ok&&Math.abs(mm-27)>.005,ok?mm.toFixed(2)+' mm/p'+(Math.abs(mm-27)>.005?'':' (fábrica)'):'—'],['Cinta CT-03',ok&&d.vnom>0,ok&&d.vnom>0?'nominal '+(d.vnom/10).toFixed(1)+' cm/s':'sin nominal'],
  ['Caja XRT',ok&&d.ult!='-',ok&&d.ult!='-'?'clasificando':'sin rocas aún'],['Aleta',ok&&d.dm1>0,ok?'DM[1] = '+d.dm1:'—'],['Sensores',n==PRU.length,n+' de '+PRU.length+' probados']];
 $('steps').innerHTML=S.map((x,k)=>'<a class="stp'+(x[1]?' ok':'')+'" href="#k'+(k+1)+'" onclick="event.preventDefault();$(\'k'+(k+1)+'\').scrollIntoView({behavior:\'smooth\'})"><b><span class="sn">'+(k+1)+'</span>'+x[0]+'</b><small>'+(x[1]?'✓ ':'')+x[2]+'</small></a>').join('');
}
async function postC(u,q){MSG='cMsg';const k=key();if(!k)return null;try{const r=await fetch(u+'?k='+encodeURIComponent(k)+(q?'&'+q:''),{method:'POST'});const t=await r.text();
 $('cMsg').textContent=t=='ok'?'':t;$('cMsg').style.color=r.ok?'var(--run)':'';return r.ok}catch(e){$('cMsg').textContent='Sin conexión';return null}}
$('qCT').onclick=()=>man('b='+(((D&&D.cmd)|0)^1),'cMsg');$('qAl').onclick=()=>man('b='+((D&&D.cmd)|0)+'&a=1','cMsg');
$('b1i').onclick=async()=>{if(await postC('/plc/enc','a=ini'))$('cMsg').textContent='Midiendo: haz avanzar la banda, detenla y mide'};
$('b1c').onclick=()=>postC('/plc/enc','a=can');
$('b1f').onclick=()=>{const v=+$('i1mm').value;if(!(v>=50)){$('cMsg').textContent='Escribe la distancia medida en mm (mínimo 50)';return}postC('/plc/enc','a=fin&mm='+v)};
$('b1s').onclick=async()=>{if(await postC('/plc/cal','mm='+$('i1v').value))delete $('i1v').dataset.d};
$('b2n').onclick=()=>postC('/plc/cal','nom=1');$('b2x').onclick=()=>{if(confirm('¿Borrar la velocidad nominal? Se desactiva el aviso de velocidad baja.'))postC('/plc/cal','nom=0')};
$('b2s').onclick=async()=>{if(await postC('/plc/cal','ta='+$('i2ta').value+'&vb='+$('i2vb').value)){delete $('i2ta').dataset.d;delete $('i2vb').dataset.d}};
$('b4l').onclick=()=>postC('/plc/dist');
$('b4m').onclick=()=>{$('i4v').value=Math.max(1,+$('i4v').value-1);$('i4v').dataset.d=1};$('b4p').onclick=()=>{$('i4v').value=Math.min(200,+$('i4v').value+1);$('i4v').dataset.d=1};
$('b4s').onclick=async()=>{const v=+$('i4v').value;if(!(v>=1&&v<=200)){$('cMsg').textContent='Valor entre 1 y 200';return}const r=await postC('/plc/dm1','v='+v);if(r){delete $('i4v').dataset.d;$('cMsg').textContent='DM[1] = '+v+' guardado en el PLC'}};
$('b5r').onclick=resetPru;
document.querySelectorAll('.mb').forEach(b=>b.onclick=()=>man('b='+(((D&&D.cmd)|0)^+b.dataset.b)));
$('bAl').onclick=()=>man('b='+((D&&D.cmd)|0)+'&a=1');$('bOff').onclick=()=>man('b=0');
try{const k=sessionStorage.getItem('kop')||'';document.querySelectorAll('.kop').forEach(e=>e.value=k)}catch(e){}
document.querySelectorAll('.kop').forEach(e=>e.oninput=()=>document.querySelectorAll('.kop').forEach(x=>{if(x!=e)x.value=e.value}));
window.onhashchange=show;show();
setInterval(()=>{const d=new Date();$('clk').textContent=d.toLocaleDateString('es-BO',{day:'2-digit',month:'2-digit'})+' '+d.toLocaleTimeString('es-BO')},1000);
fetch('/hora?t='+Math.floor(Date.now()/1000),{method:'POST'}).catch(()=>{});
setInterval(loop,600);loop();
</script></body></html>
)rawliteral";
