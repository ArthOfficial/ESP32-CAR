#pragma once
#include <pgmspace.h>
const char DASHBOARD[] PROGMEM = R"ROVERHTML(
<!doctype html>
<html lang="en" data-theme="dark">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#090b0e">
<title>TRAIL / 32 — Rover control</title>
<style>
:root{--paper:#eeeee7;--ink:#222820;--muted:#70766b;--line:#d3d6c9;--lime:#d7f977;--green:#3e6b43;--red:#ad3d27;--orange:#e17d3f;--white:#fafbf5;--mono:'Cascadia Code','SFMono-Regular',Consolas,monospace;--sans:'Bahnschrift','Aptos','Trebuchet MS',sans-serif}
*{box-sizing:border-box}body{margin:0;background:var(--paper);color:var(--ink);font-family:var(--sans);overscroll-behavior:none}button,input,select{font:inherit}button{cursor:pointer;color:inherit}button:disabled{cursor:not-allowed;opacity:.4}button:focus-visible,input:focus-visible,a:focus-visible{outline:3px solid #527738;outline-offset:3px}button{touch-action:manipulation;-webkit-tap-highlight-color:transparent}button,input{border:1px solid var(--line)}button{background:var(--white);border-radius:7px}button:hover:not(:disabled){border-color:#788668}button:active:not(:disabled){transform:translateY(1px)}input{background:var(--white);border-radius:5px;padding:10px;width:100%;color:var(--ink)}input[type=checkbox]{width:auto;accent-color:var(--green)}input[type=range]{padding:0;accent-color:var(--ink)}[hidden]{display:none!important}.mono{font-family:var(--mono)}.eyebrow{font:11px var(--mono);letter-spacing:.12em;text-transform:uppercase}.dim{color:var(--muted)}.dot{display:inline-block;width:7px;height:7px;border-radius:50%;background:#92958c;margin-right:7px}.dot.good{background:#528244;box-shadow:0 0 0 3px #52824415}.dot.bad{background:var(--red)}
.app{max-width:1600px;margin:auto;min-height:100svh;display:flex;flex-direction:column;padding:0 max(24px,env(safe-area-inset-right)) 0 max(24px,env(safe-area-inset-left))}.topbar{height:82px;display:flex;align-items:center;gap:26px;border-bottom:1px solid var(--line);flex-shrink:0}.brand{display:flex;align-items:center;gap:11px;white-space:nowrap}.brand-mark{height:35px;width:35px;border:2px solid var(--ink);border-radius:50%;display:grid;place-items:center;transform:rotate(-20deg);font:700 26px var(--sans)}.wordmark{font-size:24px;font-weight:700;letter-spacing:-1px}.wordmark em{font-style:normal;font-weight:400;color:#899079}.brand small{display:block;font:9px var(--mono);letter-spacing:.15em;margin-top:2px}.telemetry-strip{display:flex;align-items:center;gap:20px;margin-left:auto;font:11px var(--mono)}.top-stat{display:flex;flex-direction:column;gap:5px}.top-stat span:first-child{font-size:9px;color:var(--muted);letter-spacing:.08em}.connection{border:1px solid var(--line);padding:9px 11px;border-radius:30px;white-space:nowrap;font:10px var(--mono)}.icon-button{min-width:44px;height:44px;font-size:21px}.menu-button{display:flex;gap:12px;align-items:center;padding:0 14px;font-size:14px}.menu-button b{font-size:20px;font-weight:400}
.heading{display:flex;align-items:flex-end;justify-content:space-between;padding:30px 0 25px;gap:16px}.heading h1{margin:8px 0 0;font-size:clamp(26px,3.3vw,47px);font-weight:500;letter-spacing:-1.8px;line-height:1.05}.heading h1 span{color:#969d8c}.heading .description{max-width:300px;font-size:12px;line-height:1.6;color:var(--muted);margin:0}.modebar{display:flex;border:1px solid var(--line);border-radius:9px;padding:5px;gap:4px;background:#e5e7dd}.mode{flex:1;border:0;background:transparent;min-height:48px;font-size:12px;text-align:left;padding:9px 15px;display:flex;gap:12px;align-items:center}.mode .number{font:10px var(--mono);color:var(--muted)}.mode[aria-pressed=true]{background:var(--ink);color:var(--lime);box-shadow:0 2px 3px #22282015}.mode[aria-pressed=true] .number{color:#a8b88b}.mode small{display:block;font-size:9px;margin-top:3px;opacity:.65}.cockpit{display:grid;grid-template-columns:minmax(160px,1fr) minmax(280px,2.8fr) minmax(160px,1fr);gap:22px;flex:1;align-items:stretch;padding:24px 0}.pad{display:flex;flex-direction:column;gap:10px;min-width:0}.pad-label{display:flex;align-items:center;justify-content:space-between;font:10px var(--mono);letter-spacing:.09em;color:var(--muted);margin:1px 0 7px}.pad-label b{font-weight:400;border:1px solid var(--line);padding:4px 6px;border-radius:3px;font-size:9px;letter-spacing:0}.drive{touch-action:none;user-select:none;-webkit-user-select:none;min-height:90px;flex:1;position:relative;background:#f7f8f1;display:flex;flex-direction:column;justify-content:center;align-items:center;gap:8px;border:1px solid #c9cebd;border-radius:12px;box-shadow:0 4px 0 #d9ddcf;transition:background .08s,box-shadow .08s}.drive .arrow{font:400 57px var(--sans);line-height:1}.drive .button-label{font-size:11px;letter-spacing:.05em}.drive kbd{position:absolute;right:12px;top:10px;font:9px var(--mono);color:#939b86}.drive.pressed{background:var(--lime);box-shadow:0 1px 0 #a9b792;transform:translateY(3px);border-color:#809463}.pad-foot{font:10px var(--mono);line-height:1.6;color:var(--muted);padding:9px 2px 0}.center{border:1px solid var(--line);border-radius:12px;overflow:hidden;display:flex;flex-direction:column;background:#e9ece1;min-width:0}.sensor-head{padding:14px 18px;display:flex;justify-content:space-between;align-items:center;border-bottom:1px solid var(--line);gap:8px}.sensor-title{font:10px var(--mono);letter-spacing:.06em}.sensor-tag{font:9px var(--mono);border:1px solid #bcc6ab;padding:5px 7px;border-radius:3px;white-space:nowrap}.sensor-plot{position:relative;flex:1;min-height:190px;display:flex;justify-content:center;background-image:radial-gradient(#b9c3ae 0.6px,transparent 0.6px);background-size:18px 18px}.sensor-plot svg{width:100%;height:100%;min-height:215px;max-height:330px;display:block}.distance-readout{position:absolute;left:18px;top:17px}.distance-readout strong{font:500 39px var(--sans);letter-spacing:-2px}.distance-readout strong small{font:12px var(--mono);letter-spacing:0;margin-left:4px}.distance-readout .eyebrow{display:block;font-size:8px;margin-top:3px}.plot-note{position:absolute;bottom:10px;left:18px;font:8px var(--mono);color:#7c8671;line-height:1.5}.car-body{fill:#e4eadb;stroke:#475440;stroke-width:1.5}.tyre{fill:#3d4935}.car-moving .tyre{fill:#70873c}.sensor-on{fill:#6f9844}.sensor-off{fill:#9a9e92}.readout-right{position:absolute;right:14px;bottom:12px;text-align:right;font:9px var(--mono);line-height:1.8}.drift-row{display:grid;grid-template-columns:1fr 1fr;gap:8px;padding:11px 14px;background:#f2f4eb;border-top:1px solid var(--line)}.drift{min-height:42px;border-radius:6px;box-shadow:none;flex-direction:row;font:10px var(--mono);gap:10px}.drift .arrow{font-size:24px}.drift.pressed{transform:none;box-shadow:none}.drivebar{display:flex;align-items:center;gap:18px;border:1px solid var(--line);border-radius:10px;padding:15px 18px;background:#f7f8f2;margin:0 0 18px}.speed-control{width:210px;display:grid;grid-template-columns:1fr auto;gap:8px;font:10px var(--mono)}.speed-control input{grid-column:1/-1;height:15px}.run-status{min-width:0;flex:1;padding-left:18px;border-left:1px solid var(--line)}.run-status strong{display:block;font:11px var(--mono);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.run-status small{display:block;font-size:10px;color:var(--muted);margin-top:5px}.arm{padding:14px 20px;background:var(--lime);border-color:#bdcd91;font-weight:600;white-space:nowrap;font-size:12px}.estop{padding:14px 24px;background:var(--ink);color:#f6b69b;border-color:var(--ink);font:700 12px var(--mono);white-space:nowrap;min-height:44px}.estop:hover:not(:disabled){background:#9e3825;color:white}.footer{display:flex;justify-content:space-between;align-items:center;gap:10px;border-top:1px solid var(--line);padding:15px 0 18px;font:9px var(--mono);color:var(--muted)}.warning{color:var(--red);max-width:65%;line-height:1.5}.footer button{font:9px var(--mono);padding:6px 10px;background:transparent}.toast{position:fixed;bottom:22px;left:50%;transform:translateX(-50%);z-index:20;background:var(--ink);color:var(--white);border-radius:8px;padding:13px 20px;max-width:min(90vw,520px);font-size:13px;box-shadow:0 7px 30px #0003}.toast.error{background:var(--red)}
dialog{position:fixed;inset:0 0 0 auto;margin:0;height:100dvh;max-height:100dvh;width:min(440px,100vw);max-width:100vw;border:0;border-left:1px solid #484e41;padding:0;background:#232a21;color:#ecf0e4;box-shadow:-15px 0 60px #0003}dialog[open]{animation:drawer-in .2s ease-out}dialog::backdrop{background:#151c1680;backdrop-filter:blur(3px)}@keyframes drawer-in{from{transform:translateX(100%)}to{transform:translateX(0)}}.drawer-head{position:sticky;top:0;z-index:2;background:#232a21;display:flex;align-items:center;justify-content:space-between;padding:23px 22px;border-bottom:1px solid #46503e}.drawer-head h2{font-size:23px;font-weight:500;margin:5px 0 0;letter-spacing:-.5px}.drawer-head button{background:#313c2b;border-color:#566249;color:#ecf0e4}.drawer-content{padding:0 22px 30px}.drawer-content section{padding:23px 0;border-bottom:1px solid #46503e}.drawer-content h3{font:11px var(--mono);letter-spacing:.1em;color:#d7f977;margin:0 0 17px}.drawer-content p{font-size:11px;line-height:1.6;color:#a5b19a}.drawer-content button{padding:11px;font-size:11px;background:#35412d;border-color:#59674d;color:#edf3e5}.drawer-content .primary{background:var(--lime);border-color:var(--lime);color:var(--ink)}.drawer-content .danger{color:#ffb49a}.button-grid{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:12px 0}.button-grid .wide{grid-column:1/-1}.drawer-content dl{display:grid;grid-template-columns:1fr auto;gap:10px;margin:0;font:10px var(--mono)}.drawer-content dt{color:#a5b19a}.drawer-content dd{margin:0;text-align:right;overflow-wrap:anywhere;max-width:235px}.drawer-content label{display:flex;flex-direction:column;gap:6px;font-size:10px;color:#b5c0aa}.drawer-content input{background:#1c2319;border-color:#4b5940;color:#eef3e5;min-width:0;font:12px var(--mono)}.form-grid{display:grid;grid-template-columns:1fr 1fr;gap:12px}.form-grid .wide{grid-column:1/-1}.drawer-content .check{flex-direction:row;align-items:center}.drawer-content details{margin-top:16px;font-size:11px}.drawer-content summary{cursor:pointer;padding:8px 0;color:#bcccaa}.drawer-content details .form-grid{margin-top:10px}.drawer-content .estop{width:100%;margin-top:20px;background:#833b27;border-color:#833b27;color:#ffe0d3}#settingsHint{color:#d7f977}.portrait-hint{display:none}
@media(min-width:1200px){.app{padding-left:55px;padding-right:55px}.cockpit{gap:30px}.pad .drive{min-height:125px}.heading{padding-top:38px;padding-bottom:30px}}
@media(max-width:700px) and (orientation:portrait){.app{padding:0 16px}.topbar{height:68px;gap:10px}.wordmark{font-size:20px}.brand-mark{width:29px;height:29px;font-size:21px}.brand small{font-size:7px}.telemetry-strip{gap:9px}.top-stat{display:none}.connection{font-size:8px;padding:7px}.menu-button{font-size:0;padding:0;width:40px;min-width:40px;justify-content:center}.heading{padding:22px 0 18px}.heading h1{font-size:35px}.heading .description{display:none}.portrait-hint{display:block;font:8px var(--mono);max-width:102px;text-align:right;color:var(--muted);line-height:1.7}.modebar{display:grid;grid-template-columns:1fr 1fr;gap:3px}.mode{min-height:43px;padding:7px 9px;font-size:10px;gap:7px}.mode small{font-size:8px}.cockpit{grid-template-columns:1fr 1fr;gap:16px 14px;padding:16px 0}.center{grid-column:1/-1;grid-row:1}.sensor-head{padding:11px 14px}.sensor-plot{min-height:180px;height:200px}.sensor-plot svg{min-height:0;max-height:none}.distance-readout{top:12px;left:14px}.distance-readout strong{font-size:33px}.pad{display:grid;grid-template-columns:1fr 1fr;gap:8px}.pad-label{grid-column:1/-1;margin:0 0 2px}.pad-label b{display:none}.pad .drive{min-height:96px;gap:8px;box-shadow:0 3px 0 #d9ddcf}.drive .arrow{font-size:37px}.drive .button-label{font-size:8px}.drive kbd,.pad-foot{display:none}.drift-row{padding:9px}.drift{min-height:37px}.drift .arrow{font-size:23px}.drivebar{padding:12px;gap:10px;flex-wrap:wrap;margin-bottom:14px}.speed-control{width:calc(50% - 10px)}.run-status{width:50%;padding-left:10px}.run-status strong{font-size:8px}.run-status small{font-size:8px}.arm,.estop{flex:1;padding:13px 8px}.footer{font-size:8px;align-items:flex-start;padding-top:12px}.footer .foot-note{display:none}.warning{max-width:70%}}
@media(orientation:landscape) and (max-height:600px){.app{height:100svh;min-height:0;padding:0 max(16px,env(safe-area-inset-right)) 0 max(16px,env(safe-area-inset-left))}.topbar{height:47px;gap:15px}.brand-mark{height:25px;width:25px;font-size:18px}.wordmark{font-size:19px}.brand small{display:none}.telemetry-strip{gap:14px;font-size:9px}.top-stat{gap:2px}.top-stat span:first-child{font-size:7px}.connection{padding:6px 9px;font-size:8px}.icon-button{height:33px;min-width:35px}.menu-button{font-size:11px;padding:0 10px}.heading{display:none}.modebar{margin-top:8px;padding:3px;min-height:34px;flex-shrink:0}.mode{min-height:27px;padding:5px 9px;font-size:9px;gap:7px}.mode small{display:none}.mode .number{font-size:8px}.cockpit{min-height:0;grid-template-columns:minmax(110px,1fr) minmax(220px,3fr) minmax(110px,1fr);padding:9px 0;gap:14px}.pad{gap:7px}.pad-label{font-size:8px;margin:0;line-height:1}.pad-label b{display:none}.pad .drive{min-height:0;border-radius:8px;gap:3px;box-shadow:0 2px 0 #d9ddcf}.drive .arrow{font-size:34px}.drive .button-label{font-size:8px}.drive kbd{font-size:7px;right:7px;top:6px}.pad-foot{display:none}.sensor-head{padding:6px 10px}.sensor-title{font-size:8px}.sensor-tag{font-size:7px;padding:3px 5px}.sensor-plot{min-height:0;overflow:hidden}.sensor-plot svg{min-height:0;height:100%;position:absolute}.distance-readout{top:7px;left:10px}.distance-readout strong{font-size:28px}.distance-readout strong small{font-size:9px}.distance-readout .eyebrow{font-size:6px}.plot-note{font-size:6px;left:9px;bottom:5px}.readout-right{font-size:7px;right:8px;bottom:5px}.drift-row{padding:5px 8px;gap:6px}.drift{min-height:27px;font-size:8px}.drift .arrow{font-size:19px}.drivebar{padding:7px 10px;gap:12px;margin:0 0 6px;min-height:44px;flex-shrink:0}.speed-control{width:150px;gap:4px;font-size:8px}.speed-control input{height:10px}.run-status{padding-left:12px}.run-status strong{font-size:8px}.run-status small{font-size:7px;margin-top:3px}.arm,.estop{padding:8px 13px;font-size:9px;min-height:31px}.footer{padding:5px 0 7px;font-size:7px;flex-shrink:0}.footer button{padding:2px 7px;font-size:7px}.footer .foot-note{display:none}.warning{white-space:nowrap;overflow:hidden;text-overflow:ellipsis;line-height:1.3}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
@media(max-width:700px) and (orientation:portrait){.heading{display:none}.modebar{margin-top:13px}.center{height:235px}.sensor-plot{height:auto;min-height:0}.sensor-plot svg{position:absolute;height:100%}.drivebar{display:grid;grid-template-columns:1fr 1fr}.speed-control,.run-status{width:100%}.run-status{min-width:0}.arm,.estop{width:100%}.footer{padding-bottom:max(12px,env(safe-area-inset-bottom))}}
.drift-row{grid-template-columns:44px minmax(0,1fr) minmax(0,1fr) 44px;align-items:stretch}.drift-row .drift{min-width:0;gap:6px}.profile-link{display:grid;place-items:center;width:44px;height:44px;border:1px solid #ffffff24;border-radius:8px;color:#fff;text-decoration:none;touch-action:manipulation;-webkit-tap-highlight-color:transparent;transition:filter .15s,transform .15s}.profile-link.github{background:#5865f2}.profile-link.website{background:#e5484d}.profile-link svg{display:block;width:22px;height:22px}.profile-link:hover{filter:brightness(1.12)}.profile-link:active{transform:translateY(1px)}.profile-link:focus-visible{outline-color:var(--ink);outline-offset:2px}
</style>
<style>
:root{--paper:#f1f2f3;--ink:#181c21;--muted:#626b77;--line:#d4d9df;--white:#fff;--mono:'Cascadia Code','SFMono-Regular',Consolas,monospace}
html[data-theme=dark]{color-scheme:dark;--paper:#090b0e;--ink:#edf1f6;--muted:#9ba5b2;--line:#2b333d;--white:#13181e;--red:#ff927c;--green:#a6d969}
html[data-theme=light]{color-scheme:light}.form-help{font-size:10px;line-height:1.55;color:#b6c3aa;font-weight:400}.check{flex-wrap:wrap}.check .form-help{flex-basis:100%}.test-measure{margin-top:18px;align-items:center}.test-measure strong{display:block;font:26px var(--mono);margin-top:12px;color:var(--lime)}.export-label{margin-top:13px}.export-label textarea{width:100%;resize:vertical;padding:10px;border:1px solid #4b5940;border-radius:6px;background:#151b12;color:#edf3e5;font:11px/1.6 var(--mono)}.drawer-content p b{color:#e4edda}#theme{flex-shrink:0;font-size:19px}.warning.healthy{color:var(--green)}.mode[aria-pressed=true]{background:#20262d;color:var(--lime)}.arm{color:#171e0e}.estop{background:#282f38;color:#ffc0ad;border-color:#424b57}.toast{background:#27313b;color:#fff}
[data-theme=dark] .modebar{background:#10151b}[data-theme=dark] .drive{background:#141a21;border-color:#343f4c;box-shadow:0 3px 0 #07090d}[data-theme=dark] .drive.pressed{background:var(--lime);color:#151d0b;border-color:#bde857}[data-theme=dark] .center{background:#10171d}[data-theme=dark] .sensor-plot{background-image:radial-gradient(#2c383e .7px,transparent .7px)}[data-theme=dark] .drift-row{background:#11171e}[data-theme=dark] .drivebar{background:#11171e}[data-theme=dark] .brand-mark{border-color:#d8e1eb}[data-theme=dark] .wordmark em,[data-theme=dark] .heading h1 span{color:#8795a4}[data-theme=dark] .sensor-tag{border-color:#41503e;color:#bfda9f}[data-theme=dark] .car-body{fill:#293a36;stroke:#a9c3b3}[data-theme=dark] .tyre{fill:#a6b3af}[data-theme=dark] .car-moving .tyre{fill:var(--lime)}[data-theme=dark] #scene g[fill=none]{stroke:#39483f}[data-theme=dark] #scene text{fill:#b0bdae}[data-theme=dark] .plot-note{color:#a0ada0}[data-theme=dark] .drift{box-shadow:none}[data-theme=dark] .form-help{color:#b6c3aa}
@media(max-width:700px) and (orientation:portrait){.topbar{gap:8px}.brand{gap:7px}.wordmark{font-size:18px}.brand small{font-size:6px}.connection{margin-left:auto;padding:6px;font-size:7px}.telemetry-strip{display:none}#theme{min-width:32px;width:32px;height:36px}.menu-button{min-width:34px;width:34px}.brand-mark{width:25px;height:25px;font-size:18px}}
@media(orientation:landscape) and (max-width:740px){.topbar{gap:10px}.telemetry-strip{gap:10px}.top-stat:last-child{display:none}}
</style>
<style>
dialog{width:min(520px,100vw)}.form-help{font-size:11px}.drawer-content label{font-size:11px}.drawer-content p{font-size:12px}.drawer-content dl{font-size:11px}
[data-theme=dark] dialog,[data-theme=dark] .drawer-head{background:#11171e;color:#e7eef6;border-color:#344150}[data-theme=dark] .drawer-content section{border-color:#344150}[data-theme=dark] .drawer-content input,[data-theme=dark] .export-label textarea{background:#090e14;border-color:#3a495a;color:#edf3fa}[data-theme=dark] .drawer-content button,[data-theme=dark] .drawer-head button{background:#202b37;border-color:#405064;color:#edf3fa}[data-theme=dark] .drawer-content .primary{background:var(--lime);color:#152006;border-color:var(--lime)}[data-theme=dark] .drawer-content .danger{color:#ffb69e}[data-theme=dark] .drawer-content .estop{background:#733224;color:#fff}[data-theme=dark] .drawer-content p,[data-theme=dark] .drawer-content dt,[data-theme=dark] .form-help{color:#b0bfce}
[data-theme=light] dialog,[data-theme=light] .drawer-head{background:#f8fafb;color:#202932;border-color:#d2d9df}[data-theme=light] .drawer-content section{border-color:#d2d9df}[data-theme=light] .drawer-content input,[data-theme=light] .export-label textarea{background:white;border-color:#b9c4ce;color:#182633}[data-theme=light] .drawer-content button,[data-theme=light] .drawer-head button{background:#e6ebef;border-color:#c2ccd4;color:#22303c}[data-theme=light] .drawer-content .primary{background:#d7f977;color:#1c290f;border-color:#acc75e}[data-theme=light] .drawer-content .danger{color:#9b3728}[data-theme=light] .drawer-content .estop{background:#833b27;color:white}[data-theme=light] .drawer-content label,[data-theme=light] .drawer-content p,[data-theme=light] .drawer-content dt,[data-theme=light] .form-help,[data-theme=light] .drawer-content summary{color:#51606b}[data-theme=light] .drawer-content h3,[data-theme=light] #settingsHint,[data-theme=light] .test-measure strong{color:#385b25}[data-theme=light] .drawer-content p b{color:#263c1e}
</style>
</head>
<body>
<div class="app">
  <header class="topbar">
    <div class="brand"><div class="brand-mark" aria-hidden="true">↟</div><div><div class="wordmark">TRAIL <em>/ 32</em></div><small>ESP32 FIELD CONTROLLER</small></div></div>
    <div class="telemetry-strip" aria-label="Vehicle telemetry">
      <div class="top-stat"><span>FRONT LIDAR</span><span id="topLidar">— cm</span></div>
      <div class="top-stat"><span>GPS SATELLITES</span><span id="topGps">— / NO FIX</span></div>
      <div class="top-stat"><span>GROUND SPEED</span><span id="topSpeed">— km/h</span></div>
    </div>
    <div class="connection" id="connection"><i class="dot"></i>OFFLINE</div>
    <button class="icon-button" id="theme" aria-label="Switch to light theme" title="Switch dark / light theme">☀</button>
    <button class="icon-button menu-button" id="menu" aria-label="Open settings and telemetry" aria-haspopup="dialog" aria-controls="drawer">Console <b aria-hidden="true">☰</b></button>
  </header>
  <div class="heading"><div><div class="eyebrow dim">01 / DRIVE STATION</div><h1>Small rover.<br>Open <span>possibilities.</span></h1></div><p class="description">Your terrain. Your direction.<br>Hold to move. Release to stop.<br>One front sensor. A clear view ahead.</p><span class="portrait-hint">↻ ROTATE PHONE<br>FOR TWO-THUMB<br>LANDSCAPE CONTROL</span></div>
  <nav class="modebar" aria-label="Driving mode">
    <button class="mode" data-mode="0" aria-pressed="false"><span class="number">00</span><span>Manual<small>You have full control</small></span></button>
    <button class="mode" data-mode="1" aria-pressed="true"><span class="number">01</span><span>Manual + LiDAR<small>Forward obstacle protection</small></span></button>
    <button class="mode" data-mode="2" aria-pressed="false"><span class="number">02</span><span>Full auto<small>Find the next opening</small></span></button>
    <button class="mode" data-mode="3" aria-pressed="false"><span class="number">03</span><span>Auto + override<small>Take over with a touch</small></span></button>
  </nav>
  <main class="cockpit">
    <section class="pad throttle" aria-label="Forward and reverse controls">
      <div class="pad-label">THROTTLE <b>HOLD TO DRIVE</b></div>
      <button class="drive" data-control="forward" disabled aria-label="Hold to drive forward"><kbd>W</kbd><span class="arrow" aria-hidden="true">↑</span><span class="button-label">FORWARD</span></button>
      <button class="drive" data-control="reverse" disabled aria-label="Hold to reverse"><kbd>S</kbd><span class="arrow" aria-hidden="true">↓</span><span class="button-label">REVERSE</span></button>
      <div class="pad-foot">01 / POWER<br>Pair with steering to curve.</div>
    </section>
    <section class="center" aria-label="Front LiDAR obstacle view">
      <div class="sensor-head"><span class="sensor-title"><i class="dot" id="lidarDot"></i>LIVE FRONT RANGE</span><span class="sensor-tag" id="sensorTag">SENSOR OFFLINE</span></div>
      <div class="sensor-plot">
        <div class="distance-readout"><strong><span id="distance">—</span><small>cm</small></strong><span class="eyebrow dim">FRONT CLEARANCE</span></div>
        <svg id="scene" viewBox="0 0 500 330" role="img" aria-label="Top view of car with one forward LiDAR beam; side and rear areas are unmeasured">
          <g fill="none" stroke="#c3cbb7" stroke-width="1"><path d="M91 199a159 159 0 0 1 318 0" stroke-dasharray="3 6"/><path d="M144 199a106 106 0 0 1 212 0"/><path d="M197 199a53 53 0 0 1 106 0"/><path d="M250 35V192" stroke-dasharray="3 5"/></g>
          <g fill="#87937c" font-family="monospace" font-size="8"><text x="94" y="195">3 m</text><text x="147" y="195">2 m</text><text x="199" y="195">1 m</text><text x="239" y="24">FRONT</text></g>
          <path id="beam" d="M250 199L247 40H253Z" fill="#b8d77b" opacity="0"/>
          <line id="beamLine" opacity="0" x1="250" y1="199" x2="250" y2="45" stroke="#6c923e" stroke-width="2"/>
          <g id="obstacle" hidden><rect x="228" y="-4" width="44" height="8" rx="3" fill="#dc8147"/><circle cx="250" cy="0" r="3" fill="#bd6632"/><text id="returnLabel" x="281" y="3" font-family="monospace" font-size="8" fill="#956440">RETURN</text></g>
          <g id="carDrawing"><rect class="tyre" x="215" y="204" width="10" height="26" rx="3"/><rect class="tyre" x="275" y="204" width="10" height="26" rx="3"/><rect class="tyre" x="215" y="258" width="10" height="26" rx="3"/><rect class="tyre" x="275" y="258" width="10" height="26" rx="3"/><rect class="car-body" x="226" y="194" width="48" height="101" rx="14"/><path d="M231 231Q250 223 269 231L266 250H234Z" fill="#69785c"/><path d="M234 255H266L269 273Q250 278 231 273Z" fill="#c0ccb1" stroke="#9daa8d"/><path d="M234 207H266M234 283H266" stroke="#a9b89a"/><circle id="lidarLight" class="sensor-off" cx="250" cy="199" r="4"/><path d="M242 216L250 209L258 216" fill="none" stroke="#61734c" stroke-width="1.5"/></g>
        </svg>
        <div class="plot-note">0–3 m FRONT SCALE<br>SIDES + REAR UNMEASURED</div>
        <div class="readout-right"><span id="motorReadout">PWM — / —</span><br><span id="plotMode">MANUAL + LIDAR</span></div>
      </div>
      <div class="drift-row">
        <a class="profile-link github" href="https://github.com/ArthOfficial" target="_blank" rel="noopener noreferrer" aria-label="ArthOfficial on GitHub (opens in a new tab)" title="GitHub · ArthOfficial"><svg viewBox="0 0 24 24" fill="currentColor" aria-hidden="true"><path d="M12 .75a11.25 11.25 0 0 0-3.56 21.92c.56.1.77-.24.77-.54v-2.09c-3.13.68-3.79-1.33-3.79-1.33-.51-1.3-1.25-1.64-1.25-1.64-1.02-.7.08-.69.08-.69 1.13.08 1.73 1.16 1.73 1.16 1 1.72 2.63 1.22 3.27.93.1-.73.39-1.22.71-1.5-2.5-.29-5.13-1.25-5.13-5.56 0-1.23.44-2.23 1.16-3.01-.12-.29-.5-1.43.11-2.98 0 0 .94-.3 3.1 1.15a10.8 10.8 0 0 1 5.64 0c2.15-1.46 3.09-1.15 3.09-1.15.62 1.55.24 2.69.12 2.98.72.78 1.16 1.78 1.16 3.01 0 4.32-2.64 5.27-5.15 5.55.4.35.76 1.03.76 2.08v3.09c0 .3.2.65.77.54A11.25 11.25 0 0 0 12 .75Z"/></svg></a>
        <button class="drive drift" data-control="driftLeft" disabled aria-label="Hold for tight forward left turn"><span class="arrow" aria-hidden="true">↶</span>DRIFT LEFT</button>
        <button class="drive drift" data-control="driftRight" disabled aria-label="Hold for tight forward right turn">DRIFT RIGHT<span class="arrow" aria-hidden="true">↷</span></button>
        <a class="profile-link website" href="https://arth-hub.vercel.app/" target="_blank" rel="noopener noreferrer" aria-label="Arth website (opens in a new tab)" title="Arth · Website"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c3 3 4 6 4 9s-1 6-4 9c-3-3-4-6-4-9s1-6 4-9ZM5 6.5c4 2 10 2 14 0M5 17.5c4-2 10-2 14 0"/></svg></a>
      </div>
    </section>
    <section class="pad steering" aria-label="Steering controls">
      <div class="pad-label">STEERING <b>DIFFERENTIAL DRIVE</b></div>
      <button class="drive" data-control="left" disabled aria-label="Hold to rotate or turn left"><kbd>A</kbd><span class="arrow" aria-hidden="true">←</span><span class="button-label">LEFT</span></button>
      <button class="drive" data-control="right" disabled aria-label="Hold to rotate or turn right"><kbd>D</kbd><span class="arrow" aria-hidden="true">→</span><span class="button-label">RIGHT</span></button>
      <div class="pad-foot">02 / DIRECTION<br>Steering alone rotates in place.</div>
    </section>
  </main>
  <div class="drivebar">
    <label class="speed-control" for="speed"><span>DRIVE POWER</span><output id="speedValue">—</output><input id="speed" type="range" min="60" max="255" value="150" aria-label="Manual drive power" disabled title="Manual motor PWM. Higher means faster movement, not a measured speed."></label>
    <div class="run-status"><strong id="runStatus" role="status">CONNECT TO YOUR ROVER</strong><small id="runHint">ESP32-Rover · 192.168.4.1</small></div>
    <button class="arm" id="arm">Take control</button>
    <button class="estop" id="stop" aria-label="Emergency stop and disarm">■ STOP</button>
  </div>
  <footer class="footer"><span class="warning" id="warning" role="status">○ Waiting for car connection</span><span class="foot-note">WASD / ARROWS TO DRIVE · SPACE TO STOP</span><button id="fullscreen" title="Request full screen; turn your phone for landscape">⛶ FULL SCREEN</button></footer>
</div>
<dialog id="drawer" aria-labelledby="drawerTitle">
  <div class="drawer-head"><div><span class="eyebrow dim">TRAIL / 32</span><h2 id="drawerTitle">Rover console</h2></div><button class="icon-button" id="closeMenu" aria-label="Close console">×</button></div>
  <div class="drawer-content">
    <section><h3>01 / GPS NAVIGATION</h3><dl><dt>Fix status</dt><dd id="gpsFix">—</dd><dt>Satellites / HDOP</dt><dd id="gpsQuality">—</dd><dt>Position</dt><dd id="gpsPosition">—</dd><dt>Speed / course</dt><dd id="gpsMotion">—</dd><dt>Fix age</dt><dd id="gpsAge">—</dd><dt>Home</dt><dd id="homeStatus">NOT SET</dd><dt>Home coordinates</dt><dd id="homePosition">—</dd><dt>Distance / bearing home</dt><dd id="homeDistance">—</dd></dl>
      <div class="button-grid"><button data-op="homeSet">⌖ Set home</button><button data-op="homeClear">Clear home</button><button data-op="returnHome" class="wide primary">↩ Return home</button></div>
      <form id="destinationForm"><div class="form-grid"><label>Destination latitude<input id="latitude" name="latitude" type="number" inputmode="decimal" step="any" min="-90" max="90" placeholder="Latitude (−90 to 90)" required></label><label>Destination longitude<input id="longitude" name="longitude" type="number" inputmode="decimal" step="any" min="-180" max="180" placeholder="Longitude (−180 to 180)" required></label></div><div class="button-grid"><button type="submit">Set destination</button><button type="button" data-op="navigate" class="primary">Start navigation</button></div></form>
      <dl><dt>Saved destination</dt><dd id="destinationPosition">—</dd><dt>Navigation target</dt><dd id="targetPosition">—</dd><dt>Distance / bearing target</dt><dd id="targetDistance">—</dd><dt>Navigation</dt><dd id="navState">IDLE</dd></dl>
      <div class="button-grid"><button data-op="cancelNav" class="wide danger">× Cancel navigation / stop</button></div>
      <p>GPS needs open sky. Heading comes from movement, so navigation may drive forward for up to 4 seconds to establish course. Use a clear outdoor area. Arrival is a 7 m zone by default.</p>
    </section>
    <section id="rotationSection"><h3>02 / ROTATION TEST</h3>
      <p>90° is the target, not a measured angle. Mark the starting direction on the floor. Each press runs one timed turn, then brakes and disarms. Test with space around the whole car; the front sensor cannot see its sides.</p>
      <label>Trial duration (100–5000 ms)<input id="testMs" type="number" min="100" max="5000" step="1" required aria-describedby="testHelp"></label>
      <p id="testHelp">Longer duration usually turns farther. Tests use the applied rotation power and motor trims. Start conservatively, then observe each turn.</p>
      <div class="button-grid"><button id="testLeft" disabled>↶ Test left ~90°</button><button id="testRight" disabled>Test right ~90° ↷</button><button id="testRepeat" disabled>Repeat last test once</button><button id="testStop" class="danger">■ STOP TEST</button></div>
      <dl><dt>Test status</dt><dd id="testStatus">NO TELEMETRY</dd><dt>Last commanded run</dt><dd id="testLast">—</dd><dt>Timed progress</dt><dd id="testProgress">—</dd><dt>Actual angle</dt><dd>MEASURE YOURSELF</dd><dt>Applied left / right 90°</dt><dd id="appliedTurn">—</dd></dl>
      <div class="form-grid test-measure"><label>Observed angle of that one turn (°)<input id="observedAngle" type="number" min="5" max="360" step="0.1" placeholder="Enter what you measured" aria-describedby="angleHelp"></label><div><span class="eyebrow">SUGGESTED 90° TIME</span><strong id="suggestedMs">—</strong></div></div>
      <p id="angleHelp">Use the angle of the last single test, not the total of several turns. Suggested time = test time × 90 ÷ observed angle. A completed test is required; power or trim changes require a new test.</p>
      <div class="button-grid"><button id="useTurn" class="wide primary" disabled>Apply suggestion to tested direction</button></div>
      <p>Applied left/right timings immediately determine the LiDAR <b>extra clearance turn</b> below. The main search still rotates until the sensor finds an opening; it does not assume that 90° is clear. Repeat tests on the driving surface and at your normal battery charge.</p>
    </section>
    <section><h3>03 / VEHICLE CALIBRATION</h3><p id="settingsHint">Stop and disarm before applying. Settings reset on restart.</p>
      <form id="settingsForm"><div class="form-grid">
        <label class="wide">Manual power (60–255)<input name="speed" type="number" min="60" max="255" required></label>
        <label>Auto power (60–180)<input name="autoSpeed" type="number" min="60" max="180" required></label><label>Rotation power (60–200)<input name="turnSpeed" type="number" min="60" max="200" required></label>
        <label>Manual stop (cm)<input name="stopCm" type="number" min="20" max="200" required></label><label>Manual resume (cm)<input name="resumeCm" type="number" min="21" max="300" required></label>
        <label>Auto obstacle (cm)<input name="obstacleCm" type="number" min="25" max="250" required></label><label>Opening distance (cm)<input name="openingCm" type="number" min="26" max="1000" required></label>
        <label>Verify clearance (cm)<input name="verifyCm" type="number" min="26" max="1000" required></label><label>Arrival radius (m)<input name="arrivalM" type="number" min="5" max="20" step="0.5" required></label>
      </div><details><summary>Motor trim &amp; search timing</summary><div class="form-grid">
        <label>Left motor trim (%)<input name="leftTrim" type="number" min="60" max="120" required></label><label>Right motor trim (%)<input name="rightTrim" type="number" min="60" max="120" required></label>
        <label class="check"><input name="invertLeft" type="checkbox">Invert left motor</label><label class="check"><input name="invertRight" type="checkbox">Invert right motor</label>
        <label>Good LiDAR samples<input name="goodSamples" type="number" min="3" max="30" required></label><label>Extra clearance turn (estimated °)<input name="extraDeg" type="number" min="0" max="90" required></label>
        <label>Left 90° duration (ms)<input name="left90Ms" type="number" min="100" max="5000" required></label><label>Right 90° duration (ms)<input name="right90Ms" type="number" min="100" max="5000" required></label>
        <label>Settling pause (ms)<input name="pauseMs" type="number" min="100" max="1000" required></label><label>Search timeout (ms)<input name="searchMs" type="number" min="1000" max="15000" required></label>
        <label class="wide">Minimum usable GPS course speed (km/h)<input name="courseMinKmh" type="number" min="1" max="5" step="0.1" required></label>
      </div></details><div class="button-grid"><button class="primary wide" type="submit" id="applySettings">Apply calibration</button></div></form>
      <p>Resume must exceed stop. Opening ≥ verify &gt; auto obstacle. All times and powers are settings, not measured motion.</p>
      <p id="extraTiming">Applied extra-turn durations: —</p>
      <button id="copyCalibration" disabled>Copy applied rotation settings for Arduino</button>
      <label class="export-label">Copyable code<textarea id="calibrationCode" rows="9" readonly aria-describedby="exportHelp"></textarea></label>
      <p id="exportHelp">Changes here last until restart. To make these rotation settings your startup defaults, paste this code in setup(), immediately before xTaskCreatePinnedToCore(...), and upload again.</p>
    </section>
    <section><h3>04 / SENSOR &amp; LINK DIAGNOSTICS</h3><dl>
      <dt>LiDAR validity</dt><dd id="lidarValidity">—</dd><dt>Distance / strength</dt><dd id="lidarSignal">—</dd><dt>Chip temperature</dt><dd id="lidarTemp">—</dd><dt>Frame age / bad checksums</dt><dd id="lidarFrames">—</dd>
      <dt>GPS UART characters</dt><dd id="gpsChars">—</dd><dt>Passed NMEA checksums</dt><dd id="gpsPassed">—</dd><dt>Failed NMEA checksums</dt><dd id="gpsFailed">—</dd><dt>GPS diagnostic</dt><dd id="gpsWarning">—</dd>
      <dt>Wi-Fi clients / dashboards</dt><dd id="wifiClients">—</dd><dt>Controller</dt><dd id="controller">—</dd><dt>Autonomous state</dt><dd id="autoState">—</dd><dt>Manual override</dt><dd id="overrideState">—</dd><dt>Uptime / free memory</dt><dd id="systemStats">—</dd>
    </dl><p>The LiDAR light represents fresh, valid sensor data. The sensor RX wire is disconnected, so the dashboard cannot switch the physical laser on or off. Byte counts alone do not mean a valid GPS fix.</p></section>
    <button class="estop" id="drawerStop">■ EMERGENCY STOP</button>
  </div>
</dialog>
<div class="toast" id="toast" role="status" hidden></div>
<script>
'use strict';
const $ = id => document.getElementById(id);
const modes = ['MANUAL', 'MANUAL + LIDAR', 'FULL AUTO', 'AUTO + OVERRIDE'];
let socket, token = 0, clientId = -1, seq = 0, serverTick = 0, lastReceived = 0, state = null;
let toastTimer, settingsDirty = false, localFault = true, reconnectTimer, testPending = false, seenTest = 0, hadTelemetry = false;
const touches = new Map(), keys = new Set();
const controlButtons = [...document.querySelectorAll('[data-control]')];
const keyMap = {KeyW:'forward',ArrowUp:'forward',KeyS:'reverse',ArrowDown:'reverse',KeyA:'left',ArrowLeft:'left',KeyD:'right',ArrowRight:'right',KeyQ:'driftLeft',KeyE:'driftRight'};
const text = (id, value) => { $(id).textContent = value; };
const fmt = (value, digits=1) => Number.isFinite(value) ? value.toFixed(digits) : '—';
const configHelp = {
  speed:'Manual forward/reverse PWM, 60–255. Increasing it gives more motor power; it is not a measured speed. It does not change autonomous cruise power.',
  autoSpeed:'Autonomous and GPS forward PWM. Higher values drive harder and need more stopping clearance; lower values may stall the motors.',
  turnSpeed:'PWM for in-place manual turns, rotation tests and LiDAR searching. Higher values usually rotate faster. Recalibrate both 90° durations after changing this.',
  stopCm:'Manual + LiDAR forward stop distance. Increasing it stops farther from objects. Reverse and in-place turns remain available.',
  resumeCm:'Forward becomes available again at this distance. Keep it above stop distance; a wider gap reduces repeated stop/start near a boundary.',
  obstacleCm:'Autonomous/GPS obstacle trigger. Increasing it starts avoidance earlier and leaves more braking room.',
  openingCm:'Minimum front distance that counts as a possible opening during rotation. Higher values demand more space and may take longer to find.',
  verifyCm:'Minimum front distance required after turning and settling. Higher values make the final clearance check stricter. Must exceed auto obstacle distance.',
  arrivalM:'GPS arrival zone in metres. Larger values stop farther from the target and tolerate more GPS error. This is not centimetre positioning.',
  leftTrim:'Scales the left motor PWM. Increase if the left side is weaker; decrease if stronger. Adjust in small steps, then recalibrate rotation.',
  rightTrim:'Scales the right motor PWM. Increase if the right side is weaker; decrease if stronger. Output is still capped at 255. Recalibrate rotation afterward.',
  invertLeft:'Reverses the left motor electrical direction. Enable only if the left wheel runs backward on a forward command. Test with wheels raised.',
  invertRight:'Reverses the right motor electrical direction. Enable only if the right wheel runs backward on a forward command. Test with wheels raised.',
  goodSamples:'Consecutive valid LiDAR frames needed for an opening and final verification. Increasing it rejects brief clear readings but adds delay.',
  extraDeg:'Estimated extra turn after finding an opening. Higher values turn farther into the opening. Time = this angle / 90 × the applied duration for that direction. Actual angle is unmeasured.',
  left90Ms:'Calibrated motor-on time for an approximate 90° left rotation at the applied power and trims. Longer time turns farther. The initial 600 ms is only a starting guess.',
  right90Ms:'Calibrated motor-on time for an approximate 90° right rotation. Separate from left because the chassis may turn differently. The initial 600 ms is only a starting guess.',
  pauseMs:'Minimum braking/settling pause before search and after the extra turn. Increasing it gives the car more time to settle but slows avoidance.',
  searchMs:'Maximum continuous search time before braking, waiting one second and retrying. Increase to search longer; it is a timeout, not a measured angle.',
  courseMinKmh:'Minimum GPS ground speed accepted for direction-of-travel control. Increasing it rejects low-speed course readings but makes acquisition harder. No usable course within four seconds stops navigation.'
};
for (const input of $('settingsForm').querySelectorAll('input[name]')) {
  const help = document.createElement('small'); help.className='form-help'; help.id='help-'+input.name;
  help.textContent=configHelp[input.name]; input.setAttribute('aria-describedby',help.id); input.parentElement.append(help);
}
function setTheme(theme) {
  document.documentElement.dataset.theme=theme;
  text('theme',theme==='dark'?'☀':'☾');
  $('theme').setAttribute('aria-label',`Switch to ${theme==='dark'?'light':'dark'} theme`);
  document.querySelector('meta[name=theme-color]').content=theme==='dark'?'#090b0e':'#f1f2f3';
  try { localStorage.setItem('rover-theme',theme); } catch {}
}
let savedTheme='dark'; try { if(localStorage.getItem('rover-theme')==='light') savedTheme='light'; } catch {}
setTheme(savedTheme);
$('theme').onclick=()=>setTheme(document.documentElement.dataset.theme==='dark'?'light':'dark');
function resetTelemetry() {
  for (const id of ['topLidar','topGps','topSpeed','distance','motorReadout','plotMode','gpsFix','gpsQuality','gpsPosition','gpsMotion','gpsAge','homeStatus','homePosition','homeDistance','destinationPosition','targetPosition','targetDistance','navState','lidarValidity','lidarSignal','lidarTemp','lidarFrames','gpsChars','gpsPassed','gpsFailed','gpsWarning','wifiClients','controller','autoState','overrideState','systemStats','testLast','testProgress','appliedTurn','suggestedMs','extraTiming','speedValue']) text(id,'—');
  text('sensorTag','NO LIVE DATA'); text('testStatus','NO CAR CONNECTION');
  text('settingsHint','No car connection. Connect to ESP32-Rover and open 192.168.4.1 for live settings.');
  $('lidarDot').className='dot'; $('lidarLight').setAttribute('class','sensor-off');
  $('beam').style.opacity=$('beamLine').style.opacity='0'; $('obstacle').style.display='none';
  $('carDrawing').classList.remove('car-moving');
  $('warning').classList.remove('healthy'); $('calibrationCode').value='';
  document.querySelectorAll('#settingsForm input,#testMs,#observedAngle').forEach(i=>i.disabled=true);
  document.querySelectorAll('[data-mode]').forEach(b=>{b.disabled=true;b.setAttribute('aria-pressed','false');});
  document.querySelectorAll('[data-control],[data-op],#arm,#speed,#testLeft,#testRight,#testRepeat,#useTurn,#copyCalibration,#applySettings,#destinationForm button').forEach(b=>b.disabled=true);
}
function suggestedTurn() {
  const t=state?.test, angle=+$('observedAngle').value;
  if(!t?.completed || !Number.isFinite(angle) || angle<5 || angle>360) return null;
  const ms=Math.round(t.duration*90/angle);
  return ms>=100 && ms<=5000 ? ms : null;
}
function updateRotation() {
  if(!state) return;
  const t=state.test,c=state.settings,own=mine();
  if(t.id!==seenTest){seenTest=t.id;testPending=false;$('observedAngle').value='';}
  if(t.running) testPending=false;
  if(!$('testMs').value) $('testMs').value=c.right90Ms;
  const busy=state.armed||testPending;
  $('testLeft').disabled=$('testRight').disabled=!own||busy||!state.lidar.valid;
  $('testRepeat').disabled=!own||busy||!state.lidar.valid||!t.id;
  $('testMs').disabled=!own||busy;
  $('observedAngle').disabled=!own||busy||!t.completed;
  text('testStatus',t.running?'RUNNING — ANGLE UNMEASURED':t.completed?'COMPLETE — ENTER OBSERVED ANGLE':t.id?'STOPPED / RETEST':'READY FOR ONE TIMED TURN');
  text('testLast',t.id?`${t.direction>0?'RIGHT':'LEFT'} · ${t.duration} ms · PWM ${t.power}`:'—');
  text('testProgress',t.id?`${t.elapsed} / ${t.duration} ms`:'—');
  text('testRepeat',t.id?`Repeat ${t.direction>0?'right':'left'} ${t.duration} ms once`:'Repeat last test once');
  text('appliedTurn',`${c.left90Ms} / ${c.right90Ms} ms`);
  const suggestion=suggestedTurn();
  text('suggestedMs',suggestion===null?'—':`${suggestion} ms`);
  $('useTurn').disabled=!own||busy||suggestion===null;
  text('useTurn',t.id?`Apply suggestion to ${t.direction>0?'right':'left'} 90° timing`:'Apply suggestion to tested direction');
  text('extraTiming',`Applied extra turn: ~${c.extraDeg}° · left ${Math.floor(c.left90Ms*c.extraDeg/90)} ms / right ${Math.floor(c.right90Ms*c.extraDeg/90)} ms`);
  $('copyCalibration').disabled=!own;
  $('calibrationCode').value=['// Paste in setup() before creating the motor task.',...['turnSpeed','leftTrim','rightTrim','invertLeft','invertRight','left90Ms','right90Ms','extraDeg'].map(k=>`car.cfg.${k} = ${c[k]};`)].join('\n');
  $('settingsForm').querySelectorAll('input').forEach(i=>i.disabled=!own||state.armed);
  $('destinationForm').querySelectorAll('button').forEach(b=>b.disabled=!own||t.running);
}
function startTurn(direction,ms=+$('testMs').value) {
  if(!mine() || state.armed || testPending || !Number.isInteger(ms) || ms<100 || ms>5000){toast('Disarm, then choose a test duration from 100 to 5000 ms',true);return;}
  clearInputs(false);
  if(send('turnTest',{direction,ms})){testPending=true;updateRotation();}
}
$('testLeft').onclick=()=>startTurn(-1); $('testRight').onclick=()=>startTurn(1);
$('testRepeat').onclick=()=>{if(state?.test.id)startTurn(state.test.direction,state.test.duration);};
$('testStop').onclick=()=>emergencyStop();
$('observedAngle').oninput=()=>updateRotation();
$('useTurn').onclick=()=>{
  const ms=suggestedTurn(); if(ms===null || !mine() || state.armed)return;
  const key=state.test.direction>0?'right90Ms':'left90Ms';
  if(send('settings',{value:{[key]:ms}}))$('testMs').value=ms;
};
$('copyCalibration').onclick=async()=>{
  try {await navigator.clipboard.writeText($('calibrationCode').value);toast('Applied rotation settings copied');}
  catch {$('calibrationCode').focus();$('calibrationCode').select();toast('Select and copy the code shown below');}
};
function toast(message, error=false) {
  text('toast', message); $('toast').classList.toggle('error', error); $('toast').hidden = false;
  clearTimeout(toastTimer); toastTimer = setTimeout(() => $('toast').hidden = true, 3500);
}
function mine() { return state && state.owner === clientId && !localFault; }
function canDrive() { return mine() && state.armed && (state.mode !== 2 || state.nav.active) && !state.test.running && !$('drawer').open; }
function held() { return new Set([...touches.values(), ...[...keys].map(k=>keyMap[k])]); }
function inputState() {
  const h = held();
  let t = Number(h.has('forward')) - Number(h.has('reverse'));
  let s = Number(h.has('right')) - Number(h.has('left'));
  const dl = h.has('driftLeft'), dr = h.has('driftRight');
  if (dl !== dr) { t = t || 1; s = dr ? 1 : -1; }
  return {t, s, d:dl !== dr};
}
function paintHeld() { const h = held(); controlButtons.forEach(b => b.classList.toggle('pressed', h.has(b.dataset.control))); }
function clearInputs(sendRelease=true) {
  touches.clear(); keys.clear(); paintHeld();
  if (sendRelease && mine()) send('input', {t:0,s:0,d:false});
}
function send(op, data={}) {
  if (!socket || socket.readyState !== WebSocket.OPEN || !token || (op !== 'stop' && performance.now() - lastReceived > 500) || socket.bufferedAmount > 0) {
    if (op !== 'input') toast('Car connection unavailable', true);
    if (socket && socket.bufferedAmount > 0) failLink();
    return false;
  }
  socket.send(JSON.stringify({op, ...data, token, seq:++seq, tick:serverTick}));
  return true;
}
function sendInput() { if (mine()) send('input', canDrive() ? inputState() : {t:0,s:0,d:false}); }
function emergencyStop() { clearInputs(false); send('stop'); }
function failLink() {
  localFault = true; clearInputs(false); state = null; testPending = false; resetTelemetry();
  controlButtons.forEach(b => b.disabled = true);
  text('connection','● OFFLINE'); text('runStatus',hadTelemetry?'CAR CONNECTION LOST':'NO CAR CONNECTED');
  text('runHint',hadTelemetry?'Reconnect, take control, then arm again':'Join ESP32-Rover · open 192.168.4.1');
  text('warning',hadTelemetry?'● Car connection lost — motors stop within 700 ms':'○ Waiting for real ESP32 telemetry');
  $('arm').disabled = true;
  if (socket && socket.readyState < WebSocket.CLOSING) socket.close();
}
function connect() {
  clearTimeout(reconnectTimer);
  if (document.hidden) return;
  token = 0; seq = 0;
  socket = new WebSocket(`ws://${location.hostname}:81/`);
  socket.onmessage = event => {
    let data; try { data = JSON.parse(event.data); } catch { return; }
    if (data.type === 'hello') {
      token = data.token; clientId = data.id; serverTick = data.tick; lastReceived = performance.now();
      send('claim'); return;
    }
    if (data.type === 'notice') {
      if (data.ok && data.message === 'Settings applied (until restart)') settingsDirty = false;
      if (!data.ok) testPending = false;
      toast(data.message, !data.ok); return;
    }
    if (data.type !== 'state') return;
    serverTick = data.tick; lastReceived = performance.now(); localFault = false; hadTelemetry = true;
    render(data);
  };
  socket.onclose = () => { failLink(); reconnectTimer = setTimeout(connect,1500); };
  socket.onerror = () => socket.close();
}
function render(s) {
  const wasArmed = state?.armed; state = s;
  if (!s.armed || s.owner !== clientId || (s.mode === 2 && !s.nav.active)) clearInputs(false);
  const own = mine(), l = s.lidar, g = s.gps, n = s.nav;
  $('connection').replaceChildren();
  const dot = document.createElement('i'); dot.className = 'dot good';
  $('connection').append(dot, own ? 'CONNECTED' : 'VIEW ONLY');
  text('topLidar',l.valid ? `${l.cm} cm` : 'NO DATA');
  text('topGps',`${g.satellites ?? '—'} / ${g.ready ? 'FIX' : 'NO FIX'}`);
  text('topSpeed',g.valid ? `${fmt(g.speed)} km/h` : '— km/h');
  text('distance',l.valid ? l.cm : '—');
  $('lidarDot').className = `dot ${l.valid ? 'good' : 'bad'}`;
  text('sensorTag',!l.valid ? 'NO VALID RETURN' : l.cm <= s.settings.stopCm ? 'OBSTACLE NEAR' : 'VALID RETURN');
  $('lidarLight').setAttribute('class',l.valid ? 'sensor-on' : 'sensor-off');
  $('beam').style.opacity = l.valid ? '.3' : '0'; $('beamLine').style.opacity = l.valid ? '1' : '0';
  $('obstacle').style.display = l.valid ? '' : 'none'; $('obstacle').removeAttribute('hidden');
  const y = 199 - Math.min(l.cm ?? 0,300) / 300 * 159;
  $('obstacle').setAttribute('transform',`translate(0 ${y})`);
  $('beamLine').setAttribute('y2',String(y));
  $('beam').setAttribute('d',`M250 199L247 ${y}H253Z`);
  text('returnLabel', l.cm > 300 ? 'BEYOND 3 m' : 'RETURN');
  $('carDrawing').classList.toggle('car-moving',s.armed && !!(s.left || s.right));
  text('motorReadout',`PWM L ${s.left} / R ${s.right}`); text('plotMode',modes[s.mode]);
  document.querySelectorAll('[data-mode]').forEach(b => { b.setAttribute('aria-pressed',String(+b.dataset.mode===s.mode)); b.disabled=!own; });
  controlButtons.forEach(b => b.disabled = !canDrive());
  text('runStatus',s.status); text('runHint',s.test.running?'Timed rotation · STOP cancels':s.armed ? (s.mode >= 2 ? 'AUTO ENABLED · STOP disarms' : 'Hold to drive · release to stop') : 'Motors disarmed · ready when you are');
  text('arm',!own ? 'Take control' : s.armed ? 'Disarm' : s.mode >= 2 ? 'Start auto' : 'Arm motors');
  $('arm').disabled = false;
  $('speed').disabled = !own;
  if (document.activeElement !== $('speed')) $('speed').value = s.settings.speed;
  text('speedValue',`${Math.round(+$('speed').value/255*100)}%`);
  const warnings = [];
  if (!l.valid) warnings.push('LiDAR data lost');
  if (s.mode === 0) warnings.push('Manual: obstacle protection off');
  if (!g.ready) warnings.push(g.warning);
  text('warning',warnings.length ? '○ '+warnings.join(' · ') : '● Systems ready · keep the rover in sight');
  $('warning').classList.toggle('healthy',!warnings.length);
  text('gpsFix',g.ready ? 'VALID / NAV READY' : g.valid ? 'FIX / NOT NAV READY' : 'INVALID');
  text('gpsQuality',`${g.satellites ?? '—'} / ${fmt(g.hdop)}`);
  text('gpsPosition',g.valid ? `${fmt(g.lat,6)}, ${fmt(g.lng,6)}` : '—');
  text('gpsMotion',`${fmt(g.speed)} km/h / ${g.courseValid ? fmt(g.course,0)+'°' : 'NO COURSE'}`);
  text('gpsAge',g.age==null || g.age===4294967295 ? 'NO FIX' : `${g.age} ms`);
  text('homeStatus',n.homeSet ? 'SET' : 'NOT SET');
  text('homePosition',n.homeSet ? `${fmt(n.homeLat,6)}, ${fmt(n.homeLng,6)}` : '—');
  text('homeDistance',n.homeSet && g.ready ? `${fmt(n.homeDistance)} m / ${fmt(n.homeBearing,0)}°` : '—');
  text('destinationPosition',n.destinationSet ? `${fmt(n.destLat,6)}, ${fmt(n.destLng,6)}` : 'NOT SET');
  text('targetPosition',n.targetSet ? `${fmt(n.targetLat,6)}, ${fmt(n.targetLng,6)}` : '—');
  text('targetDistance',n.targetSet && g.ready ? `${fmt(n.distance)} m / ${fmt(n.bearing,0)}°` : '—');
  text('navState',n.active ? s.status : 'IDLE');
  text('lidarValidity',l.valid ? 'VALID' : 'INVALID / STALE'); text('lidarSignal',`${l.cm ?? '—'} cm / ${l.strength ?? '—'}`);
  text('lidarTemp',`${fmt(l.temp)} °C`); text('lidarFrames',`${l.age ?? '—'} ms / ${l.bad}`);
  text('gpsChars',g.chars); text('gpsPassed',g.passed); text('gpsFailed',g.failed); text('gpsWarning',g.warning);
  text('wifiClients',`${s.clients} / ${s.dashboards}`); text('controller',own ? 'THIS DASHBOARD' : s.owner < 0 ? 'NONE' : 'ANOTHER DASHBOARD');
  text('autoState',s.test.running ? 'ROTATION TEST' : !s.armed ? 'INACTIVE' : ['CRUISE','BRAKE','SEARCH','CLEARANCE TURN','VERIFY','WAIT / RETRY'][s.autoState]);
  text('overrideState',s.override ? 'ACTIVE' : 'INACTIVE'); text('systemStats',`${s.uptime}s / ${Math.round(s.heap/1024)} KB`);
  if (!settingsDirty) for (const input of $('settingsForm').querySelectorAll('input[name]')) {
    if (input.type === 'checkbox') input.checked = !!s.settings[input.name];
    else input.value = s.settings[input.name];
  }
  $('applySettings').disabled = !own || s.armed;
  text('settingsHint',s.armed ? 'Stop / disarm to apply calibration.' : 'Settings apply until restart. Keep wheels raised when tuning motor direction.');
  document.querySelectorAll('[data-op]').forEach(b => b.disabled = !own || (s.test.running && b.dataset.op !== 'cancelNav'));
  updateRotation();
  if (wasArmed && !s.armed) clearInputs(false);
}
for (const button of controlButtons) {
  button.addEventListener('pointerdown', e => {
    if (!canDrive() || e.button !== 0) return;
    e.preventDefault(); button.setPointerCapture(e.pointerId);
    touches.set(e.pointerId,button.dataset.control); paintHeld(); sendInput();
  });
  const release = e => { if (!touches.has(e.pointerId)) return; touches.delete(e.pointerId); paintHeld(); sendInput(); };
  button.addEventListener('pointerup',release); button.addEventListener('pointercancel',release); button.addEventListener('lostpointercapture',release);
  button.addEventListener('contextmenu',e=>e.preventDefault());
}
window.addEventListener('keydown',e=>{
  if (e.code==='Space' && !['INPUT','TEXTAREA'].includes(document.activeElement.tagName)) { e.preventDefault(); emergencyStop(); return; }
  if (!keyMap[e.code] || !canDrive() || ['INPUT','TEXTAREA','SELECT'].includes(document.activeElement.tagName)) return;
  e.preventDefault(); if (!e.repeat) { keys.add(e.code); paintHeld(); sendInput(); }
});
window.addEventListener('keyup',e=>{ if (keyMap[e.code]) { keys.delete(e.code); paintHeld(); sendInput(); } });
function suspend() { clearInputs(false); if (mine()) send('stop'); }
window.addEventListener('blur',suspend); window.addEventListener('pagehide',()=>{suspend();socket?.close();});
document.addEventListener('visibilitychange',()=>{ if(document.hidden){suspend();socket?.close();} else if(!socket || socket.readyState===WebSocket.CLOSED)connect(); });
window.addEventListener('orientationchange',suspend);
$('stop').onclick = emergencyStop; $('drawerStop').onclick = emergencyStop;
$('arm').onclick = () => { clearInputs(false); send(!mine() ? 'claim' : state.armed ? 'stop' : 'arm'); };
document.querySelectorAll('[data-mode]').forEach(b=>b.onclick=()=>{clearInputs(false);send('mode',{value:+b.dataset.mode});});
$('speed').oninput = () => text('speedValue',`${Math.round(+$('speed').value/255*100)}%`);
$('speed').onchange = () => send('speed',{value:+$('speed').value});
$('menu').onclick = () => { suspend(); $('drawer').showModal(); };
$('closeMenu').onclick = () => $('drawer').close();
$('drawer').addEventListener('close',()=>{if(state?.test.running || testPending) emergencyStop();});
$('drawer').addEventListener('click',e=>{if(e.target===$('drawer') && e.clientX < $('drawer').getBoundingClientRect().left)$('drawer').close();});
document.querySelectorAll('[data-op]').forEach(b=>b.onclick=()=>{clearInputs(false);send(b.dataset.op);});
$('destinationForm').onsubmit=e=>{e.preventDefault();send('destination',{lat:+$('latitude').value,lng:+$('longitude').value});};
$('settingsForm').oninput=()=>settingsDirty=true;
$('settingsForm').onsubmit=e=>{
  e.preventDefault(); const value={};
  for(const input of $('settingsForm').querySelectorAll('input[name]')) value[input.name]=input.type==='checkbox'?input.checked:+input.value;
  if(value.resumeCm<=value.stopCm || value.verifyCm<=value.obstacleCm || value.openingCm<value.verifyCm){toast('Use resume > stop and opening ≥ verify > obstacle',true);return;}
  send('settings',{value}); // Keep edits until the server confirms the settings in telemetry.
};
$('fullscreen').onclick=async()=>{
  try { if(document.fullscreenElement)await document.exitFullscreen();else await document.documentElement.requestFullscreen(); }
  catch {toast('Full screen is unavailable here. Rotate your phone for landscape.');}
};
setInterval(()=>{
  if (document.hidden) return;
  if (performance.now()-lastReceived>550 && !localFault) {failLink();return;}
  sendInput();
},120);

resetTelemetry();
connect();
</script>
</body>
</html>
)ROVERHTML";
