// Pagina de la HMI (generada desde page2.html). No editar a mano.
#pragma once
#include <pgmspace.h>
const char HMI_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang="es"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>CT-03 HMI</title>
<link rel="manifest" href="/manifest.json"><link rel="icon" type="image/png" href="/favicon.png"><link rel="apple-touch-icon" href="/apple-touch-icon.png">
<meta name="theme-color" content="#2b3238"><meta name="apple-mobile-web-app-capable" content="yes"><meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent"><meta name="apple-mobile-web-app-title" content="CT-03 HMI">
<style>#e-TK1,#e-CH01,#e-CT02{display:none}

:root{--bg:#d7dadd;--pn:#eceeef;--pn2:#f6f7f8;--ln:#b9bfc4;--tx:#1d2328;--mu:#5d6770;--eq:#9aa3aa;--eqon:#6c767e;
--p1:#d0021b;--p2:#f07c00;--p3:#e8c400;--p4:#2f6fd6;--ok:#1f9d55;--off:#c9cdd1}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--tx);font:14px/1.35 system-ui,-apple-system,Segoe UI,Roboto,sans-serif}
header{position:sticky;top:0;z-index:5;background:#2b3238;color:#e9edf0}
.top{display:flex;align-items:center;gap:10px;padding:8px 14px;flex-wrap:wrap}
.top b{font-size:15px;letter-spacing:.4px}.top small{color:#a9b3bb}
#clk{margin-left:auto;font-variant-numeric:tabular-nums;color:#c8d0d6;font-size:13px}#cx{display:flex;align-items:center;gap:6px;font-size:12px;color:#c8d0d6}
.dot{width:10px;height:10px;border-radius:50%;background:var(--p1)}.dot.on{background:#3ad07d}
#abar{display:flex;align-items:center;gap:10px;padding:7px 14px;background:#3a434a;font-size:13px;min-height:36px}
#abar.ap1{background:var(--p1)}#abar.ap2{background:var(--p2)}#abar.ap3{background:#b89b00}#abar.ap4{background:var(--p4)}#abar,#abar b{color:#fff}#abar.bl{animation:bl 1s steps(2) infinite}
#abar button{margin-left:auto;background:#fff;color:#1d2328;padding:5px 10px;font-size:12px}
@keyframes bl{50%{filter:brightness(1.35)}}
nav{display:flex;gap:2px;padding:0 8px;background:#2b3238;overflow-x:auto}nav a{padding:9px 12px;color:#b8c2ca;text-decoration:none;font-weight:600;font-size:13px;white-space:nowrap;border-bottom:3px solid transparent}
nav a.on{color:#fff;border-bottom-color:#f0a500}
main{max-width:1100px;margin:0 auto;padding:12px 12px 30px;display:none;gap:10px;grid-template-columns:repeat(12,1fr)}main.on{display:grid}
.c{background:var(--pn);border:1px solid var(--ln);border-radius:6px;padding:10px 12px;min-width:0}
.c h2{margin:0 0 8px;font-size:11px;font-weight:700;letter-spacing:1.1px;text-transform:uppercase;color:var(--mu);display:flex;align-items:center;gap:8px}
.s12{grid-column:span 12}.s8{grid-column:span 8}.s6{grid-column:span 6}.s4{grid-column:span 4}.s3{grid-column:span 3}
@media(max-width:760px){.s8,.s6,.s4{grid-column:span 12}.s3{grid-column:span 6}}
.kpi b{display:block;font-size:22px;font-variant-numeric:tabular-nums}.kpi span{color:var(--mu);font-size:11px;text-transform:uppercase;letter-spacing:.8px}
.row{display:flex;justify-content:space-between;gap:8px;padding:5px 0;border-bottom:1px solid #d6dadd}.row:last-child{border:0}.row span{color:var(--mu)}.row b{font-variant-numeric:tabular-nums;text-align:right}
.tw{overflow-x:auto}table{width:100%;border-collapse:collapse;font-size:13px;font-variant-numeric:tabular-nums}
th{text-align:left;font-size:11px;color:var(--mu);text-transform:uppercase;letter-spacing:.6px;padding:6px 5px;border-bottom:2px solid var(--ln);white-space:nowrap}
td{padding:6px 5px;border-bottom:1px solid #d6dadd;vertical-align:middle}td:first-child b{white-space:nowrap}
.chip{display:inline-block;font-size:11px;font-weight:800;padding:2px 7px;border-radius:3px;letter-spacing:.4px;white-space:nowrap;background:#dfe3e6;color:#3d464d}
.cOK{background:#d7efe1;color:#14683a}.cW{background:#fff0c2;color:#7a5d00}.cA{background:#ffd9b8;color:#8a3d00}.cF{background:#ffd3d8;color:#9b0014}.cN{background:#e3e6e8;color:#6a737a}
.pr{display:inline-flex;align-items:center;justify-content:center;width:22px;height:20px;font-size:11px;font-weight:900;color:#fff;clip-path:polygon(50% 0,100% 100%,0 100%)}
.pr1{background:var(--p1)}.pr2{background:var(--p2)}.pr3{background:var(--p3);color:#3a3000}.pr4{background:var(--p4);clip-path:none;border-radius:3px}
.pb{height:9px;background:#d9dde0;border-radius:2px;overflow:hidden;min-width:70px}.pb i{display:block;height:100%;background:#7d878f}
.w90 .pb i{background:var(--p3)}.w100 .pb i{background:var(--p1)}
button{font:inherit;border:0;border-radius:4px;padding:8px 12px;font-weight:700;cursor:pointer;background:#5d6770;color:#fff}
.bR{background:var(--p1);width:100%;font-size:15px;padding:11px}.bG{background:#d4d8db;color:#1d2328}.sm{padding:4px 9px;font-size:12px}
.note{color:var(--mu);font-size:12px;margin-top:6px}.bOn{background:#1f9d55}.bOff{background:#9aa3aa}.cal label{margin-top:6px}.cal .in2{display:flex;gap:6px;align-items:center;margin-top:6px}.cal .in2 input,.cal .in2 select{margin:0}select{font:inherit;width:100%;padding:8px;border:1px solid var(--ln);border-radius:4px;background:#fff;margin-top:4px}.bBig{width:100%;padding:12px;font-size:15px;margin-top:8px;background:#f07c00}#cMsg,#mMsg{font-weight:700;min-height:16px}a.lnk{color:#1f5fbf}
svg{width:100%;height:auto;display:block}
.eq rect.b{fill:var(--off);stroke:#8e979e;stroke-width:1.2}.eq.on rect.b{fill:#fff;stroke:#1d2328;stroke-width:2}.eq.run rect.b{fill:#d7efe1;stroke:var(--ok)}
.eq.al rect.b{stroke:var(--p1);stroke-width:3}.eq text{font-size:11px;fill:#3d464d}.eq .t{font-weight:800;font-size:12px;fill:#1d2328}
.ins circle{fill:#fff;stroke:#5d6770;stroke-width:1.3}.ins.off circle{fill:#e3e6e8;stroke-dasharray:3 2}.ins.act circle{fill:#ffe9a8;stroke:#7a5d00;stroke-width:2}.ins text{font-size:8.5px;fill:#1d2328;text-anchor:middle}
.flow{stroke:#8e979e;stroke-width:2.2;fill:none;marker-end:url(#ar)}.flow.on{stroke:#1d2328}
#belt line{stroke-dasharray:6 10;stroke:#7d878f;stroke-width:3}.mv #belt line{animation:mv var(--sp,1s) linear infinite}@keyframes mv{to{stroke-dashoffset:-16}}
#flap{transition:transform .12s;transform-origin:618px 96px}.fl #flap{transform:rotate(-28deg)}
canvas{width:100%;display:block;background:#fff;border:1px solid var(--ln);border-radius:4px}
pre{margin:0;max-height:280px;overflow:auto;font:12px/1.45 ui-monospace,Consolas,monospace;white-space:pre-wrap;background:#fff;border:1px solid var(--ln);border-radius:4px;padding:8px}
.comp{display:grid;grid-template-columns:repeat(auto-fill,minmax(250px,1fr));gap:10px}
.cc{background:var(--pn2);border:1px solid var(--ln);border-left:5px solid #7d878f;border-radius:4px;padding:9px 11px}.cc.OK{border-left-color:var(--ok)}.cc.W{border-left-color:var(--p3)}.cc.F{border-left-color:var(--p1)}.cc.N{border-left-color:#b9bfc4;opacity:.8}
.cc h3{margin:0 0 6px;font-size:13px;display:flex;align-items:center;gap:6px}.cc h3 .chip{margin-left:auto}.cc small{color:var(--mu)}
.st{font-size:24px;font-weight:900;letter-spacing:.5px}.st.run{color:var(--ok)}.st.emg{color:var(--p1)}.st.stop{color:#3d464d}.st.fal{color:var(--p2)}
.pin{display:inline-block;min-width:34px;text-align:center;padding:1px 6px;border-radius:3px;font-weight:800}.p1{background:#d7efe1;color:#14683a}.p0{background:#ffd3d8;color:#9b0014}
.hero{background:linear-gradient(135deg,#2b3238,#3a434a);color:#e9edf0;border:0}.hero h1{margin:4px 0 6px;font-size:22px;letter-spacing:.3px}.hero .ey{color:#f0a500;font-weight:800;font-size:12px;letter-spacing:1.6px}
.hero p{margin:0;color:#c8d0d6}.who{display:flex;align-items:center;gap:12px;padding:8px 0;border-bottom:1px solid #d6dadd}.who:last-child{border:0}
.who .r{font-size:10px;font-weight:800;letter-spacing:1.2px;color:#fff;background:#5d6770;padding:3px 7px;border-radius:3px;min-width:104px;text-align:center}
.who .r.a{background:#1d2328}.who .r.p{background:#f07c00}.who .r.c{background:#2f6fd6}.who b{display:block;font-size:15px}.who small{color:var(--mu)}
.wa svg{width:24px;height:24px;flex:none}.wa{display:flex;align-items:center;justify-content:center;gap:8px;background:#25d366;color:#fff;text-decoration:none;font-weight:800;border-radius:5px;padding:12px;font-size:15px}
.ct{display:flex;gap:14px;align-items:center;flex-wrap:wrap}.ct img{width:170px;height:170px;border:1px solid var(--ln);border-radius:4px;background:#fff}
input,textarea{font:inherit;width:100%;padding:9px 10px;border:1px solid var(--ln);border-radius:4px;background:#fff;margin-top:4px}label{display:block;margin-top:8px;font-size:13px;color:#3d464d}
.chk{display:flex;gap:8px;align-items:flex-start;margin-top:10px;font-size:12px;color:var(--mu)}.chk input{width:auto;margin-top:2px}
.gbtn{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:10px}.gbtn button{font-size:22px;padding:26px 10px;border-radius:8px;letter-spacing:1px}
.bM{background:#2f6fd6}.bGa{background:#8a7350}.gbtn button:disabled{opacity:.35}
.slots{display:grid;grid-template-columns:repeat(10,1fr);gap:4px;margin-top:10px}.slots i{height:30px;border-radius:4px;background:#d9dde0;display:flex;align-items:center;justify-content:center;font-style:normal;font-weight:900;color:#fff;font-size:15px}
.slots i.ok{background:var(--ok)}.slots i.no{background:var(--p1)}.slots i.cur{outline:3px solid #f0a500;background:#fff3cf;color:#7a5d00}
.big{font-size:40px;font-weight:900;font-variant-numeric:tabular-nums}.steps{margin:6px 0 0;padding-left:20px;color:#3d464d}.steps li{margin:3px 0}
#ov{position:fixed;inset:0;display:none;align-items:center;justify-content:center;flex-direction:column;z-index:20;color:#fff;text-align:center;padding:20px}
#ov.on{display:flex;animation:pop .25s ease-out}#ov b{font-size:46px;line-height:1.1}#ov span{font-size:20px;margin-top:10px;opacity:.95}#ov.ok{background:rgba(31,157,85,.95)}#ov.no{background:rgba(208,2,27,.95)}#ov.sin{background:rgba(93,103,112,.95)}
@keyframes pop{from{transform:scale(.8);opacity:0}to{transform:none;opacity:1}}
.rk{width:100%;border-collapse:collapse}.rk td{padding:8px 6px;border-bottom:1px solid #d6dadd;font-size:16px}.rk td:first-child{width:46px;font-weight:900;text-align:center}.rk .me{background:#fff3cf}
body.tv header{display:none}body.tv main{max-width:none;padding:18px 24px}body.tv{background:#1d2328}
.tvh{background:#2b3238;color:#fff;border:0;text-align:center}.tvh .ey{color:#f0a500;font-weight:800;letter-spacing:2px}.tvh h1{margin:4px 0;font-size:clamp(28px,5vw,64px);letter-spacing:1px}
body.tv .c{background:#2b3238;border-color:#3a434a;color:#e9edf0}body.tv .rk td{border-color:#3a434a;font-size:clamp(18px,2.4vw,30px)}body.tv .note{color:#a9b3bb}body.tv .c h2{color:#a9b3bb}
body.tv .slots i{height:clamp(30px,4vw,56px);font-size:clamp(16px,2vw,28px);background:#3a434a}body.tv .slots i.cur{background:#5a4a12;color:#ffd25a}body.tv .rk .me{background:#3d3418}

.pchs{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:6px}
.pch{border:1px solid var(--ln);border-radius:6px;padding:6px 8px;display:flex;gap:8px;align-items:center;font-size:13px}
.pch i{width:12px;height:12px;border-radius:50%;background:#c9ced2;flex:0 0 12px}.pch.on i{background:#2fa84f;box-shadow:0 0 6px #2fa84f}
.pch.al i{background:#d63a2a;box-shadow:0 0 6px #d63a2a}.pch small{display:block;color:var(--mu);font-size:11px}
.flow{display:flex;gap:6px;align-items:stretch;overflow-x:auto;padding-bottom:4px}.flow .eq{flex:1 0 120px;border:2px solid var(--ln);border-radius:8px;padding:8px;text-align:center;font-size:13px}
.flow .eq b{display:block;font-size:15px}.flow .eq.on{border-color:#2fa84f;background:rgba(47,168,79,.10)}.flow .eq.ar{align-self:center;flex:0 0 auto;border:0;font-size:20px;color:var(--mu)}
.plcst{font-size:26px;font-weight:800}
.mb.on{background:#2fa84f;color:#fff;border-color:#2fa84f}.mb:disabled,#mAl:disabled{opacity:.45}
</style></head><body>
<header>
 <div class="top"><b>INGENIO MINERO INTELIGENTE</b><small>Planta concentradora · HMI · PLC T100MD</small><span id="clk">--:--:--</span><div id="cx"><span class="dot" id="cd"></span><span id="ct">sin conexión</span></div></div>
 <div id="abar"><span id="atx">Sin alarmas activas</span><button id="bAckAll" style="display:none">Reconocer todo</button></div>
 <nav><a href="#plc" data-t="plc" style="color:#2fa84f">Planta PLC</a><a href="#planta" data-t="planta">Planta</a><a href="#juego" data-t="juego" style="color:#f0a500">🎮 Juego</a><a href="#ct03" data-t="ct03">CT-03 Clasificador</a><a href="#alarmas" data-t="alarmas">Alarmas</a><a href="#mant" data-t="mant">Mantenimiento</a><a href="#comp" data-t="comp">Componentes</a><a href="#diag" data-t="diag">Diagnóstico</a><a href="#ranking" data-t="ranking">Ranking</a><a href="#acerca" data-t="acerca">Acerca de…</a></nav>
</header>

<!-- ======================= PLANTA PLC (Rev. B) ======================= -->
<main id="plc">
 <section class="c s3 kpi"><span>Estado de la planta</span><b id="pE" class="plcst">—</b></section>
 <section class="c s3 kpi"><span>Enlace con el PLC</span><b id="pL">—</b></section>
 <section class="c s3 kpi"><span>Rocas clasificadas</span><b id="pT">—</b></section>
 <section class="c s3 kpi"><span>Mineral / ganga</span><b id="pMG">—</b></section>
 <section class="c s12"><h2>Línea de proceso</h2><div class="flow" id="pFl"></div>
  <div class="note">CT-01 llena TK-2; la zaranda separa por tamaño; el alimentador AV-01 dosifica a CT-03; la caja XRT decide y la aleta envía el mineral a su bandeja.</div></section>
 <section class="c s6"><h2>Sensores (entradas del PLC)</h2><div class="chips" id="pIn"></div></section>
 <section class="c s6"><h2>Actuadores (salidas del PLC)</h2><div class="chips" id="pOut"></div><h2 style="margin-top:10px">Marcas internas (RLY)</h2><div class="chips" id="pRel"></div></section>
 <section class="c s6"><h2>Alarmas del PLC</h2><div class="chips" id="pAl"></div></section>
 <section class="c s6"><h2>Producción y medidas</h2><div class="chips" id="pMe"></div></section>
 <section class="c s12"><h2>Calibración de la aleta (DM[1] del PLC)</h2>
  <div class="row" style="display:flex;gap:8px;flex-wrap:wrap;align-items:center">Pulsos del haz a la aleta: <b id="pD1">—</b>
   <input id="pV" type="number" min="1" max="200" style="width:90px" placeholder="nuevo"><input id="pK" type="password" style="width:110px" placeholder="clave operador">
   <button class="sm" onclick="dm1()">Enviar al PLC</button><span id="pMsg" class="note"></span></div>
  <div class="note">Si la aleta llega tarde, baja el valor en 1; si llega antes, súbelo. El PLC lo guarda en su memoria DM[1].</div></section>
 <section class="c s12"><h2>Modo manual · calibración por secciones</h2>
  <div class="note" id="mNota">Selector en <b>MAN</b> y REARME para habilitar. Usa la clave de operador del recuadro de calibración.</div>
  <div class="row" style="display:flex;gap:8px;flex-wrap:wrap;margin-top:8px">
   <button class="sm mb" data-b="1" data-o="0" onclick="man(this)">CT-03</button>
   <button class="sm mb" data-b="2" data-o="1" onclick="man(this)">AV-01 alimentador</button>
   <button class="sm mb" data-b="4" data-o="2" onclick="man(this)">Zaranda</button>
   <button class="sm mb" data-b="8" data-o="8" onclick="man(this)">CT-01</button>
   <button class="sm" id="mAl" onclick="manAl()">Aleta: 1 golpe</button>
   <button class="sm" onclick="manTodo(0)">Apagar todo</button>
   <span id="mMsg" class="note"></span></div>
  <div class="note">PARO y la seta apagan todo al instante. Si el celular pierde la conexión, el PLC apaga lo manual a los 2 s. CT-01 se detiene sola con TK-2 llena.</div></section>
 <section class="c s12" id="pAyuda" style="display:none"><h2>Sin enlace con el PLC</h2><div class="note">Revisa: MAX3485 (A↔A, B↔B con COMM3 del PLC), 0 V común, GPIO16/17/4, y que el programa del PLC tenga DM[99]=801 (Fn #1). El ESP32 prueba 38400, 19200 y 9600 baudios y 6 mapeos de memoria.</div>
  <div class="note" style="margin-top:8px"><b>Último intento:</b> <span id="pDiag">—</span></div>
  <div class="note"><b>Última respuesta del PLC:</b> <span id="pResp">—</span></div></section>
</main>

<!-- ======================= PLANTA ======================= -->
<main id="planta">
 <section class="c s3 kpi"><span>Estado CT-03</span><b id="kE">—</b></section>
 <section class="c s3 kpi"><span>Disponibilidad</span><b id="kD">—</b></section>
 <section class="c s3 kpi"><span>Rendimiento (10 min)</span><b id="kR">—</b></section>
 <section class="c s3 kpi"><span>Alarmas activas</span><b id="kA">—</b></section>
 <section class="c s12"><h2>Diagrama de proceso</h2>
 <div class="tw"><svg viewBox="0 0 1060 300" style="min-width:820px" id="pfd">
  <defs><marker id="ar" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0,0 L10,5 L0,10 z" fill="#5d6770"/></marker></defs>
  <g class="eq" id="e-TK2"><rect class="b" x="20" y="40" width="80" height="60" rx="3"/><text class="t" x="30" y="58">TK-2</text><text x="30" y="74">Tolva de</text><text x="30" y="88">alimentación</text></g>
  <g class="ins off" id="i-LSH2"><circle cx="112" cy="50" r="13"/><text x="112" y="48">LSH</text><text x="112" y="58">TK2</text></g>
  <g class="ins off" id="i-LSL2"><circle cx="112" cy="90" r="13"/><text x="112" y="88">LSL</text><text x="112" y="98">TK2</text></g>
  <path class="flow" d="M100 70 H150"/>
  <g class="eq" id="e-CT01"><rect class="b" x="150" y="50" width="100" height="40" rx="3"/><text class="t" x="160" y="68">CT-01</text><text x="160" y="83">Cinta</text></g>
  <path class="flow" d="M250 70 H290"/>
  <g class="eq" id="e-TK1"><rect class="b" x="290" y="30" width="80" height="34" rx="3"/><text class="t" x="300" y="51">TK-1</text></g>
  <g class="ins off" id="i-LSH1"><circle cx="384" cy="38" r="13"/><text x="384" y="36">LSH</text><text x="384" y="46">TK1</text></g>
  <g class="eq" id="e-CH01"><rect class="b" x="290" y="70" width="80" height="44" rx="3"/><text class="t" x="300" y="88">CH-01</text><text x="300" y="104">Chancadora</text></g>
  <path class="flow" d="M330 114 V150 H430"/>
  <g class="eq" id="e-CT02"><rect class="b" x="430" y="130" width="100" height="40" rx="3"/><text class="t" x="440" y="148">CT-02</text><text x="440" y="163">Cinta</text></g>
  <path class="flow" d="M530 150 H570"/>
  <g class="eq" id="e-ZR01"><rect class="b" x="570" y="120" width="96" height="60" rx="3"/><text class="t" x="580" y="138">ZR-01</text><text x="580" y="154">Zaranda</text><text x="580" y="168">doble piso</text></g>
  <g class="ins off" id="i-AS"><circle cx="680" cy="196" r="13"/><text x="680" y="194">AS</text><text x="680" y="204">01</text></g>
  <path class="flow" d="M618 180 V230 H560" /><text x="470" y="244" font-size="10" fill="#5d6770">finos → cajón de finos</text>
  <path class="flow" d="M666 150 H700"/>
  <g class="eq" id="e-AL01"><rect class="b" x="700" y="128" width="88" height="44" rx="3"/><text class="t" x="710" y="146">AL-01</text><text x="710" y="162">Alimentador</text></g>
  <g class="ins off" id="i-MD"><circle cx="744" cy="112" r="13"/><text x="744" y="110">MD</text><text x="744" y="120">01</text></g>
  <path class="flow" d="M788 150 H820"/>
  <g class="eq" id="e-CT03"><rect class="b" x="820" y="125" width="150" height="50" rx="3"/><text class="t" x="830" y="143">CT-03</text><text x="830" y="160">Clasificador XRT</text></g>
  <g class="ins" id="i-XP"><circle cx="850" cy="104" r="13"/><text x="850" y="102">ZS</text><text x="850" y="112">XRT</text></g>
  <g class="ins" id="i-XC"><circle cx="882" cy="104" r="13"/><text x="882" y="102">RX</text><text x="882" y="112">XRT</text></g>
  <g class="ins" id="i-SE"><circle cx="836" cy="196" r="13"/><text x="836" y="194">SE</text><text x="836" y="204">03</text></g>
  <g class="ins off" id="i-PC"><circle cx="900" cy="196" r="13"/><text x="900" y="194">HS</text><text x="900" y="204">PC</text></g>
  <g class="ins" id="i-YV"><circle cx="958" cy="104" r="13"/><text x="958" y="102">YV</text><text x="958" y="112">03</text></g>
  <path class="flow" d="M970 140 H1000 V220"/><path class="flow" d="M970 160 H985 V250 H960"/>
  <rect x="975" y="222" width="70" height="22" rx="2" fill="#dbe7fb" stroke="#2f6fd6"/><text x="1010" y="237" font-size="10" text-anchor="middle" fill="#1d2328">MINERAL</text>
  <rect x="890" y="250" width="70" height="22" rx="2" fill="#efe7da" stroke="#8a7350"/><text x="925" y="265" font-size="10" text-anchor="middle" fill="#1d2328">GANGA</text>
  <g font-size="10" fill="#3d464d"><rect x="20" y="262" width="14" height="10" fill="#fff" stroke="#1d2328" stroke-width="2"/><text x="40" y="271">En línea (ESP32)</text>
  <rect x="140" y="262" width="14" height="10" fill="#d7efe1" stroke="#1f9d55" stroke-width="2"/><text x="160" y="271">En marcha</text>
  <rect x="240" y="262" width="14" height="10" fill="#c9cdd1" stroke="#8e979e"/><text x="260" y="271">Sin señal · fase 2 (PLC)</text>
  <circle cx="420" cy="267" r="6" fill="#fff" stroke="#5d6770"/><text x="430" y="271">Instrumento (ISA-5.1)</text></g>
 </svg></div>
 </section>
 <section class="c s12"><h2>Equipos de la planta</h2><div class="tw"><table><thead><tr><th>Tag</th><th>Equipo</th><th>Estado</th><th>Horas</th><th>Arranques</th><th>Próximo mantenimiento</th></tr></thead><tbody id="tEq"></tbody></table></div>
 <div class="note">CT-03 está conectado a este controlador. Los demás equipos se integran al pasar al PLC TRILOGIC (señales ya asignadas en el programa).</div></section>
</main>

<!-- ======================= CT-03 ======================= -->
<main id="ct03">
 <section class="c s8"><h2>CT-03 · Cinta clasificadora XRT</h2>
  <div style="display:flex;align-items:baseline;gap:14px;flex-wrap:wrap"><span class="st" id="st">—</span><span id="stSub" class="note" style="margin:0"></span></div>
  <div class="tw"><svg viewBox="0 0 720 190" style="min-width:560px;margin-top:6px">
   <rect x="20" y="40" width="70" height="38" rx="3" fill="#c9cdd1"/><text x="55" y="63" fill="#3d464d" font-size="11" text-anchor="middle">AL-01</text>
   <g id="belt"><rect x="30" y="92" width="590" height="10" rx="5" fill="#9aa3aa"/><line x1="40" y1="97" x2="610" y2="97"/></g>
   <circle cx="40" cy="97" r="12" fill="#6c767e"/><circle cx="610" cy="97" r="14" fill="#6c767e" stroke="#2f6fd6" stroke-width="2"/>
   <rect id="xrt" x="210" y="40" width="100" height="58" rx="3" fill="#eceeef" stroke="#5d6770"/>
   <text x="260" y="34" fill="#3d464d" font-size="11" text-anchor="middle">CAJA XRT</text>
   <circle id="ir" cx="260" cy="52" r="7" fill="#b9bfc4" stroke="#5d6770"/><text x="260" y="76" fill="#5d6770" font-size="10" text-anchor="middle">RX · escáner</text>
   <line id="haz" x1="214" y1="88" x2="306" y2="88" stroke="#9aa3aa" stroke-width="2" stroke-dasharray="4 3"/>
   <text x="260" y="122" fill="#5d6770" font-size="10" text-anchor="middle">ZS · presencia</text>
   <g id="flap"><rect x="614" y="96" width="6" height="52" rx="2" fill="#5d6770"/></g><text x="636" y="80" fill="#3d464d" font-size="11">YV-03 aleta</text>
   <rect x="560" y="160" width="70" height="24" rx="2" fill="#efe7da" stroke="#8a7350"/><text x="595" y="176" fill="#1d2328" font-size="11" text-anchor="middle">GANGA</text>
   <rect x="640" y="160" width="74" height="24" rx="2" fill="#dbe7fb" stroke="#2f6fd6"/><text x="677" y="176" fill="#1d2328" font-size="11" text-anchor="middle">MINERAL</text>
   <text x="420" y="132" fill="#5d6770" font-size="11" text-anchor="middle">en seguimiento: <tspan id="cola" fill="#1d2328" font-weight="700">0</tspan></text>
   <text x="420" y="34" fill="#5d6770" font-size="11" text-anchor="middle">velocidad <tspan id="velS" fill="#1d2328" font-weight="700">0,0</tspan> cm/s · nominal <tspan id="velN">—</tspan></text>
  </svg></div>
 </section>
 <section class="c s4"><h2>Mando</h2>
  <button class="bR" id="bParo">PARO</button><div class="note" id="mMsg"></div>
  <div class="note">Un solo botón: <b>PARO</b> con la cinta en marcha (sin clave) y <b>MARCHA / REANUDAR</b> con la cinta detenida (clave de operador). Tras PARO, emergencia o falla la cinta nunca rearranca sola.</div>
  <div style="margin-top:8px"><div class="row"><span>Distancia haz → aleta</span><b id="pd">—</b></div><div class="row"><span>Tiempo de aleta</span><b id="pt">—</b></div><div class="row"><span>Encendido hace</span><b id="up">—</b></div></div>
 </section>
 <section class="c s8"><h2>Tendencia · últimos 10 min</h2><canvas id="tr" style="height:170px"></canvas>
  <div class="note"><span style="color:#2f6fd6">━</span> velocidad (cm/s) &nbsp; <span style="color:#8a7350">▮</span> piedras cada 5 s</div></section>
 <section class="c s4"><h2>Producción de la sesión</h2>
  <div class="row"><span>Piedras</span><b id="tot">0</b></div><div class="row"><span>Mineral</span><b id="min">0</b></div><div class="row"><span>Ganga</span><b id="gan">0</b></div>
  <div class="row"><span>Ley de alimentación (mineral)</span><b id="ley">—</b></div><div class="row"><span>Accionamientos de aleta</span><b id="alz">0</b></div>
  <button class="bG sm" id="bRst" style="margin-top:8px;width:100%">Reiniciar contadores de sesión</button></section>
 <section class="c s12"><h2>Últimas piedras clasificadas</h2><div class="tw"><table><thead><tr><th>#</th><th>Clasificación</th><th>Destino</th><th>Hace</th></tr></thead><tbody id="tPie"></tbody></table></div></section>
</main>

<!-- ======================= ALARMAS ======================= -->
<main id="alarmas">
 <section class="c s12"><h2>Alarmas activas y no reconocidas <span style="margin-left:auto"><button class="sm" id="bAck2">Reconocer todo</button></span></h2>
  <div class="tw"><table><thead><tr><th>Pri.</th><th>Alarma</th><th>Estado</th><th>Desde</th><th>Causa probable</th><th>Acción recomendada</th><th></th></tr></thead><tbody id="tAl"></tbody></table></div>
  <div class="note">Prioridad: 1 crítica · 2 alta · 3 media · 4 baja. Estados (ISA-18.2): ACTIVA sin reconocer (parpadea), ACTIVA reconocida, NORMAL sin reconocer.</div></section>
 <section class="c s12"><h2>Historial de alarmas</h2><pre id="hAl">Cargando…</pre></section>
</main>

<!-- ======================= MANTENIMIENTO ======================= -->
<main id="mant">
 <section class="c s12"><h2>Plan de mantenimiento preventivo</h2><div class="tw"><table><thead><tr><th>Equipo</th><th>Tarea</th><th>Criterio</th><th>Uso desde el último</th><th style="width:120px">Avance</th><th>Estado</th><th></th></tr></thead><tbody id="tMt"></tbody></table></div>
  <div class="note">Aviso al 90 %, vencido al 100 %. Las tareas por días necesitan la hora del celular (se sincroniza sola al abrir la HMI). «Registrar» pide el responsable y queda en el historial.</div></section>
 <section class="c s12"><h2>Calibración de instrumentos</h2>
  <div class="note" style="margin:0">Requiere la <b>clave de operador</b>. Cada cambio se guarda en la memoria del ESP32 (sobrevive a apagados) y queda en el registro de eventos como CALIBRACION.</div></section>
 <section class="c s6 cal"><h2>SE-03 · Encoder (mm por pulso)</h2>
  <div class="row"><span>Valor actual</span><b id="cMm">—</b></div><div class="row"><span>Pulsos contados en el asistente</span><b id="cEncN">—</b></div>
  <div class="note">1) Marca la banda junto a un punto fijo. 2) Pulsa <b>Iniciar</b>. 3) Haz avanzar la banda (MARCHA) y detenla. 4) Mide con regla cuánto avanzó la marca y pulsa <b>Calcular</b>.<br>Truco: una vuelta completa de banda = largo total de la banda.</div>
  <div class="in2"><input id="iEncMm" type="number" inputmode="decimal" placeholder="distancia medida (mm)"><button class="sm bG" id="bEncI">Iniciar</button><button class="sm" id="bEncF">Calcular</button><button class="sm bG" id="bEncC">✕</button></div>
  <div class="in2"><label style="flex:1">Ajuste manual (mm/pulso)<input id="iMm" type="number" step="0.01" inputmode="decimal"></label><label style="flex:1">Antirrebote (ms)<input id="iDeb" type="number" inputmode="numeric"></label></div>
  <div class="note">Antirrebote: ignora pulsos más seguidos que este tiempo (rebotes y ruido). Debe ser menor que el tiempo entre tornillos a velocidad máxima.</div></section>
 <section class="c s6 cal"><h2>Distancia haz → aleta</h2>
  <div class="row"><span>Valor actual</span><b id="cDist">—</b></div><div class="row"><span>Pulsos desde que la última piedra salió del haz</span><b id="cDs">—</b></div>
  <div class="note"><b>Aprender:</b> con la cinta en marcha, deja pasar UNA piedra y pulsa el botón justo cuando llegue a la aleta.</div>
  <button class="bBig" id="bDistL">¡LLEGÓ A LA ALETA!</button>
  <div class="in2"><button class="sm bG" id="bDm">−0,5</button><input id="iDist" type="number" step="0.1" inputmode="decimal"><button class="sm bG" id="bDp">+0,5</button><span class="note" style="margin:0;white-space:nowrap" id="cDmm"></span></div>
  <div class="note">Si la aleta llega tarde, baja el valor; si se adelanta, súbelo. Admite decimales: el disparo se interpola entre pulsos del encoder.</div></section>
 <section class="c s6 cal"><h2>YV-03 · Aleta y solenoide</h2>
  <label>Tiempo activo (ms)<input id="iTal" type="number" inputmode="numeric"></label>
  <label>La aleta desvía la piedra<select id="iDc"><option value="0">MINERAL (oscura, el RX no la ve)</option><option value="1">GANGA (clara, el RX la ve)</option></select></label>
  <button class="sm" id="bTest2" style="margin-top:8px;width:100%">Probar aleta ahora</button></section>
 <section class="c s6 cal"><h2>ZS-XRT presencia · RX-XRT escáner</h2>
  <div class="row"><span>Presencia / RX en este momento</span><b id="cSen">—</b></div><div class="row"><span>Última piedra en el haz</span><b id="cPd">—</b></div><div class="row"><span>RX en la ventana de la última piedra</span><b id="cRx">—</b></div>
  <div class="in2"><label style="flex:1">Filtro presencia (ms)<input id="iFp" type="number" inputmode="numeric"></label><label style="flex:1">Ventana RX (± pulsos)<input id="iVrx" type="number" step="0.5" inputmode="decimal"></label><label style="flex:1">RX mínimo (ms)<input id="iRxm" type="number" inputmode="numeric"></label></div>
  <div class="in2"><select id="iPl"><option value="1">Presencia NPN (activo en LOW)</option><option value="0">Presencia PNP (activo en HIGH)</option></select>
  <select id="iCl"><option value="1">RX NPN (activo en LOW)</option><option value="0">RX PNP (activo en HIGH)</option></select></div>
  <div class="note">Ventana RX: el escáner y la presencia miran puntos distintos de la caja; el RX cuenta para la piedra si se activa dentro de ± esa distancia. Debe cubrir la separación entre ambos sensores (5 cm ≈ 2 pulsos) y ser menor que la distancia a la aleta. RX mínimo descarta destellos. Si una piedra cuenta doble, sube el filtro de presencia.</div></section>
 <section class="c s12 cal"><h2>Protecciones y velocidad</h2>
  <div class="row"><span>Velocidad actual / nominal</span><b id="cVel">—</b></div>
  <div class="in2"><label style="flex:1">Paro por atasco sin pulsos (ms)<input id="iTa" type="number" inputmode="numeric"></label><label style="flex:1">Alarma de velocidad baja (% nominal)<input id="iVb" type="number" inputmode="numeric"></label></div>
  <button class="bG sm" id="bNom" style="margin-top:8px;width:100%">Tomar velocidad actual como nominal (cinta en marcha)</button>
  <div class="in2" style="margin-top:12px"><button id="bCalS" style="flex:2;background:#1f9d55">Guardar calibración</button><button class="bG" id="bCalR" style="flex:1">Descartar</button><button class="bG" id="bCalF" style="flex:1">Valores de fábrica</button></div>
  <div class="note" id="cMsg"></div></section>
 <section class="c s6 cal"><h2>Base de datos · estado</h2>
  <div class="row"><span>Memoria de archivos (LittleFS)</span><b id="dFs">—</b></div><div class="pb" style="margin:2px 0 6px"><i id="dFsB" style="width:0"></i></div>
  <div class="row"><span>Registro de eventos (actual / anterior)</span><b id="dHi">—</b></div>
  <div class="row"><span>Contactos de la feria</span><b id="dLe">—</b></div>
  <div class="row"><span>Contadores, mantenimiento y calibración (NVS)</span><b id="dNv">—</b></div>
  <div class="row"><span>Ranking del juego</span><b id="dRk">—</b></div>
  <div class="row"><span>Último respaldo</span><b id="dBk">—</b></div>
  <div class="note">El registro de eventos rota solo al llegar a 300 kB: el anterior se conserva como «historial anterior».</div></section>
 <section class="c s6 cal"><h2>Base de datos · operaciones</h2>
  <div class="note" style="margin:0"><b>Exportar</b> (CSV, se abre en Excel)</div>
  <div class="in2"><a class="lnk" href="/historial.csv" style="flex:1"><button class="sm bG" style="width:100%">Historial</button></a><a class="lnk" href="/historial_anterior.csv" style="flex:1"><button class="sm bG" style="width:100%">Historial anterior</button></a><button class="sm bG" id="bLeads" style="flex:1">Contactos</button></div>
  <div class="note"><b>Respaldo</b> (contadores, plan de mantenimiento, calibración y ranking)</div>
  <div class="in2"><button class="sm" id="bBk" style="flex:1;background:#2f6fd6">Descargar respaldo</button><button class="sm bG" id="bRs" style="flex:1">Restaurar desde archivo…</button><input type="file" id="fRs" accept=".txt,text/plain" style="display:none"></div>
  <div class="note"><b>Limpieza</b> (haz un respaldo antes)</div>
  <div class="in2"><button class="sm bG" id="bDh" style="flex:1">Vaciar registro de eventos</button><button class="sm bG" id="bDr2" style="flex:1">Reiniciar ranking</button></div>
  <button class="sm" id="bDz" style="width:100%;margin-top:6px;background:#9b0014">Reiniciar contadores históricos</button>
  <div class="note" id="dMsg" style="font-weight:700"></div></section>
 <section class="c s6"><h2>Paradas y confiabilidad</h2>
  <div class="row"><span>Paradas por operador</span><b id="pO">—</b></div><div class="row"><span>Paradas por emergencia</span><b id="pE">—</b></div>
  <div class="row"><span>Paradas desde la HMI</span><b id="pH">—</b></div><div class="row"><span>Paradas por falla (atasco)</span><b id="pF">—</b></div>
  <div class="row"><span>Tiempo perdido por fallas</span><b id="pT">—</b></div><div class="row"><span>Disponibilidad</span><b id="pDi">—</b></div>
  <div class="row"><span>MTBF (horas de marcha entre fallas)</span><b id="pMt">—</b></div><div class="row"><span>MTTR (tiempo medio de reparación)</span><b id="pMr">—</b></div></section>
 <section class="c s6"><h2>Histórico acumulado CT-03</h2>
  <div class="row"><span>Horas de motor</span><b id="hH">—</b></div><div class="row"><span>Banda recorrida</span><b id="hM">—</b></div>
  <div class="row"><span>Ciclos de aleta</span><b id="hC">—</b></div><div class="row"><span>Arranques / paros</span><b id="hAP">—</b></div>
  <div class="row"><span>Alarmas registradas</span><b id="hAl2">—</b></div><div class="row"><span>Piedras (mineral / ganga)</span><b id="hP">—</b></div>
  <div class="note">Guardado en la memoria no volátil del ESP32.</div></section>
 <section class="c s12"><h2>Registro de eventos <span style="margin-left:auto;text-transform:none;letter-spacing:0"><a class="lnk" href="/historial.csv">Descargar CSV</a></span></h2><pre id="hist">Cargando…</pre></section>
</main>

<!-- ======================= COMPONENTES ======================= -->
<main id="comp">
 <section class="c s12"><h2>Estado de salud de componentes</h2><div class="comp" id="cmp"></div>
 <div class="note">Vida útil: referencia del fabricante o estimada para la maqueta. Componentes «sin señal» se monitorean al integrar el PLC.</div></section>
</main>

<!-- ======================= DIAGNOSTICO ======================= -->
<main id="diag">
 <section class="c s12"><h2>Analizador lógico · últimos 4 s (20 ms)</h2><canvas id="cv" style="height:220px"></canvas></section>
 <section class="c s8"><h2>Entradas y salidas del controlador</h2><div class="tw"><table><thead><tr><th>Señal</th><th>Tag</th><th>GPIO</th><th>Nivel</th><th>Lógica</th><th>Camb.</th><th>Últ. cambio</th></tr></thead><tbody id="tb"></tbody></table></div>
  <div class="note">Nivel = lectura del pin (1 = 3,3 V). Con el divisor, un sensor NPN detectando da 0.</div></section>
 <section class="c s4"><h2>Medidas</h2>
  <div class="row"><span>Pulsos encoder</span><b id="dP">—</b></div><div class="row"><span>Periodo entre pulsos</span><b id="dT">—</b></div>
  <div class="row"><span>Frecuencia encoder</span><b id="dF">—</b></div><div class="row"><span>Última piedra en el haz</span><b id="dPr">—</b></div>
  <div class="row"><span>Memoria libre</span><b id="dH">—</b></div><div class="row"><span>Clientes conectados</span><b id="dC">—</b></div><div class="row"><span>Ciclo máx. del programa</span><b id="dL">—</b></div>
  <button class="bG sm" id="bTest" style="width:100%;margin-top:8px">Probar aleta (0,3 s)</button><button class="bG sm" id="bDr" style="width:100%;margin-top:6px">Reiniciar contadores de cambios</button></section>
</main>

<!-- ======================= JUEGO ======================= -->
<main id="juego">
 <section class="c s12" id="jIni"><h2>🎮 Humano vs. Máquina XRT</h2>
  <div style="font-size:15px">¿Puedes distinguir el <b style="color:#2f6fd6">MINERAL</b> de la <b style="color:#8a7350">GANGA</b> mejor que nuestro escáner? Son <b>10 piedras</b>:</div>
  <ol class="steps"><li>Saca una piedra de la <b>bolsa negra sin mirarla</b> (usa el tacto y el peso).</li><li>Apuesta en tu celular: <b>MINERAL</b> o <b>GANGA</b>.</li><li>Suéltala en la cinta… ¡y mira quién acierta!</li></ol>
  <div id="jOcc" class="note" style="display:none;font-size:14px;color:#7a5d00;background:#fff3cf;padding:8px;border-radius:4px;margin-top:8px"></div>
  <form id="fj" style="margin-top:8px">
   <label>Tu nombre o apodo<input name="n" maxlength="16" required autocomplete="nickname"></label>
   <label>WhatsApp (opcional, para el sorteo de NEWTEL)<input name="w" maxlength="25" inputmode="tel" autocomplete="tel"></label>
   <label class="chk"><input type="checkbox" name="ok" value="1">Quiero participar en el sorteo y acepto que NEWTEL / Eber Condori me contacte por WhatsApp.</label>
   <button type="submit" style="width:100%;margin-top:10px;font-size:18px;padding:14px;background:#f07c00">¡JUGAR!</button><div class="note" id="fjm"></div></form>
 </section>
 <section class="c s12" id="jPlay" style="display:none">
  <div style="display:flex;align-items:center;gap:12px;flex-wrap:wrap"><div><div class="note" style="margin:0">Jugador</div><b id="jNom" style="font-size:20px"></b></div>
   <div style="margin-left:auto;text-align:right"><div class="note" style="margin:0">Aciertos</div><span class="big" id="jPts">0</span><span style="font-size:20px;color:var(--mu)"> / 10</span></div></div>
  <div class="slots" id="jSl"></div>
  <div id="jMsg" style="margin-top:12px;font-size:17px;font-weight:700;text-align:center;min-height:24px"></div>
  <div class="gbtn"><button class="bM" id="apM">MINERAL</button><button class="bGa" id="apG">GANGA</button></div>
  <div style="text-align:center;margin-top:8px"><button class="sm bG" id="apX" style="display:none">↩ La piedra no pasó: anular apuesta</button></div>
  <div id="jWarn" class="note" style="display:none;color:#9b0014;font-weight:700;text-align:center">La cinta está detenida: pide al operador que pulse MARCHA.</div>
  <div id="jEnd" style="display:none;text-align:center;margin-top:10px"><div class="big" id="jEndT"></div><div id="jEndS" style="font-size:17px;margin-top:4px"></div>
   <button class="bG" style="margin-top:12px" onclick="jSalir()">Ceder el turno</button></div>
 </section>
 <section class="c s12"><h2>Ranking del día</h2><table class="rk" id="rk1"></table></section>
</main>

<!-- ======================= RANKING (pantalla grande) ======================= -->
<main id="ranking">
 <section class="c s12 tvh"><div class="ey">FERIA DE INNOVACIÓN TECNOLÓGICA 2026 · INGENIO MINERO INTELIGENTE</div><h1>HUMANO vs. MÁQUINA XRT</h1>
  <div style="color:#c8d0d6;font-size:clamp(14px,1.6vw,20px)">¿Distingues el mineral mejor que el escáner? Conéctate a la red <b>CT03-HMI</b> → <b>192.168.4.1</b> → <b>🎮 Juego</b></div></section>
 <section class="c s6"><h2>🏆 Top 10</h2><table class="rk" id="rk2"></table></section>
 <section class="c s6"><h2>Jugando ahora</h2><div id="tvNow" style="font-size:clamp(20px,3vw,40px);font-weight:900"></div><div class="slots" id="tvSl"></div>
  <div id="tvMsg" style="margin-top:14px;font-size:clamp(18px,2.4vw,32px);font-weight:800;min-height:40px"></div>
  <div class="note" style="margin-top:14px">La máquina no adivina: <b>mide</b> la reflexión infrarroja de cada piedra y decide en milisegundos.</div>
  <div class="note" style="margin-top:18px"><a class="lnk" href="#" onclick="tvAdmin();return false" style="color:#6c767e">admin</a> · <a class="lnk" href="#planta" style="color:#6c767e">salir de pantalla completa</a></div></section>
</main>
<div id="ov"><b></b><span></span></div>

<!-- ======================= ACERCA DE ======================= -->
<main id="acerca">
 <section class="c s12 hero"><div class="ey">FERIA DE INNOVACIÓN TECNOLÓGICA 2026</div><h1>Clasificador automático de minerales XRT · CT-03</h1>
  <p>Proyecto <b>Ingenio Minero Inteligente</b>: planta concentradora a escala con clasificación de mineral por sensores, control automático, HMI industrial, alarmas y mantenimiento preventivo.</p></section>
 <section class="c s6"><h2>Créditos</h2>
  <div class="who"><span class="r a">AUTOR</span><div><b>Eber Condori Fernández</b><small>Ingeniería Electrónica · UATF · Potosí, Bolivia</small></div></div>
  <div class="who"><span class="r p">PATROCINADOR</span><div><b>NEWTEL</b><small>Telecomunicaciones · Potosí</small></div></div>
  <div class="who"><span class="r c">COLABORADOR</span><div><b>Claude</b><small>Asistente de inteligencia artificial · Anthropic</small></div></div>
  <h2 style="margin-top:12px">Tecnología</h2>
  <div class="note" style="margin:0">ESP32 (control y HMI web) · PLC TRILOGIC T100MD-2424+ (versión final) · sensores fotoeléctricos e inductivos 24 V · encoder casero · solenoide con SSR · motorreductores JGA25 · historial y mantenimiento en memoria no volátil.</div>
 </section>
 <section class="c s6"><h2>¿Te interesa automatizar tu proceso?</h2>
  <a class="wa" id="waBtn" href="https://wa.me/591XXXXXXXX?text=Hola%20Eber%2C%20vi%20el%20Clasificador%20CT-03%20en%20la%20Feria%20de%20Innovaci%C3%B3n%20Tecnol%C3%B3gica%202026%20y%20me%20interesa%20saber%20m%C3%A1s." target="_blank" rel="noopener">
   <svg width="22" height="22" viewBox="0 0 24 24" fill="#fff"><path d="M12 2a10 10 0 0 0-8.6 15.1L2 22l5-1.3A10 10 0 1 0 12 2Zm0 18.2c-1.5 0-3-.4-4.3-1.2l-.3-.2-3 .8.8-2.9-.2-.3A8.2 8.2 0 1 1 12 20.2Zm4.5-6.1c-.2-.1-1.5-.7-1.7-.8s-.4-.1-.6.1-.7.8-.8 1-.3.2-.5.1a6.7 6.7 0 0 1-3.3-2.9c-.3-.4.2-.4.7-1.3a.5.5 0 0 0 0-.5l-.8-1.9c-.2-.5-.4-.4-.6-.4h-.5a1 1 0 0 0-.7.3 3 3 0 0 0-.9 2.2 5.2 5.2 0 0 0 1.1 2.7 11.8 11.8 0 0 0 4.5 4 5.1 5.1 0 0 0 3.2.7 2.7 2.7 0 0 0 1.8-1.3 2.2 2.2 0 0 0 .2-1.3c-.1-.1-.3-.2-.5-.3Z"/></svg>
   Escríbeme por WhatsApp · +591 XXXXXXXX</a>
  <div class="ct" style="margin-top:10px"><img src="/qr-wa.png" alt="QR WhatsApp"><div style="flex:1;min-width:160px">
   <div class="note" style="margin:0 0 8px">Escanea el QR con <b>tu</b> celular (con datos) para abrir el chat, o guarda el contacto ahora — funciona sin internet.</div>
   <a class="lnk" href="/contacto.vcf" style="font-weight:700">📇 Guardar contacto de Eber (NEWTEL)</a></div></div>
  <form id="fl" style="margin-top:10px"><h2 style="margin:6px 0 0">O déjanos tus datos y te contactamos</h2>
   <label>Nombre<input name="n" maxlength="60" required autocomplete="name"></label>
   <label>Celular / WhatsApp<input name="c" maxlength="25" required inputmode="tel" autocomplete="tel"></label>
   <label>¿Qué te interesa? (opcional)<input name="i" maxlength="120" placeholder="Automatización, PLC, sensores, internet por fibra…"></label>
   <label class="chk"><input type="checkbox" name="ok" value="1" required>Acepto que NEWTEL / Eber Condori me contacte por WhatsApp sobre este proyecto o sus servicios.</label>
   <button type="submit" style="width:100%;margin-top:10px">Enviar mis datos</button><div class="note" id="flm"></div></form>
 </section>
 <section class="c s12"><h2>Instalar en el celular</h2><div class="note" style="margin:0">
  <b>Android (Chrome):</b> menú ⋮ → «Agregar a la pantalla principal». &nbsp; <b>iPhone (Safari):</b> botón Compartir → «Agregar a inicio» (abre a pantalla completa).<br>
  Aparece el ícono <b>CT-03 HMI</b>; al tocarlo, conéctate primero a la red <b>CT03-HMI</b>.</div></section>
</main>

<script>
const $=id=>document.getElementById(id);let pc=0;let last=0,busy=false,tab='plc',horaEnv=false,histT=0,tendT=0,D=null,T=null;
const f1=(n,d=1)=>Number(n).toLocaleString('es-BO',{minimumFractionDigits:d,maximumFractionDigits:d});
function ago(s){s=Math.max(0,s|0);return s<60?s+' s':s<3600?Math.floor(s/60)+' min':Math.floor(s/3600)+' h '+Math.floor(s%3600/60)+' min'}
const ALM=[
 [1,'Parada de emergencia / PARO','Pulsador PARO o seta presionados, o circuito de paro abierto (cable suelto).','Verificar zona segura, liberar la seta (girar), revisar cableado de GPIO26 y pulsar MARCHA.'],
 [1,'Atasco CT-03: banda sin movimiento','Banda trabada, motor sin tensión o encoder desajustado.','Revisar banda y rodillos, 8 V del LM A y distancia del encoder. Rearrancar con MARCHA.'],
 [2,'Velocidad baja CT-03','Patinaje de banda, tensión de alimentación baja o sobrecarga.','Revisar tensión de banda y 8 V del motor. Si se cambió la velocidad, tomarla como nominal.'],
 [2,'Sensor de presencia bloqueado','Piedra trabada en la caja XRT o reflector desalineado / sucio.','Limpiar la caja XRT y alinear el reflector del G18.'],
 [3,'Escáner RX saturado','Sensibilidad del escáner (IR E3F) muy alta, luz ambiente o banda reflectante.','Bajar la sensibilidad del E3F y proteger la caja de luz directa.'],
 [3,'Solenoide de aleta: sobreciclo','Demasiado mineral seguido o disparos falsos: riesgo de sobrecalentamiento.','Reducir la alimentación, revisar la temperatura del solenoide y el sensor de color.'],
 [3,'Cola de seguimiento llena','Más de 10 piedras entre el sensor y la aleta.','Espaciar la alimentación.'],
 [3,'Mantenimiento vencido','Una o más tareas del plan superaron su intervalo.','Ver pestaña Mantenimiento y registrar la tarea al completarla.'],
 [4,'Mantenimiento próximo','Una o más tareas superaron el 90 % de su intervalo.','Programar la tarea en la próxima parada.'],
 [3,'Encoder irregular','Disco cabeceando, cabeza de tornillo floja o a distinta altura, sensor lejano.','Ajustar el disco y dejar el LJ12A3 a 1,5–2 mm de las cabezas.'],
 [4,'Reloj sin sincronizar','El controlador aún no recibió la hora.','Se sincroniza sola al abrir esta HMI desde un celular.']];
const PLAN=[['CT-03','Banda: tensión, alineación (tracking) y empalme','m'],['CT-03','Motorreductor: ruido, temperatura y acople','h'],['CT-03','Rodamientos de rodillos: holgura y lubricación','h'],
 ['CT-03','Aleta y solenoide: retorno, holgura y terminales','ciclos'],['CT-03','Sensores XRT: limpieza de lentes y reflector','días'],['CT-03','Encoder: distancia sensor–tornillos','días'],
 ['Tablero','Ajuste de bornes y revisión de fusibles','días'],['CT-01','Banda, rodillos y tensión','días'],['AV-01','Detector de metales: prueba con un tornillo','días'],
 ['AV-01','Alimentador: soportes y motor RS-380','días'],['ZR-01','Zaranda: malla, fijaciones y motor RS-380','días'],['Tablero','Convertidores: LM A 8 V, LM B 6 V, XL4016 9 V, LM C 5 V','días'],['TK-2','Sensores de nivel LSH/LSL: limpieza y prueba','días']];
const EQ=[['CT-01','Cinta de carga (O9)'],['TK-2','Tolva de alimentación (LSH/LSL)'],['ZR-01','Zaranda (O3)'],['AV-01','Alimentador vibratorio + detector de metal (O2)'],['CT-03','Cinta clasificadora XRT (O1 + aleta O7)']];

const PIN=[[1,'MARCHA','I1 · pulsador'],[2,'PARO','I2 · NC'],[3,'Encoder CT-03','I3 · pulsos'],[5,'Presencia XRT','I5 · roca en caja'],[6,'Color XRT','I6 · roca clara'],
 [7,'Seta','I7 · NC'],[8,'REARME','I8 · pulsador'],[9,'Selector AUTO','I9'],[10,'Selector MAN','I10'],[11,'Pull-cord','I11 · NC'],[13,'TK-2 nivel alto','I13 · LSH 85 %'],
 [14,'TK-2 nivel bajo','I14 · LSL 55 %'],[15,'Metal','I15 · bajo AV-01']];
const POUT=[[1,'CT-03','O1 · clasificadora'],[2,'Alimentador AV-01','O2 · vibrador'],[3,'Zaranda','O3 · vibrador'],[9,'CT-01','O9 · cinta de carga'],[7,'Aleta','O7 · solenoide (SSR)'],[6,'Zumbador','O6 · opcional']];
const PREL=[[1,'SEGURO','seguridad OK'],[2,'FALLA','enclavada'],[3,'RUN','marcha'],[4,'VACIADO','parada controlada'],[5,'EN_MARCH','arranque completo'],[6,'PERM_TK2','TK-2 acepta'],[7,'ALM_MET','aviso metal'],[8,'EN_CAJA','roca en caja'],[9,'CLARO_V','roca clara'],[10,'MAN_ON','manual habilitado'],[11,'MAN_CT03','orden HMI'],[12,'MAN_AV','orden HMI'],[13,'MAN_ZAR','orden HMI'],[14,'MAN_CT01','orden HMI']];
function chips(el,L,v,al){$(el).innerHTML=L.map(x=>{const on=(v>>(x[0]-1))&1;return '<div class="pch '+(on?(al?'al':'on'):'')+'"><i></i><div>'+x[1]+'<small>'+x[2]+'</small></div></div>'}).join('')}
function plc(d){if(!d||d.modo===undefined)return;const ok=d.ok==1;$('pL').textContent=ok?'OK · '+d.baud+' bd':'sin enlace';$('pL').style.color=ok?'#2fa84f':'#d63a2a';$('pAyuda').style.display=ok?'none':'';$('pDiag').textContent=d.diag||'—';$('pResp').textContent=d.resp||'—';
 const s=ok?d.st:-1;$('pE').textContent=ok?(PST[s]||'—'):'—';$('pE').style.color=ok?PSC[s]:'';$('pT').textContent=ok?d.tot:'—';$('pMG').textContent=ok?d.min+' / '+d.gan:'—';$('pD1').textContent=ok?d.dm1:'—';
 const o=ok?d.out:0,n=ok?d.inp:0,r=ok?d.rel:0;
 const EQ2=[['CT-01','cinta de carga',8],['TK-2',(n>>12&1)?'llena (LSH)':(n>>13&1)?'nivel medio':'baja',-1],['Zaranda','vibrador',2],['AV-01','alimentador',1],['CT-03','clasificadora',0],['Aleta','solenoide',6]];
 $('pFl').innerHTML=EQ2.map((e,i)=>(i?'<div class="eq ar">→</div>':'')+'<div class="eq '+((e[2]>=0&&(o>>e[2]&1))?'on':'')+'"><b>'+e[0]+'</b>'+e[1]+'</div>').join('');
 manUi(d,ok);chips('pIn',PIN,n);chips('pOut',POUT,o);chips('pRel',PREL,r);
 chips('pAl',[[1,'Seta pulsada','bit 1'],[2,'Pull-cord tirado','bit 2'],[3,'Metal detectado','bit 4'],[4,'TK-2 llena','bit 8']],ok?d.alm:0,true);
 $('pMe').innerHTML=[['Total',d.tot],['Mineral',d.min],['Ganga',d.gan],['Metal',d.met],['Velocidad CT-03',d.vel+' pulsos/s'],['Largo última roca',d.lar+' pulsos'],['Lecturas',d.lec],['Errores',d.err]]
  .map(x=>'<div class="pch"><div>'+x[0]+'<small>'+(ok||x[0]=='Lecturas'||x[0]=='Errores'?x[1]:'—')+'</small></div></div>').join('')}
const PST=['PARADA','ARRANCANDO','EN MARCHA','VACIANDO','FALLA / EMERGENCIA','MANUAL'],PSC=['#6c767e','#f0a500','#2fa84f','#2f6fd6','#d63a2a','#8a6cd6'];
let mCmd=0,mOk=false;
function manSend(q){const k=$('pK').value;if(!k){$('mMsg').textContent='escribe la clave de operador';return}
 fetch('/plc/man?k='+encodeURIComponent(k)+'&'+q,{method:'POST'}).then(r=>r.text()).then(t=>{$('mMsg').textContent=t=='ok'?'':t})}
function man(b){const bit=+b.dataset.b;manSend('b='+(mCmd^bit))}
function manTodo(){manSend('b=0')}
function manAl(){manSend('b='+mCmd+'&a=1')}
function manUi(d,ok){mOk=ok&&d.st==5&&((d.rel>>9)&1)==1;mCmd=ok?(d.cmd|0):0;
 document.querySelectorAll('.mb').forEach(b=>{b.disabled=!mOk;b.classList.toggle('on',ok&&((d.out>>+b.dataset.o)&1)==1)});
 $('mAl').disabled=!mOk;$('mNota').style.color=mOk?'#2fa84f':''}
function dm1(){const v=$('pV').value,k=$('pK').value;fetch('/plc/dm1?v='+encodeURIComponent(v)+'&k='+encodeURIComponent(k),{method:'POST'}).then(r=>r.text()).then(t=>{$('pMsg').textContent=t})}
function show(){tab=(location.hash||'#plc').slice(1);if(!document.getElementById(tab)||document.getElementById(tab).tagName!='MAIN')tab='plc';
 document.querySelectorAll('main').forEach(m=>m.classList.toggle('on',m.id==tab));document.body.classList.toggle('tv',tab=='ranking');document.querySelectorAll('nav a').forEach(a=>a.classList.toggle('on',a.dataset.t==tab));histT=0;tendT=0}
window.addEventListener('hashchange',show);show();
setInterval(()=>{$('clk').textContent=new Date().toLocaleString('es-BO',{day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit',second:'2-digit'})},1000);
function estadoTxt(r){return r.paro?['PARO / EMERGENCIA','emg']:r.falla?['DETENIDO POR FALLA','fal']:r.marcha?['EN MARCHA','run']:['DETENIDO','stop']}
function mtState(p){return p<0?['SIN REGISTRO','cN']:p>=100?['VENCIDO','cF']:p>=90?['PRÓXIMO','cW']:['OK','cOK']}
function banner(d){const act=d.al.map((a,i)=>({i,a:a[0],k:a[1],t:a[2],p:ALM[i][0]})).filter(x=>x.a||!x.k);
 const b=$('abar');if(!act.length){b.className='';$('atx').textContent='Sin alarmas activas';$('bAckAll').style.display='none';return act}
 act.sort((x,y)=>x.p-y.p||(x.k-y.k));const top=act[0],unack=act.some(x=>!x.k);
 b.className='ap'+top.p+(unack?' bl':'');$('atx').innerHTML=`<b>${act.filter(x=>x.a).length} activa(s)</b> · ${ALM[top.i][1]}${unack?' · <b>SIN RECONOCER</b>':''}`;$('bAckAll').style.display=unack?'':'none';return act}
function draw(d){D=d;const r=d.run,act=banner(d),[et,ec]=estadoTxt(r);{const b=$("bParo");b.dataset.m=r.marcha?1:0;b.textContent=r.marcha?"PARO":r.paro?"PARO ACTIVO · liberar PARO / seta":"MARCHA / REANUDAR";b.className=r.marcha?"bR":r.paro?"bR bOff":"bR bOn"}
 // planta
 $('kE').textContent=et;$('kE').style.color=ec=='run'?'var(--ok)':ec=='emg'?'var(--p1)':ec=='fal'?'var(--p2)':'';
 const runS=d.h.motorH*3600,disp=runS+d.h.fallaS>0?runS/(runS+d.h.fallaS)*100:100;$('kD').textContent=f1(disp)+' %';
 $('kA').textContent=act.filter(x=>x.a).length;
 const e3=$('e-CT03');e3.classList.add('on');e3.classList.toggle('run',!!r.marcha);e3.classList.toggle('al',!!(r.paro||r.falla));
 ['i-XP','i-XC','i-SE','i-YV'].forEach((id,j)=>$(id).classList.toggle('act',[r.pres,r.clar,r.marcha&&r.vel>0.2,r.aleta][j]));
 document.querySelectorAll('.flow').forEach(f=>f.classList.remove('on'));
 const mt=d.mt;const nxt=tag=>{let best=null;PLAN.forEach((p,i)=>{if(p[0].includes(tag)){const v=mt[i][0];if(best===null||v>best.v)best={v,i}}});return best};
 $('tEq').innerHTML=EQ.map(e=>{const live=e[0]=='CT-03';const b=nxt(e[0]);const [mtx,mc]=b?mtState(b.v):['—','cN'];
  const st=live?`<span class="chip ${ec=='run'?'cOK':ec=='emg'?'cF':ec=='fal'?'cA':'cN'}">${et}</span>`:'<span class="chip cN">SIN SEÑAL · fase 2</span>';
  return `<tr><td><b>${e[0]}</b></td><td>${e[1]}</td><td>${st}</td><td>${live?f1(d.h.motorH,2):'—'}</td><td>${live?d.h.arr:'—'}</td><td>${b?`<span class="chip ${mc}">${mtx}</span> ${PLAN[b.i][1]}`:'—'}</td></tr>`}).join('');
 // ct03
 $('st').textContent=et;$('st').className='st '+ec;
 $('stSub').textContent=r.paro?'Liberar PARO / seta y pulsar MARCHA':r.falla?'Reconocer la alarma, revisar y pulsar MARCHA':r.marcha?'Clasificando':(r.remoto?'Detenido desde la HMI':'Pulsar MARCHA (tablero o HMI)');
 document.body.classList.toggle('mv',!!r.marcha&&r.vel>0.2);document.body.classList.toggle('fl',!!r.aleta);
 document.documentElement.style.setProperty('--sp',(r.vel>0?Math.max(.15,4.8/r.vel):1)+'s');
 $('xrt').setAttribute('fill',r.pres?'#ffe9a8':'#eceeef');$('haz').setAttribute('stroke',r.pres?'#f07c00':'#9aa3aa');$('ir').setAttribute('fill',r.clar?'#ffffff':'#b9bfc4');
 $('flap').querySelector('rect').setAttribute('fill',r.aleta?'#f07c00':'#5d6770');
 $('cola').textContent=r.cola;$('velS').textContent=f1(r.vel);$('velN').textContent=f1(r.velNom)+' cm/s';
 $('pd').textContent=f1(r.dist)+' pulsos';$('pt').textContent=r.taleta+' ms';$('up').textContent=ago(r.uptime);
 const s=d.ses;$('tot').textContent=s.tot;$('min').textContent=s.min;$('gan').textContent=s.gan;$('alz').textContent=s.alz;$('ley').textContent=s.tot?f1(s.min/s.tot*100)+' %':'—';
 $('tPie').innerHTML=d.ev.length?d.ev.map(e=>`<tr><td>${e[0]}</td><td><span class="chip ${e[1]=='M'?'cOK':'cN'}">${e[1]=='M'?'MINERAL (oscura)':'GANGA (clara)'}</span></td><td>${e[1]=='M'?'Aleta → concentrado':'Paso libre → ganga'}</td><td>${ago(e[2])}</td></tr>`).join(''):'<tr><td colspan="4" class="note">Sin piedras en esta sesión</td></tr>';
 // alarmas
 $('tAl').innerHTML=act.length?act.map(x=>{const st=x.a?(x.k?'<span class="chip cA">ACTIVA · reconocida</span>':'<span class="chip cF">ACTIVA · SIN RECONOCER</span>'):'<span class="chip cW">NORMAL · sin reconocer</span>';
  return `<tr><td><span class="pr pr${x.p}">${x.p}</span></td><td><b>${ALM[x.i][1]}</b></td><td>${st}</td><td>${ago(x.t)}</td><td style="min-width:200px">${ALM[x.i][2]}</td><td style="min-width:220px">${ALM[x.i][3]}</td><td>${x.k?'':`<button class="sm" onclick="ack(${x.i})">Reconocer</button>`}</td></tr>`}).join(''):'<tr><td colspan="7" class="note">Sin alarmas</td></tr>';
 // mantenimiento
 $('tMt').innerHTML=PLAN.map((p,i)=>{const [pc,val,iv]=mt[i];const [tx,cl]=mtState(pc);const live=p[0]=='CT-03'||p[0]=='Tablero';
  const u=pc<0?'sin registro':(p[2]=='h'?f1(val,1)+' h':p[2]=='m'?f1(val,0)+' m':p[2]=='ciclos'?Math.round(val)+' ciclos':f1(val,1)+' días');
  return `<tr class="${pc>=100?'w100':pc>=90?'w90':''}"><td><b>${p[0]}</b></td><td>${p[1]}</td><td>cada ${iv} ${p[2]}</td><td>${u}</td><td><div class="pb"><i style="width:${Math.max(0,Math.min(100,pc))}%"></i></div></td><td><span class="chip ${cl}">${tx}</span></td><td><button class="sm bG" onclick="mant(${i})">Registrar</button></td></tr>`}).join('');
 const h=d.h;$('pO').textContent=h.pOper;$('pE').textContent=h.pEmerg;$('pH').textContent=h.pHmi;$('pF').textContent=h.pFalla;$('pT').textContent=ago(h.fallaS);
 $('pDi').textContent=f1(disp)+' %';$('pMt').textContent=h.pFalla?f1(h.motorH/h.pFalla,2)+' h':'sin fallas';$('pMr').textContent=h.pFalla?ago(h.fallaS/h.pFalla):'—';
 $('hH').textContent=f1(h.motorH,2)+' h';$('hM').textContent=f1(h.metros)+' m';$('hC').textContent=h.ciclos;$('hAP').textContent=h.arr+' / '+h.paros;$('hAl2').textContent=h.alarmas;$('hP').textContent=`${h.pie} (${h.min} / ${h.gan})`;
 // componentes
 const c=d.comp,velPct=r.velNom>0?r.vel/r.velNom*100:0;
 const relLife=h.arr/100000*100,solLife=h.ciclos/500000*100;
 const C=[
  ['Motorreductor JGA25-370 (M-03)',r.falla?'F':r.marcha&&velPct<70?'W':'OK',[['Estado',r.marcha?'En marcha':'Detenido'],['Horas de operación',f1(h.motorH,2)+' h'],['Arranques',h.arr+' ('+(h.motorH>0.01?f1(h.arr/Math.max(h.motorH,0.01),0):'—')+' /h)'],['Próximo servicio',mtState(mt[1][0])[0]]]],
  ['Banda CT-03',r.falla?'F':r.marcha&&velPct<70?'W':'OK',[['Velocidad',f1(r.vel)+' cm/s'],['% de la nominal',r.marcha?f1(velPct,0)+' %':'—'],['Recorrido total',f1(h.metros)+' m'],['Inspección',mtState(mt[0][0])[0]]]],
  ['Encoder casero LJ12A3 (SE-03)',d.al[9][0]?'W':d.al[1][0]?'F':'OK',[['Último pulso','hace '+ago(c.encHace)],['Irregularidad',r.marcha?c.jit+' %':'—'],['Pulsos totales',r.pulsos],['Ajuste',mtState(mt[5][0])[0]]]],
  ['Sensor presencia G18 (ZS-XRT)',d.al[3][0]?'F':'OK',[['Estado',r.pres?'Piedra en el haz':'Libre'],['Último cambio','hace '+ago(c.presHace)],['Bloqueo',d.al[3][0]?'SÍ':'no'],['Limpieza',mtState(mt[4][0])[0]]]],
  ['Escáner RX · simulado con IR E3F (RX-XRT)',d.al[4][0]?'W':'OK',[['Estado',r.clar?'Ve clara':'Oscura / nada'],['Último cambio','hace '+ago(c.irHace)],['Saturación',d.al[4][0]?'SÍ':'no'],['Limpieza',mtState(mt[4][0])[0]]]],
  ['Solenoide JF-0530B + SSR (YV-03)',d.al[5][0]?'W':'OK',[['Ciclos totales',h.ciclos],['Ritmo actual',c.duty+' / '+c.dutyMax+' ciclos/min'],['Vida estimada consumida',f1(solLife,2)+' %'],['Revisión',mtState(mt[3][0])[0]]]],
  ['Relé K1 CT-03 (módulo A2)',relLife>80?'W':'OK',[['Operaciones',h.arr],['Vida eléctrica (100 000 op.)',f1(relLife,3)+' %'],['Estado',r.marcha?'Cerrado':'Abierto'],['Bornes del tablero',mtState(mt[6][0])[0]]]],
  ['Mandos PARO / seta',r.paro?'W':'OK',[['Cadena de paro',r.paro?'ABIERTA':'Cerrada'],['Paros por emergencia',h.pEmerg],['Paros de operador',h.pOper],['Tipo','NC en serie (seguro ante corte)']]],
  ['Sensores de nivel TK-2','N',[['LSH-TK2','PLC I13'],['LSL-TK2','PLC I14'],['Estado en vivo','pestaña Planta PLC'],['Prueba',mtState(mt[12][0])[0]]]],
  ['Detector de metales MD-01','N',[['Sensor','inductivo'],['Entrada','PLC I15'],['Estado en vivo','pestaña Planta PLC'],['Ubicación','bajo AV-01']]],
  ['Cinta CT-01','N',[['Motor','JGA25-370 · 8 V'],['Salida','PLC O9 · relé A2-IN4'],['Estado en vivo','pestaña Planta PLC'],['Inspección',mtState(mt[7][0])[0]]]],
  ['Zaranda y alimentador','N',[['ZR-01','RS-380 · 9 V (XL4016) · O3'],['AV-01','RS-380 · 8 V (LM A) · O2'],['Estado en vivo','pestaña Planta PLC'],['Inspección',mtState(Math.max(mt[9][0],mt[10][0],mt[11][0]))[0]]]]];
 const lab={OK:['OK','cOK'],W:['ATENCIÓN','cW'],F:['FALLA','cF'],N:['SIN SEÑAL','cN']};
 $('cmp').innerHTML=C.map(x=>`<div class="cc ${x[1]}"><h3>${x[0]}<span class="chip ${lab[x[1]][1]}">${lab[x[1]][0]}</span></h3>${x[2].map(y=>`<div class="row"><span>${y[0]}</span><b>${y[1]}</b></div>`).join('')}</div>`).join('');
 if(!r.hora&&!horaEnv){horaEnv=true;fetch('/hora?t='+Math.floor(Date.now()/1000),{method:'POST'})}
}
function rend(){if(!T)return;const n=T.r.reduce((a,b)=>a+b,0),act=T.v.filter(v=>v>0).length*5/60;$('kR').textContent=act>0?f1(n/act,1)+' piedras/min':'0 piedras/min'}
function trend(t){T=t;const cv=$('tr'),dpr=devicePixelRatio||1,W=cv.clientWidth,H=cv.clientHeight;if(cv.width!=Math.round(W*dpr)){cv.width=W*dpr;cv.height=H*dpr}
 const x=cv.getContext('2d');x.setTransform(dpr,0,0,dpr,0,0);x.clearRect(0,0,W,H);const L=36,B=H-16,N=t.v.length;
 const vmax=Math.max(10,...t.v.map(v=>v/10),(D?D.run.velNom:0)*1.2),rmax=Math.max(4,...t.r);
 x.strokeStyle='#e1e4e6';x.fillStyle='#5d6770';x.font='10px system-ui';for(let g=0;g<=4;g++){const y=B-(B-6)*g/4;x.beginPath();x.moveTo(L,y);x.lineTo(W,y);x.stroke();x.fillText(f1(vmax*g/4,0),4,y+3)}
 const bw=(W-L)/N;x.fillStyle='#c9b48f';t.r.forEach((v,i)=>{const h=(B-6)*v/rmax;x.fillRect(L+i*bw,B-h,Math.max(1,bw-1),h)});
 if(D&&D.run.velNom>0){const y=B-(B-6)*D.run.velNom/vmax;x.setLineDash([4,4]);x.strokeStyle='#1f9d55';x.beginPath();x.moveTo(L,y);x.lineTo(W,y);x.stroke();x.setLineDash([])}
 x.strokeStyle='#2f6fd6';x.lineWidth=2;x.beginPath();t.v.forEach((v,i)=>{const X=L+i*bw+bw/2,Y=B-(B-6)*(v/10)/vmax;i?x.lineTo(X,Y):x.moveTo(X,Y)});x.stroke();x.lineWidth=1;
 x.fillStyle='#5d6770';x.fillText('−10 min',L,H-3);x.fillText('ahora',W-30,H-3)}
const SIG=[['Encoder','SE-03','34',0],['Presencia','ZS-XRT','35',1],['Escáner RX','RX-XRT','32',2],['MARCHA','HS-01','25',3],['PARO / seta','HS-02','26',4]];
function diag(d){const pins=[d.pin.enc,d.pin.pres,d.pin.clar,d.pin.marcha,d.pin.paro];
 const lg=[d.pin.enc?'libre':'TORNILLO',d.pin.pres?'libre':'PIEDRA',d.pin.clar?'oscura/nada':'CLARA',d.pin.marcha?'suelto':'PULSADO',d.pin.paro?'ABIERTA':'cerrada'];
 let h=SIG.map((s,i)=>`<tr><td>${s[0]}</td><td>${s[1]}</td><td>${s[2]}</td><td><span class="pin p${pins[i]}">${pins[i]}</span></td><td>${lg[i]}</td><td>${d.cambios[i]}</td><td>${d.hace[i]>6000?'—':f1(d.hace[i]/10)+' s'}</td></tr>`).join('');
 h+=`<tr><td>Motor (relé K1)</td><td>M-03</td><td>27</td><td><span class="pin p${d.pin.motor}">${d.pin.motor}</span></td><td>${d.pin.motor?'ACTIVO':'apagado'}</td><td></td><td></td></tr>`;
 h+=`<tr><td>Aleta (SSR)</td><td>YV-03</td><td>33</td><td><span class="pin p${d.pin.sol}">${d.pin.sol}</span></td><td>${d.pin.sol?'ACTIVA':'reposo'}</td><td></td><td></td></tr>`;$('tb').innerHTML=h;
 $('dP').textContent=d.pulsos;$('dT').textContent=d.encMs?f1(d.encMs)+' ms':'—';$('dF').textContent=f1(d.encHz,2)+' Hz';$('dPr').textContent=d.presMs?`${d.presMs} ms · ${d.presP} pulsos`:'—';
 $('dH').textContent=f1(d.heap/1024,0)+' kB';$('dC').textContent=d.clientes;$('dL').textContent=d.loopMs+' ms';
 const cv=$('cv'),dpr=devicePixelRatio||1,W=cv.clientWidth,H=cv.clientHeight;if(cv.width!=Math.round(W*dpr)){cv.width=W*dpr;cv.height=H*dpr}
 const x=cv.getContext('2d');x.setTransform(dpr,0,0,dpr,0,0);x.clearRect(0,0,W,H);const N=d.s.length/2;
 const rows=[['ENC',0,'#f07c00'],['PRES',1,'#1d2328'],['RX',2,'#8a7350'],['MARCHA',3,'#1f9d55'],['PARO',4,'#d0021b'],['MOTOR',5,'#2f6fd6'],['ALETA',6,'#f07c00']];
 const rh=(H-14)/rows.length,lx=60;x.font='11px system-ui';
 rows.forEach((r,ri)=>{const y0=ri*rh;x.fillStyle='#5d6770';x.fillText(r[0],6,y0+rh/2+4);x.strokeStyle='#e1e4e6';x.beginPath();x.moveTo(lx,y0+rh-.5);x.lineTo(W,y0+rh-.5);x.stroke();
  x.strokeStyle=r[2];x.lineWidth=2;x.beginPath();for(let i=0;i<N;i++){const v=(parseInt(d.s.substr(i*2,2),16)>>r[1])&1;const X=lx+i*(W-lx)/N,Y=y0+(v?5:rh-6);i?x.lineTo(X,Y):x.moveTo(X,Y)}x.stroke();x.lineWidth=1});
 x.fillStyle='#5d6770';x.fillText('−4 s',lx,H-2);x.fillText('ahora',W-34,H-2)}
async function get(u,txt){const ac=new AbortController();const t=setTimeout(()=>ac.abort(),1800);const r=await fetch(u,{signal:ac.signal,cache:'no-store'});clearTimeout(t);return txt?r.text():r.json()}
async function hist(){histT=Date.now();try{const t=(await get('/ultimos',1)).trim();const L=t?t.split('\n').filter(l=>!l.startsWith('fecha_hora')).reverse():[];
 $('hist').textContent=L.length?L.join('\n'):'Sin eventos';$('hAl').textContent=L.filter(l=>l.includes(',ALARMA')).join('\n')||'Sin alarmas registradas'}catch(e){}}
async function poll(){if(busy)return;busy=true;try{
 pc++;if(tab=='plc'){plc(await get('/plc'));if(pc%6==0)draw(await get('/estado'))}else if(tab=='diag'){const d=await get('/diag');diag(d)}else if(tab=='juego'||tab=='ranking'){juego(await get('/juego?t='+encodeURIComponent(TOK)));if(pc%6==0)draw(await get('/estado'))}else{draw(await get('/estado'))}
 if((tab=='ct03'||tab=='planta')&&Date.now()-tendT>(tab=='ct03'?5000:10000)){tendT=Date.now();const t=await get('/tend');if(tab=='ct03')trend(t);else T=t;rend()}
 if(tab=='mant'&&pc%2==0)cal(await get('/cal'));
 if(tab=='mant'&&Date.now()-dbT>5000){dbT=Date.now();dbInfo(await get('/db/info'))}
 if((tab=='mant'||tab=='alarmas')&&Date.now()-histT>5000)await hist();
 last=Date.now()}catch(e){}busy=false;const ok=Date.now()-last<3000;$('cd').classList.toggle('on',ok);$('ct').textContent=ok?'en línea':'sin conexión'}
setInterval(poll,500);poll();
function post(u){return fetch(u,{method:'POST'}).then(()=>{histT=0})}
function ack(i){post('/ack?i='+i)}
function mant(i){const r=prompt('Mantenimiento realizado:\n'+PLAN[i][0]+' · '+PLAN[i][1]+'\n\nResponsable (nombre o iniciales):');if(r!==null)post('/mant?i='+i+'&r='+encodeURIComponent(r.trim()||'-'))}
$('bAckAll').onclick=$('bAck2').onclick=()=>post('/ack');
$('bParo').onclick=async()=>{const b=$('bParo');if(b.dataset.m=='1'){post('/paro');return}
 if(D&&D.run.paro){$('mMsg').textContent='Libere el PARO y la seta del tablero.';return}
 if(!confirm('¿Arrancar la cinta CT-03?\nVerifique que no haya manos ni objetos en la banda.'))return;
 const r=await postK('/marcha');if(r)$('mMsg').textContent=r.ok?'':r.t};$('bRst').onclick=()=>{if(confirm('¿Reiniciar los contadores de esta sesión?'))post('/reset')};
$('bNom').onclick=async()=>{if(confirm('¿Tomar la velocidad actual como nominal? (la cinta debe estar en marcha normal)')){const r=await postK('/nominal');if(r)calMsg(r.ok?'Velocidad nominal guardada':r.t,r.ok)}};
// ---------------- CALIBRACION ----------------
let CAL=null,calDirty=false,dbT=0;
const kb=n=>n<1024?n+' B':f1(n/1024,n<10240?1:0)+' kB';
function dbMsg(t,ok){const e=$('dMsg');e.textContent=t;e.style.color=ok?'#14683a':'#9b0014'}
function dbInfo(i){const pc=i.fsTot?i.fsUso/i.fsTot*100:0;$('dFs').textContent=kb(i.fsUso)+' de '+kb(i.fsTot)+' ('+f1(pc,0)+' %)';$('dFsB').style.width=pc+'%';$('dFsB').style.background=pc>85?'var(--p1)':'#7d878f';
 $('dHi').textContent=kb(i.hist)+' / '+kb(i.histOld);$('dLe').textContent=i.leads?kb(i.leads):'vacío';$('dNv').textContent=i.nvsLibre+' entradas libres';
 $('dRk').textContent=i.ranking+' jugadores';$('dBk').textContent=i.ultResp?new Date(i.ultResp*1000).toLocaleString('es-BO'):'nunca'}
function bajar(blob,nom){const a=document.createElement('a');a.href=URL.createObjectURL(blob);a.download=nom;document.body.appendChild(a);a.click();setTimeout(()=>{URL.revokeObjectURL(a.href);a.remove()},1000)}
function kop(){let k=sessionStorage.getItem('kop');if(!k){k=prompt('Clave de operador:');if(!k)return null;sessionStorage.setItem('kop',k)}return k}
async function postK(u,data){const k=kop();if(k===null)return null;try{const r=await fetch(u,{method:'POST',body:new URLSearchParams(Object.assign({k},data||{}))});const t=await r.text();
 if(r.status==403)sessionStorage.removeItem('kop');histT=0;return{ok:r.ok,t}}catch(e){return{ok:false,t:'Sin conexión con el ESP32'}}}
function calMsg(t,ok){const e=$('cMsg');e.textContent=t;e.style.color=ok?'#14683a':'#9b0014'}
const CF=[['iVrx','vrx'],['iRxm','rxm'],['iMm','mm'],['iDeb','deb'],['iDist','dist'],['iTal','tal'],['iDc','dc'],['iFp','fp'],['iPl','pl'],['iCl','cl'],['iTa','ta'],['iVb','vb']];
function calFill(){if(!CAL)return;CF.forEach(([i,k])=>$(i).value=CAL[k]);calDirty=false;calMm()}
function calMm(){const n=+$('iDist').value,m=+$('iMm').value;$('cDmm').textContent=n&&m?'≈ '+f1(n*m/10)+' cm':''}
function cal(c){const first=!CAL;CAL=c;
 $('cMm').textContent=f1(c.mm,2)+' mm/pulso';$('cEncN').textContent=c.encOn?c.encN+' pulsos (midiendo…)':'—';
 $('cDist').textContent=f1(c.dist)+' pulsos ≈ '+f1(c.dist*c.mm/10)+' cm';$('cDs').textContent=c.dsal<0?'— (aún no pasa ninguna)':f1(c.dsal);
 $('cSen').textContent=(c.pres?'PIEDRA':'libre')+' / '+(c.rx?'CLARA':'oscura/nada');
 $('cPd').textContent=c.presMs?c.presMs+' ms · '+c.presP+' pulsos':'—';$('cRx').textContent=c.rxRes=='-'?'—':c.rxUlt+' ms → '+(c.rxRes=='G'?'GANGA':'MINERAL');
 $('cVel').textContent=f1(c.vel)+' / '+f1(c.velNom)+' cm/s';
 if(first||!calDirty)calFill()}
CF.forEach(([i])=>$(i).addEventListener('input',()=>{calDirty=true;calMm()}));
$('bDm').onclick=()=>{$('iDist').value=Math.max(1,+$('iDist').value-0.5).toFixed(1);calDirty=true;calMm()};
$('bDp').onclick=()=>{$('iDist').value=(+$('iDist').value+0.5).toFixed(1);calDirty=true;calMm()};
$('bCalR').onclick=()=>{calFill();calMsg('',1)};
$('bCalS').onclick=async()=>{const d={};CF.forEach(([i,k])=>d[k]=$(i).value);const r=await postK('/cal',d);if(r){calMsg(r.ok?'Guardado: '+r.t:r.t,r.ok);if(r.ok){calDirty=false;CAL=null}}};
$('bCalF').onclick=async()=>{if(!confirm('¿Volver a los valores de fábrica del programa?'))return;const r=await postK('/cal/fab');if(r){calMsg(r.ok?'Valores de fábrica restaurados':r.t,r.ok);CAL=null;calDirty=false}};
$('bEncI').onclick=async()=>{const r=await postK('/cal/enc',{a:'ini'});if(r)calMsg(r.ok?'Midiendo: haz avanzar la banda y luego pulsa Calcular':r.t,r.ok)};
$('bEncC').onclick=async()=>{await postK('/cal/enc',{a:'can'});calMsg('Asistente cancelado',1)};
$('bEncF').onclick=async()=>{const r=await postK('/cal/enc',{a:'fin',mm:$('iEncMm').value});if(r){calMsg(r.t,r.ok);if(r.ok)CAL=null}};
$('bDistL').onclick=async()=>{const r=await postK('/cal/dist');if(r){calMsg(r.ok?'Aprendido: '+r.t:r.t,r.ok);if(r.ok)CAL=null}};
$('bTest2').onclick=()=>post('/test');
$('bLeads').onclick=()=>{const k=prompt('Clave de contactos de la feria:');if(k)location.href='/leads.csv?k='+encodeURIComponent(k)};
$('bBk').onclick=async()=>{const k=kop();if(k===null)return;try{const r=await fetch('/db/respaldo',{method:'POST',body:new URLSearchParams({k})});
 if(r.status==403){sessionStorage.removeItem('kop');dbMsg('Clave de operador incorrecta');return}
 const d=new Date(),f=d.getFullYear()+'-'+String(d.getMonth()+1).padStart(2,'0')+'-'+String(d.getDate()).padStart(2,'0')+'_'+String(d.getHours()).padStart(2,'0')+String(d.getMinutes()).padStart(2,'0');
 bajar(await r.blob(),'CT03_respaldo_'+f+'.txt');dbMsg('Respaldo descargado',1);dbT=0;histT=0}catch(e){dbMsg('Sin conexión con el ESP32')}};
$('bRs').onclick=()=>$('fRs').click();
$('fRs').onchange=async e=>{const fl=e.target.files[0];e.target.value='';if(!fl)return;const d=await fl.text();
 if(!d.startsWith('CT03-RESPALDO')){dbMsg('Ese archivo no es un respaldo del CT-03');return}
 if(!confirm('¿Restaurar el respaldo «'+fl.name+'»?\nSe reemplazan contadores, mantenimiento, calibración y ranking actuales.'))return;
 const r=await postK('/db/restaurar',{d});if(r){dbMsg(r.t,r.ok);if(r.ok){CAL=null;calDirty=false;dbT=0}}};
$('bDh').onclick=async()=>{if(!confirm('¿Vaciar el registro de eventos (actual y anterior)?\nExpórtalo antes si lo necesitas.'))return;const r=await postK('/db/borrarhist');if(r){dbMsg(r.ok?'Registro de eventos vaciado':r.t,r.ok);dbT=0}};
$('bDr2').onclick=async()=>{if(!confirm('¿Borrar todo el ranking del juego?'))return;const r=await postK('/juego/reset');if(r){dbMsg(r.ok?'Ranking reiniciado':r.t,r.ok);dbT=0}};
$('bDz').onclick=async()=>{const c=prompt('Se pondrán en cero las horas de motor, metros, ciclos, paradas, piedras y el plan de mantenimiento.\nHaz un respaldo antes.\n\nEscribe BORRAR para confirmar:');
 if(c===null)return;if(c.trim().toUpperCase()!='BORRAR'){dbMsg('Cancelado: no escribiste BORRAR');return}const r=await postK('/db/reiniciar',{c:'BORRAR'});if(r){dbMsg(r.ok?'Contadores históricos reiniciados':r.t,r.ok);dbT=0}};
$('bParo').addEventListener('dblclick',e=>e.preventDefault());
// ---------------- JUEGO ----------------
let TOK=sessionStorage.getItem('tok')||'',lastEv=null,AC=null,JG=null;
function beep(ok){try{AC=AC||new (window.AudioContext||window.webkitAudioContext)();const o=AC.createOscillator(),g=AC.createGain();o.connect(g);g.connect(AC.destination);
 const t=AC.currentTime;o.type=ok?'triangle':'sawtooth';o.frequency.setValueAtTime(ok?660:220,t);if(ok)o.frequency.setValueAtTime(990,t+.12);else o.frequency.setValueAtTime(160,t+.15);
 g.gain.setValueAtTime(.25,t);g.gain.exponentialRampToValueAtTime(.001,t+.45);o.start(t);o.stop(t+.5)}catch(e){};try{navigator.vibrate&&navigator.vibrate(ok?[60,40,60]:[300])}catch(e){}}
function ov(cls,b,sp){const o=$('ov');o.className='on '+cls;o.querySelector('b').textContent=b;o.querySelector('span').textContent=sp;clearTimeout(o._t);o._t=setTimeout(()=>o.className='',1800)}
const NM={M:'MINERAL',G:'GANGA'};
function slots(el,j,mine){let h='';for(let i=0;i<j.ronda;i++){const r=j.res[i];if(r)h+=`<i class="${r[0]==r[1]?'ok':'no'}">${r[0]==r[1]?'✓':'✗'}</i>`;else h+=`<i class="${i==j.n&&j.activo&&!j.fin?'cur':''}">${i+1}</i>`}el.innerHTML=h}
function rkHtml(j){if(!j.rk.length)return '<tr><td></td><td class="note">Aún nadie juega. ¡Sé el primero!</td></tr>';const md=['🥇','🥈','🥉'];
 return j.rk.map((r,i)=>`<tr class="${j.fin&&j.lugar==i+1?'me':''}"><td>${md[i]||i+1}</td><td>${r[0].replace(/</g,'&lt;')}</td><td style="text-align:right;font-weight:900">${r[1]}/10</td><td style="text-align:right;color:var(--mu)">${r[2]} s</td></tr>`).join('')}
function juego(j){JG=j;const mine=!!(TOK&&j.mio);$('rk1').innerHTML=$('rk2').innerHTML=rkHtml(j);
 // pantalla grande
 $('tvNow').textContent=j.activo?j.nom+' · '+j.pts+'/'+j.ronda:'Esperando jugador…';slots($('tvSl'),j);
 if(lastEv!==null&&j.ev!==lastEv){const r=j.res[j.res.length-1];
  if(j.evTxt=='PERD'){if(tab=='juego'&&mine)ov('sin','Piedra no detectada','La apuesta se anuló: vuelve a apostar y suelta la piedra al centro de la cinta');$('tvMsg').textContent='Piedra no detectada: apuesta anulada'}
  else if(j.evTxt=='SIN'){if(tab=='juego'&&mine)ov('sin','Piedra sin apuesta','Primero apuesta, después suelta la piedra');$('tvMsg').textContent='Piedra sin apuesta (no cuenta)'}
  else if(r){const okk=r[0]==r[1];$('tvMsg').innerHTML=okk?`✅ ¡${j.nom} acertó! era ${NM[r[1]]}`:`❌ La máquina gana: era ${NM[r[1]]}`;
   if(tab=='juego'&&mine){ov(okk?'ok':'no',okk?'¡ACERTASTE!':'¡LA MÁQUINA GANA!',`Tú: ${NM[r[0]]} · Escáner XRT: ${NM[r[1]]}`);beep(okk)}else if(tab=='ranking')beep(okk)}}
 lastEv=j.ev;
 // celular
 if(!mine){if(TOK){TOK='';sessionStorage.removeItem('tok')}$('jIni').style.display='';$('jPlay').style.display='none';
  const occ=j.activo&&!j.fin;$('jOcc').style.display=occ?'':'none';if(occ)$('jOcc').textContent=`Juego en curso: ${j.nom} (${j.n}/${j.ronda}). Espera tu turno.`;$('fj').querySelector('button').disabled=occ;return}
 $('jIni').style.display='none';$('jPlay').style.display='';$('jNom').textContent=j.nom;$('jPts').textContent=j.pts;slots($('jSl'),j,1);
 const espera=j.pend>0,fin=j.fin;$('apM').disabled=$('apG').disabled=espera||fin;$('jWarn').style.display=!j.marcha&&!fin?'':'none';
 $('apX').style.display=espera&&!fin?'':'none';
 $('jMsg').textContent=fin?'':espera?'👉 Apuesta registrada: suelta la piedra en la cinta (tienes 20 s)':`Piedra ${j.n+1} de ${j.ronda}: sácala de la bolsa sin mirar y apuesta`;
 $('jEnd').style.display=fin?'':'none';if(fin){$('jEndT').textContent=`${j.pts} / ${j.ronda}`;$('jEndS').textContent=j.lugar?`¡Entraste al ranking en el puesto #${j.lugar}! (${j.seg} s)`:`Tiempo: ${j.seg} s · ¡Gracias por jugar!`}}
$('fj').onsubmit=async e=>{e.preventDefault();const fd=new FormData(e.target);if(fd.get('w')&&!fd.get('ok')){$('fjm').textContent='Para el sorteo marca la casilla de autorización (o deja el WhatsApp vacío).';return}
 try{AC=AC||new (window.AudioContext||window.webkitAudioContext)()}catch(x){}
 const r=await fetch('/juego/inicio',{method:'POST',body:new URLSearchParams(fd)});if(r.ok){TOK=await r.text();sessionStorage.setItem('tok',TOK);$('fjm').textContent='';e.target.reset()}
 else $('fjm').textContent=r.status==409?'Hay un juego en curso, espera tu turno.':'Escribe tu nombre (mínimo 2 letras).'};
function apostar(p){fetch('/juego/apuesta',{method:'POST',body:new URLSearchParams({t:TOK,p})})}
$('apX').onclick=()=>fetch('/juego/anular',{method:'POST',body:new URLSearchParams({t:TOK})});
$('apM').onclick=()=>apostar('M');$('apG').onclick=()=>apostar('G');
function jSalir(){fetch('/juego/fin',{method:'POST',body:new URLSearchParams({t:TOK})});TOK='';sessionStorage.removeItem('tok')}
function tvAdmin(){const k=prompt('Clave de administrador (CLAVE_LEADS):');if(!k)return;const a=prompt('Escribe 1 para terminar el juego actual, 2 para borrar el ranking:');
 if(a=='1')fetch('/juego/fin',{method:'POST',body:new URLSearchParams({k})});if(a=='2'&&confirm('¿Borrar todo el ranking?'))fetch('/juego/reset',{method:'POST',body:new URLSearchParams({k})})}
$('fl').onsubmit=async e=>{e.preventDefault();const fd=new URLSearchParams(new FormData(e.target));try{const r=await fetch('/lead',{method:'POST',body:fd});
 $('flm').textContent=r.ok?'¡Gracias! Te contactaremos pronto.':'Revisa tu nombre, celular y la casilla de autorización.';if(r.ok)e.target.reset()}catch(x){$('flm').textContent='No se pudo enviar. ¿Sigues conectado a CT03-HMI?'}};
$('bTest').onclick=()=>post('/test');$('bDr').onclick=()=>post('/diagreset');
</script></body></html>
)rawliteral";
