#pragma once
#include <pgmspace.h>

const char DASHBOARD_HTML[] PROGMEM = R"KASIRHTML(<!doctype html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Kasir Mini | Dashboard Penjualan</title>
<script>(function(){try{var t=localStorage.getItem('kasirfay_theme_v1')==='dark'?'dark':'light';document.documentElement.setAttribute('data-theme',t);}catch(_){document.documentElement.setAttribute('data-theme','light');}})();</script>
<style>
:root{
  color-scheme:light;
  --bg:#F5F6F8;
  --surface:#FFFFFF;
  --surface-soft:#F0F2F5;
  --surface-mini:#F7F8FA;
  --border:#E6E9EF;
  --border-strong:#8A909E;
  --card-border-hover:#D5DAE3;
  --ink:#141416;
  --ink-2:#525866;
  --placeholder:#666C7A;
  --table-hover:#F7F8FA;
  --nav-hover:rgba(20,20,22,0.06);
  --pill-bg:#141416;
  --pill-fg:#FFFFFF;
  --pill-hover:#2A2B30;
  --mode-small-active:#D5D8DF;
  --fpill-cnt-bg:rgba(20,20,22,0.08);
  --fpill-cnt-active-bg:rgba(255,255,255,0.2);
  --orange-a:#CC3D0E;
  --orange-b:#B83308;
  --orange-text:#C93E0E;
  --orange-tint:#FFF3EE;
  --orange-soft:#FFF1EB;
  --bar-food-a:#E04D1C;
  --bar-food-b:#B83308;
  --bar-drink-a:#2D2F36;
  --bar-drink-b:#141416;
  --donut-lunas:#147A4B;
  --donut-pending:#CC3D0E;
  --donut-batal:#B42318;
  --spark-stroke:#CC3D0E;
  --ok-fg:#147A4B;
  --ok-bg:#E8F7F0;
  --ok-bd:#9ED9BD;
  --warn-fg:#9A4A00;
  --warn-bg:#FFF3E0;
  --warn-bd:#F0BE73;
  --bad-fg:#B42318;
  --bad-bg:#FEECEB;
  --bad-bd:#F5B5B0;
  --r-sm:10px;
  --r-md:14px;
  --r-lg:20px;
  --r-pill:999px;
  --shadow:0 1px 2px rgba(20,20,22,0.03),0 10px 26px -8px rgba(20,20,22,0.07),inset 0 1px 0 rgba(255,255,255,0.9);
  --shadow-hover:0 4px 10px rgba(20,20,22,0.05),0 18px 36px -10px rgba(20,20,22,0.12),inset 0 1px 0 rgba(255,255,255,0.95);
  --backdrop:rgba(20,20,22,0.48);
  --ease:cubic-bezier(0.22,1,0.36,1);
  --spring:cubic-bezier(0.34,1.32,0.64,1);
  --font-sans:system-ui,-apple-system,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;
  --font-mono:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;
}
[data-theme="dark"]{
  color-scheme:dark;
  --bg:#0C0D10;
  --surface:#15171C;
  --surface-soft:#1E2128;
  --surface-mini:#1D2027;
  --border:#262A34;
  --border-strong:#6E7585;
  --card-border-hover:#383E4C;
  --ink:#F5F6F8;
  --ink-2:#A1A8B8;
  --placeholder:#8E96A8;
  --table-hover:#1D2027;
  --nav-hover:rgba(255,255,255,0.08);
  --pill-bg:#F5F6F8;
  --pill-fg:#141416;
  --pill-hover:#E2E5EC;
  --mode-small-active:#464C59;
  --fpill-cnt-bg:rgba(255,255,255,0.10);
  --fpill-cnt-active-bg:rgba(20,20,22,0.15);
  --orange-text:#FF7A4D;
  --orange-tint:#2B1914;
  --bar-food-a:#FF6B35;
  --bar-food-b:#CC3D0E;
  --bar-drink-a:#F5F6F8;
  --bar-drink-b:#C8CEDB;
  --donut-lunas:#4ADE80;
  --donut-pending:#FF7A4D;
  --donut-batal:#FCA5A5;
  --spark-stroke:#FF7A4D;
  --ok-fg:#4ADE80;
  --ok-bg:#11291E;
  --ok-bd:#1E4D37;
  --warn-fg:#FDBA74;
  --warn-bg:#2E1E0F;
  --warn-bd:#6B421A;
  --bad-fg:#FCA5A5;
  --bad-bg:#2E1416;
  --bad-bd:#6E272D;
  --shadow:0 1px 2px rgba(0,0,0,0.42),0 12px 28px -8px rgba(0,0,0,0.58),inset 0 1px 0 rgba(255,255,255,0.05);
  --shadow-hover:0 6px 14px rgba(0,0,0,0.5),0 20px 40px -10px rgba(0,0,0,0.72),inset 0 1px 0 rgba(255,255,255,0.09);
  --backdrop:rgba(0,0,0,0.68);
}
*,*::before,*::after{box-sizing:border-box}
html{font-size:100%;-webkit-text-size-adjust:100%;background:var(--bg);color:var(--ink)}
body{
  margin:0;
  font-family:var(--font-sans);
  font-size:0.9375rem;
  line-height:1.48;
  color:var(--ink);
  min-height:100dvh;
  background:
    radial-gradient(640px 420px at 96% -4%,rgba(204,61,14,0.10),transparent 68%),
    radial-gradient(560px 420px at -4% 98%,rgba(20,20,22,0.055),transparent 68%),
    var(--bg);
}
[data-theme="dark"] body{
  background:
    radial-gradient(680px 440px at 94% -4%,rgba(232,78,26,0.16),transparent 68%),
    radial-gradient(560px 420px at -4% 98%,rgba(255,255,255,0.03),transparent 68%),
    var(--bg);
}
button:not(:disabled),a[href],select:not(:disabled),label[for],[role="tab"]{cursor:pointer}
button:disabled,select:disabled,input:disabled{cursor:not-allowed;opacity:0.52}
:focus-visible{outline:2px solid var(--ink);outline-offset:2px}
.num{font-variant-numeric:tabular-nums}
.mono{font-family:var(--font-mono);font-size:0.875em}
.ico{width:18px;height:18px;flex:0 0 18px;display:block}
.ico-sm{width:15px;height:15px;flex:0 0 15px;display:block}
[hidden]{display:none !important}
.sr{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0,0,0,0);white-space:nowrap}

.app-wrap{width:100%;max-width:1360px;margin:0 auto;padding:14px 14px calc(92px + env(safe-area-inset-bottom));display:flex;flex-direction:column;gap:16px}
@media (min-width:640px){.app-wrap{padding:18px 20px 32px;gap:18px}}
@media (min-width:960px){.app-wrap{padding:20px 26px 36px;gap:20px}}

/* Floating top bar */
.floating-bar{background:var(--surface);border:1px solid var(--border);border-radius:22px;box-shadow:var(--shadow);padding:10px 14px;display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:10px 14px}
@media (min-width:640px){.floating-bar{padding:10px 16px}}
.brand-btn{border:0;background:transparent;padding:2px 6px 2px 2px;border-radius:var(--r-pill);display:flex;align-items:center;gap:10px;color:var(--ink);font:inherit;transition:transform 0.16s var(--ease)}
.brand-btn:hover{transform:translateY(-1px)}
.brand-btn:active{transform:scale(0.97)}
.brand-mark{width:38px;height:38px;border-radius:50%;background:linear-gradient(135deg,var(--orange-a) 0%,var(--orange-b) 100%);color:#FFFFFF;display:grid;place-items:center;flex:0 0 38px;box-shadow:0 6px 14px -4px rgba(184,51,8,0.45)}
.brand-name{font-size:1.05rem;font-weight:700;letter-spacing:-0.02em;white-space:nowrap}

.top-nav{display:none;align-items:center;gap:4px;background:var(--surface-soft);padding:4px;border-radius:var(--r-pill);border:1px solid var(--border)}
@media (min-width:640px){.top-nav{display:inline-flex}}
.nav-pill{min-height:40px;padding:0 16px;border:0;border-radius:var(--r-pill);background:transparent;color:var(--ink-2);font:inherit;font-size:0.875rem;font-weight:600;transition:background-color 0.18s ease,color 0.18s ease,transform 0.12s ease}
.nav-pill:hover:not([aria-current="page"]){color:var(--ink);background:var(--nav-hover)}
.nav-pill:active{transform:scale(0.96)}
.nav-pill[aria-current="page"]{background:var(--pill-bg);color:var(--pill-fg);box-shadow:0 4px 10px -2px rgba(20,20,22,0.28)}

.top-right{display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.conn-chip{display:inline-flex;align-items:center;gap:7px;min-height:36px;padding:0 12px;border-radius:var(--r-pill);background:var(--surface-mini);border:1px solid var(--border);font-size:0.8125rem;font-weight:600;color:var(--ink-2);max-width:220px}
.conn-chip span:last-child{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.dot{width:8px;height:8px;border-radius:50%;background:var(--border-strong);flex:0 0 8px}
.dot.ok{background:var(--ok-fg)}
.dot.warn{background:var(--orange-text)}
.dot.err{background:var(--bad-fg)}
.icon-btn{width:44px;height:44px;border-radius:50%;border:1px solid var(--border);background:var(--surface);color:var(--ink);display:inline-grid;place-items:center;box-shadow:0 2px 6px rgba(20,20,22,0.04);transition:background-color 0.15s ease,border-color 0.15s ease,transform 0.16s var(--ease)}
.icon-btn:hover:not(:disabled){background:var(--surface-soft);border-color:var(--border-strong);transform:translateY(-2px)}
.icon-btn:active:not(:disabled){transform:scale(0.94)}
[data-theme="dark"] #ico-moon{display:none}
[data-theme="light"] #ico-sun{display:none}

/* Shell Layout */
.body-layout{display:grid;grid-template-columns:1fr;gap:18px;align-items:start}
@media (min-width:960px){.body-layout{grid-template-columns:64px minmax(0,1fr);gap:20px}}
.icon-rail{display:none}
@media (min-width:960px){
  .icon-rail{display:flex;flex-direction:column;align-items:center;gap:8px;background:var(--surface);border:1px solid var(--border);border-radius:22px;box-shadow:var(--shadow);padding:10px 8px;position:sticky;top:20px}
}
.rail-btn{width:44px;height:44px;border-radius:50%;border:0;background:transparent;color:var(--ink-2);display:grid;place-items:center;transition:background-color 0.16s ease,color 0.16s ease,transform 0.16s var(--spring)}
.rail-btn:hover:not([aria-current="page"]){background:var(--surface-soft);color:var(--ink);transform:scale(1.06)}
.rail-btn:active{transform:scale(0.93)}
.rail-btn[aria-current="page"]{background:var(--pill-bg);color:var(--pill-fg);box-shadow:0 6px 14px -4px rgba(20,20,22,0.35)}
.rail-sep{width:28px;height:1px;background:var(--border);margin:5px 0}

main{min-width:0}
.view{display:flex;flex-direction:column;gap:16px}
@media (min-width:960px){.view{gap:18px}}
.greet-row{display:flex;flex-wrap:wrap;align-items:flex-end;justify-content:space-between;gap:12px 16px}
.page-title{margin:0;font-size:clamp(1.45rem,2.8vw,2rem);font-weight:700;letter-spacing:-0.03em;line-height:1.15;color:var(--ink)}
.page-sub{margin:4px 0 0;font-size:0.875rem;color:var(--ink-2)}

.seg{display:inline-flex;background:var(--surface);border:1px solid var(--border);box-shadow:var(--shadow);padding:4px;border-radius:var(--r-pill);gap:4px}
.seg-btn{min-height:40px;padding:0 16px;border:0;border-radius:var(--r-pill);background:transparent;color:var(--ink-2);font:inherit;font-size:0.875rem;font-weight:600;transition:background-color 0.16s ease,color 0.16s ease}
@media (max-width:639px){.seg-btn{min-height:44px}}
.seg-btn:hover:not([aria-pressed="true"]){color:var(--ink);background:var(--surface-soft)}
.seg-btn[aria-pressed="true"]{background:var(--pill-bg);color:var(--pill-fg)}

/* Cards */
.card{background:var(--surface);border:1px solid var(--border);border-radius:var(--r-lg);box-shadow:var(--shadow);padding:18px;min-width:0;transition:transform 0.24s var(--ease),box-shadow 0.24s ease,border-color 0.2s ease}
@media (min-width:640px){.card{padding:20px}}
.card-lift:hover{transform:translateY(-5px);box-shadow:var(--shadow-hover);border-color:var(--card-border-hover)}
.card-lift:hover .kpi-ico{transform:scale(1.1)}
.card-head{display:flex;align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap;margin-bottom:14px}
.card-title{margin:0;font-size:1rem;font-weight:700;letter-spacing:-0.015em;color:var(--ink)}
.card-sub{margin:2px 0 0;font-size:0.8125rem;color:var(--ink-2)}

/* Buttons */
.btn{display:inline-flex;align-items:center;justify-content:center;gap:7px;min-height:44px;padding:0 18px;border-radius:var(--r-pill);border:1px solid var(--border-strong);background:var(--surface);color:var(--ink);font:inherit;font-size:0.875rem;font-weight:600;transition:background-color 0.15s ease,border-color 0.15s ease,transform 0.14s var(--ease)}
.btn:hover:not(:disabled){background:var(--surface-soft);border-color:var(--ink-2);transform:translateY(-1px)}
.btn:active:not(:disabled){transform:translateY(1px)}
.btn-dark{background:var(--pill-bg);border-color:var(--pill-bg);color:var(--pill-fg)}
.btn-dark:hover:not(:disabled){background:var(--pill-hover);border-color:var(--pill-hover)}
.btn-white{background:#FFFFFF;border-color:#FFFFFF;color:#141416;box-shadow:0 4px 12px rgba(20,20,22,0.14)}
.btn-white:hover:not(:disabled){background:#F5F6F8;border-color:#F5F6F8;color:#141416}
.btn-ghost-hero{background:rgba(20,20,22,0.24);border-color:rgba(255,255,255,0.62);color:#FFFFFF}
.btn-ghost-hero:hover:not(:disabled){background:rgba(20,20,22,0.36);border-color:#FFFFFF}
.btn-ghost-hero:focus-visible,.btn-white:focus-visible{outline:2px solid #FFFFFF;outline-offset:2px}
.btn-link{border:0;background:transparent;color:var(--orange-text);font:inherit;font-size:0.875rem;font-weight:700;min-height:44px;padding:0 10px;border-radius:var(--r-sm)}
.btn-link:hover{background:var(--orange-tint)}

/* Overview Bento Top */
.bento-top{display:grid;grid-template-columns:1fr;gap:16px}
@media (min-width:640px){.bento-top{grid-template-columns:1fr 1fr}.bento-chart{grid-column:1 / -1}}
@media (min-width:1100px){.bento-top{grid-template-columns:1.14fr 1.06fr 1.15fr;gap:18px}.bento-chart{grid-column:auto}}

/* Hero Orange-Coral Card with Geometric SVG Ornament + Sheen */
.hero-card{
  position:relative;
  overflow:hidden;
  background:linear-gradient(135deg,var(--orange-a) 0%,var(--orange-b) 100%);
  border:0;
  color:#FFFFFF;
  display:flex;
  flex-direction:column;
  justify-content:space-between;
  gap:16px;
  box-shadow:0 14px 32px -6px rgba(184,51,8,0.30),inset 0 1px 0 rgba(255,255,255,0.22);
}
.hero-card>*{position:relative;z-index:1}
.hero-card:hover{transform:translateY(-5px);box-shadow:0 20px 40px -8px rgba(184,51,8,0.38)}
.hero-card::after{
  content:"";
  position:absolute;
  inset:-40% -30%;
  background:linear-gradient(108deg,transparent 38%,rgba(255,255,255,0.24) 50%,transparent 62%);
  transform:translateX(-110%);
  pointer-events:none;
  z-index:0;
}
.hero-ornament{position:absolute;right:-34px;top:-26px;width:190px;height:190px;pointer-events:none;z-index:0;opacity:0.45}
.hero-arc{fill:none;stroke:#FFFFFF;stroke-width:1.6}
.hero-top{display:flex;align-items:center;justify-content:space-between;gap:10px}
.hero-kicker{font-size:0.875rem;font-weight:600;color:var(--orange-soft)}
.hero-icon{width:38px;height:38px;border-radius:50%;background:rgba(255,255,255,0.18);border:1px solid rgba(255,255,255,0.24);display:grid;place-items:center;color:#FFFFFF}
.hero-amount{margin:0;font-size:clamp(2.15rem,4.4vw,2.9rem);font-weight:700;letter-spacing:-0.03em;line-height:1.08;color:#FFFFFF;word-break:break-word}
.hero-caption{margin:6px 0 0;font-size:0.875rem;color:var(--orange-soft)}
.hero-progress-wrap{display:flex;flex-direction:column;gap:7px}
.hero-progress-meta{display:flex;justify-content:space-between;gap:8px;font-size:0.8125rem;font-weight:600;color:var(--orange-soft)}
.hero-track{width:100%;height:8px;border-radius:var(--r-pill);background:rgba(255,255,255,0.26);overflow:hidden}
.hero-fill{height:100%;background:#FFFFFF;border-radius:var(--r-pill);transform-origin:left center;transition:width 0.35s var(--ease)}
.hero-actions{display:flex;flex-wrap:wrap;gap:8px}

/* KPI 2x2 Grid + Sparkline */
.kpi-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}
@media (min-width:1100px){.kpi-grid{gap:14px}}
.kpi-card{display:flex;flex-direction:column;justify-content:space-between;gap:10px;padding:15px 16px}
.kpi-head{display:flex;align-items:flex-start;justify-content:space-between;gap:8px}
.kpi-label{font-size:0.8125rem;font-weight:600;color:var(--ink-2)}
.kpi-ico{width:34px;height:34px;border-radius:50%;background:var(--surface-soft);color:var(--ink);display:grid;place-items:center;flex:0 0 34px;transition:transform 0.22s var(--spring)}
.kpi-ico.accent{background:var(--orange-tint);color:var(--orange-text)}
.kpi-val{margin:0;font-size:clamp(1.2rem,2.2vw,1.58rem);font-weight:700;letter-spacing:-0.025em;line-height:1.15;color:var(--ink);word-break:break-word}
.kpi-note{margin:3px 0 0;font-size:0.75rem;color:var(--ink-2)}
.spark-wrap{width:100%;height:28px;margin-top:4px}
.spark-svg{width:100%;height:100%;display:block;overflow:visible}
.spark-line{fill:none;stroke:var(--spark-stroke);stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.spark-area{fill:url(#sparkGrad)}
.spark-dot{fill:var(--spark-stroke)}

/* Capsule-Track Vertical Bar Chart */
.legend{display:flex;align-items:center;gap:12px;font-size:0.75rem;font-weight:600;color:var(--ink-2)}
.legend-item{display:inline-flex;align-items:center;gap:5px}
.swatch{width:10px;height:10px;border-radius:3px;display:inline-block}
.swatch.food{background:var(--orange-a)}
.swatch.drink{background:var(--bar-drink-b)}
.vchart{height:192px;display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:10px;align-items:end;padding-top:16px}
.vbar-col{height:100%;display:flex;flex-direction:column;justify-content:flex-end;align-items:center;gap:6px;min-width:0}
.vbar-val{font-size:0.75rem;font-weight:700;color:var(--ink);white-space:nowrap}
.vbar-track{width:min(34px,74%);flex:1 1 auto;background:var(--surface-soft);border-radius:var(--r-pill);display:flex;align-items:flex-end;overflow:hidden;border:1px solid var(--border)}
.vbar-bar{width:100%;min-height:0;border-radius:var(--r-pill);background:linear-gradient(180deg,var(--bar-food-a) 0%,var(--bar-food-b) 100%);transform-origin:bottom center;transition:height 0.4s var(--spring),filter 0.16s ease}
.vbar-bar.drink{background:linear-gradient(180deg,var(--bar-drink-a) 0%,var(--bar-drink-b) 100%)}
.vbar-col:hover .vbar-bar{filter:brightness(1.08)}
.vchart-labels{display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:10px;margin-top:8px}
.vbar-lbl{text-align:center;font-size:0.75rem;font-weight:600;color:var(--ink-2);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.vbar-qty{display:block;font-size:0.6875rem;font-weight:500;color:var(--ink-2);margin-top:1px}

/* Middle Supporting Row: Top 3 Menu Mini Cards + Komposisi & Donut */
.bento-mid{display:grid;grid-template-columns:1fr;gap:16px}
@media (min-width:960px){.bento-mid{grid-template-columns:1.25fr 1fr;gap:18px}}
.mini-grid{display:grid;grid-template-columns:1fr;gap:10px}
@media (min-width:560px){.mini-grid{grid-template-columns:repeat(3,minmax(0,1fr))}}
.mini-card{
  background:var(--surface-mini);
  border:1px solid var(--border);
  border-radius:var(--r-md);
  padding:14px;
  display:flex;
  flex-direction:column;
  justify-content:space-between;
  gap:10px;
  transition:transform 0.2s var(--ease),box-shadow 0.2s ease,border-color 0.2s ease;
}
.mini-card:hover{transform:translateY(-3px);box-shadow:0 8px 18px -6px rgba(20,20,22,0.14);border-color:var(--card-border-hover)}
.mini-card.top{background:var(--orange-tint);border-color:var(--warn-bd)}
.mini-top{display:flex;align-items:center;justify-content:space-between;gap:8px}
.mini-ico{width:34px;height:34px;border-radius:50%;background:var(--surface);border:1px solid var(--border);color:var(--ink);display:grid;place-items:center;flex:0 0 34px}
.mini-card.top .mini-ico{background:var(--orange-a);border-color:var(--orange-a);color:#FFFFFF}
.mini-rank{font-family:var(--font-mono);font-size:0.75rem;font-weight:700;color:var(--ink-2)}
.mini-card.top .mini-rank{color:var(--orange-text)}
.mini-name{margin:0;font-size:0.9375rem;font-weight:700;color:var(--ink)}
.mini-meta{display:flex;justify-content:space-between;align-items:baseline;gap:6px;font-size:0.8125rem;color:var(--ink-2);margin-top:2px}
.mini-meta strong{color:var(--ink)}

/* Donut Ring + Makanan vs Minuman Combo Card */
.combo-body{display:grid;grid-template-columns:1fr;gap:16px;align-items:center}
@media (min-width:480px){.combo-body{grid-template-columns:126px minmax(0,1fr);gap:18px}}
.donut-box{position:relative;width:120px;height:120px;margin:0 auto}
.donut-svg{width:120px;height:120px;transform:rotate(-90deg);display:block}
.donut-bg{fill:none;stroke:var(--surface-soft);stroke-width:12}
.donut-seg{fill:none;stroke-width:12;stroke-linecap:round;transition:stroke-dashoffset 0.7s var(--ease)}
.donut-center{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center}
.donut-pct{font-size:1.3rem;font-weight:700;line-height:1.1;color:var(--ink)}
.donut-lbl{font-size:0.72rem;font-weight:600;color:var(--ink-2);margin-top:2px}
.donut-legend{display:flex;flex-wrap:wrap;gap:8px 14px;margin-top:10px;font-size:0.8125rem}
.dl-item{display:inline-flex;align-items:center;gap:6px;color:var(--ink-2);font-weight:600}
.dl-item strong{color:var(--ink)}
.dl-dot{width:9px;height:9px;border-radius:50%;display:inline-block}
.split-bar{display:flex;height:12px;border-radius:var(--r-pill);background:var(--surface-soft);overflow:hidden;border:1px solid var(--border);margin:6px 0}
.split-seg{height:100%;transform-origin:left center;transition:width 0.45s var(--ease)}
.split-seg.food{background:var(--orange-a)}
.split-seg.drink{background:var(--bar-drink-b)}
.split-meta{display:flex;justify-content:space-between;gap:8px;font-size:0.8125rem;color:var(--ink-2)}

/* Bottom Row */
.bento-bottom{display:grid;grid-template-columns:1fr;gap:16px}
@media (min-width:960px){.bento-bottom{grid-template-columns:0.95fr 1.55fr;gap:18px;align-items:start}}

.pending-list{list-style:none;margin:0;padding:0;display:flex;flex-direction:column;gap:10px}
.pending-item{background:var(--orange-tint);border:1px solid var(--warn-bd);border-radius:var(--r-md);padding:12px 14px;display:flex;justify-content:space-between;align-items:flex-start;gap:12px}
.pending-main{min-width:0;display:flex;flex-direction:column;gap:5px}
.pending-no{font-weight:700;color:var(--ink)}
.pending-time{font-size:0.75rem;color:var(--ink-2)}
.pending-total{font-weight:700;color:var(--orange-text);white-space:nowrap}

.meta-list{margin:0;padding:0;display:flex;flex-direction:column;gap:9px}
.meta-row{display:flex;justify-content:space-between;align-items:baseline;gap:12px;padding-bottom:8px;border-bottom:1px dashed var(--border)}
.meta-row:last-child{padding-bottom:0;border-bottom:0}
.meta-row dt{font-size:0.875rem;color:var(--ink-2);flex:0 0 auto}
.meta-row dd{margin:0;font-size:0.875rem;font-weight:600;color:var(--ink);text-align:right;word-break:break-word}
.ops-actions{display:flex;flex-wrap:wrap;gap:8px;margin-top:14px}

/* Controls */
.controls{display:flex;flex-direction:column;gap:10px;margin-bottom:14px}
.search-box{position:relative;display:flex;align-items:center}
.search-ico{position:absolute;left:14px;color:var(--ink-2);pointer-events:none}
.input{width:100%;min-height:44px;padding:8px 14px;border:1px solid var(--border-strong);border-radius:var(--r-pill);background:var(--surface);color:var(--ink);font:inherit;font-size:0.9375rem}
.input::placeholder{color:var(--placeholder)}
.input-search{padding-left:40px;padding-right:78px}
select.input{border-radius:var(--r-md)}
.clear-btn{position:absolute;right:5px;min-height:36px;min-width:44px;padding:0 12px;border:0;border-radius:var(--r-pill);background:transparent;color:var(--ink-2);font:inherit;font-size:0.8125rem;font-weight:700}
.clear-btn:hover{background:var(--surface-soft);color:var(--ink)}
.filter-pills{display:flex;flex-wrap:wrap;gap:6px}
.fpill{display:inline-flex;align-items:center;gap:6px;min-height:44px;padding:0 13px;border-radius:var(--r-pill);border:1px solid var(--border);background:var(--surface-soft);color:var(--ink-2);font:inherit;font-size:0.8125rem;font-weight:600;transition:background-color 0.14s ease,color 0.14s ease,border-color 0.14s ease}
@media (min-width:640px){.fpill{min-height:38px}}
.fpill:hover:not([aria-selected="true"]){color:var(--ink);border-color:var(--border-strong)}
.fpill[aria-selected="true"]{background:var(--pill-bg);border-color:var(--pill-bg);color:var(--pill-fg)}
.fpill-cnt{font-size:0.75rem;font-weight:700;padding:1px 6px;border-radius:var(--r-pill);background:var(--fpill-cnt-bg);color:var(--ink)}
.fpill[aria-selected="true"] .fpill-cnt{background:var(--fpill-cnt-active-bg);color:var(--pill-fg)}

/* Badges & Tags */
.badge{display:inline-flex;align-items:center;padding:3px 10px;border-radius:var(--r-pill);font-size:0.75rem;font-weight:700;border:1px solid transparent;white-space:nowrap}
.badge-lunas{color:var(--ok-fg);background:var(--ok-bg);border-color:var(--ok-bd)}
.badge-pending{color:var(--warn-fg);background:var(--warn-bg);border-color:var(--warn-bd)}
.badge-batal{color:var(--bad-fg);background:var(--bad-bg);border-color:var(--bad-bd)}
.tags{display:flex;flex-wrap:wrap;gap:5px}
.tag{display:inline-flex;padding:2px 8px;border-radius:var(--r-sm);background:var(--surface-soft);color:var(--ink);font-size:0.8125rem;line-height:1.35}

/* Table / Mobile cards */
.tbl-wrap{display:none;overflow-x:auto}
.tbl{width:100%;border-collapse:collapse}
.tbl th{text-align:left;font-size:0.75rem;font-weight:700;color:var(--ink-2);padding:10px 10px 10px 0;border-bottom:1px solid var(--border);white-space:nowrap}
.tbl th:last-child,.tbl td:last-child{text-align:right;padding-right:0}
.tbl td{padding:12px 10px 12px 0;border-bottom:1px solid var(--border);vertical-align:top;font-size:0.875rem}
.tbl tbody tr{transition:background-color 0.14s ease}
.tbl tbody tr:hover{background:var(--table-hover)}
.tbl tbody tr:last-child td{border-bottom:0}
.mcards{list-style:none;margin:0;padding:0;display:flex;flex-direction:column;gap:10px}
.mcard{background:var(--surface-mini);border:1px solid var(--border);border-left:3px solid var(--border-strong);border-radius:var(--r-md);padding:12px 14px;display:flex;flex-direction:column;gap:8px}
.mcard.st-1{border-left-color:var(--ok-fg)}
.mcard.st-0{border-left-color:var(--orange-a)}
.mcard.st-2{border-left-color:var(--bad-fg)}
.mcard-row{display:flex;justify-content:space-between;align-items:center;gap:10px}
.mcard-foot{display:flex;justify-content:space-between;align-items:baseline;gap:10px;padding-top:6px;border-top:1px dashed var(--border)}
@media (min-width:640px){.tbl-wrap{display:block}.mcards{display:none}}

/* Menu View */
.menu-top{display:grid;grid-template-columns:1fr;gap:16px}
@media (min-width:960px){.menu-top{grid-template-columns:1.35fr 1fr;gap:18px}}
.cat-row{display:flex;flex-direction:column;gap:6px;margin-bottom:14px}
.cat-row:last-child{margin-bottom:0}
.cat-meta{display:flex;justify-content:space-between;gap:10px;font-size:0.875rem}
.cat-track{height:10px;border-radius:var(--r-pill);background:var(--surface-soft);overflow:hidden}
.cat-fill{height:100%;border-radius:var(--r-pill);background:var(--orange-a);transform-origin:left center;transition:width 0.35s var(--ease)}
.cat-fill.drink{background:var(--bar-drink-b)}
.menu-cards{display:grid;grid-template-columns:1fr;gap:14px}
@media (min-width:640px){.menu-cards{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media (min-width:1100px){.menu-cards{grid-template-columns:repeat(3,minmax(0,1fr))}}
.mitem-card{display:flex;flex-direction:column;gap:12px}
.mitem-card.is-top{background:var(--orange-tint);border-color:var(--warn-bd)}
.mitem-head{display:flex;justify-content:space-between;align-items:flex-start;gap:10px}
.mitem-rank{display:inline-flex;align-items:center;justify-content:center;min-width:30px;height:30px;border-radius:50%;background:var(--surface-soft);color:var(--ink);font-family:var(--font-mono);font-size:0.75rem;font-weight:700}
.mitem-card.is-top .mitem-rank{background:var(--orange-a);color:#FFFFFF}
.mitem-price{font-size:0.8125rem;color:var(--ink-2);font-weight:600}
.mitem-stats{display:flex;justify-content:space-between;align-items:baseline;gap:8px}
.mitem-qty{font-size:1.3rem;font-weight:700;color:var(--ink)}
.mitem-sub{font-size:0.875rem;font-weight:600;color:var(--ink-2)}

/* Device View */
.dev-grid{display:grid;grid-template-columns:1fr;gap:16px}
@media (min-width:960px){.dev-grid{grid-template-columns:1.15fr 1fr;gap:18px}}
.mode-btn{width:100%;text-align:left;display:flex;align-items:center;justify-content:space-between;gap:12px;padding:14px 16px;border-radius:var(--r-md);border:1px solid var(--border);background:var(--surface-mini);color:var(--ink);font:inherit;margin-bottom:10px;transition:background-color 0.15s ease,border-color 0.15s ease,transform 0.16s var(--ease)}
.mode-btn:hover{border-color:var(--border-strong);transform:translateY(-2px)}
.mode-btn[aria-pressed="true"]{background:var(--pill-bg);border-color:var(--pill-bg);color:var(--pill-fg)}
.mode-btn small{display:block;font-size:0.8125rem;color:var(--ink-2);font-weight:400;margin-top:2px}
.mode-btn[aria-pressed="true"] small{color:var(--mode-small-active)}
.mode-pill{padding:3px 9px;border-radius:var(--r-pill);font-size:0.75rem;font-weight:700;background:var(--surface);color:var(--ink);white-space:nowrap}
.mode-btn[aria-pressed="true"] .mode-pill{background:var(--orange-a);color:#FFFFFF}

/* State, Banner, Footer, Mobile Nav, Dialog */
.state-box{padding:18px 16px;border-radius:var(--r-md);background:var(--surface-mini);border:1px dashed var(--border-strong)}
.state-box.err{background:var(--bad-bg);border-style:solid;border-color:var(--bad-bd)}
.state-title{margin:0;font-size:0.9375rem;font-weight:700;color:var(--ink)}
.state-box.err .state-title{color:var(--bad-fg)}
.state-desc{margin:5px 0 0;font-size:0.875rem;color:var(--ink-2)}
.state-box.err .state-desc{color:var(--ink)}
.state-actions{margin-top:12px;display:flex;flex-wrap:wrap;gap:8px}
.banner{border-radius:var(--r-md);padding:12px 16px;border:1px solid var(--warn-bd);background:var(--warn-bg);color:var(--warn-fg);font-size:0.875rem;display:flex;flex-wrap:wrap;justify-content:space-between;align-items:center;gap:10px;margin-bottom:16px}
.footer{background:var(--surface);border:1px solid var(--border);border-radius:var(--r-lg);box-shadow:var(--shadow);padding:12px 18px;display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:10px 14px;font-size:0.8125rem;color:var(--ink-2)}
.mobile-nav{position:fixed;left:12px;right:12px;bottom:calc(10px + env(safe-area-inset-bottom));background:var(--surface);border:1px solid var(--border);border-radius:22px;box-shadow:0 12px 32px rgba(20,20,22,0.14);padding:6px;display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:4px;z-index:20}
@media (min-width:640px){.mobile-nav{display:none}}
.mnav-btn{min-height:48px;border:0;border-radius:16px;background:transparent;color:var(--ink-2);font:inherit;font-size:0.75rem;font-weight:600;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:3px}
.mnav-btn[aria-current="page"]{background:var(--pill-bg);color:var(--pill-fg)}

dialog{width:min(500px,calc(100% - 24px));max-height:calc(100dvh - 32px);overflow-y:auto;padding:0;border:1px solid var(--border);border-radius:22px;background:var(--surface);color:var(--ink);box-shadow:0 22px 54px rgba(20,20,22,0.32)}
dialog::backdrop{background:var(--backdrop)}
.dlg-head{padding:16px 20px;border-bottom:1px solid var(--border);display:flex;justify-content:space-between;align-items:center;gap:12px}
.dlg-title{margin:0;font-size:1.1rem;font-weight:700}
.dlg-body{padding:18px 20px;display:flex;flex-direction:column;gap:14px}
.field{display:flex;flex-direction:column;gap:6px}
.field-label{font-size:0.875rem;font-weight:600;color:var(--ink)}
.field-hint{margin:0;font-size:0.8125rem;color:var(--ink-2)}
.form-err{margin:0;padding:10px 12px;border-radius:var(--r-sm);background:var(--bad-bg);border:1px solid var(--bad-bd);color:var(--bad-fg);font-size:0.875rem;font-weight:600}
.dlg-foot{padding:14px 20px 18px;border-top:1px solid var(--border);display:flex;flex-wrap:wrap;justify-content:flex-end;gap:8px}
.dlg-foot .btn-left{margin-right:auto}

/* MOTION 3 Opening & View-Switch Choreography (once, never loops) */
@keyframes slideDownIn{from{opacity:0;transform:translateY(-16px)}to{opacity:1;transform:translateY(0)}}
@keyframes slideRightIn{from{opacity:0;transform:translateX(-16px)}to{opacity:1;transform:translateX(0)}}
@keyframes liftIn{from{opacity:0;transform:translateY(22px) scale(0.98)}to{opacity:1;transform:translateY(0) scale(1)}}
@keyframes growY{from{transform:scaleY(0)}to{transform:scaleY(1)}}
@keyframes growX{from{transform:scaleX(0)}to{transform:scaleX(1)}}
@keyframes rowIn{from{opacity:0;transform:translateX(-10px)}to{opacity:1;transform:translateX(0)}}
@keyframes sheenSweep{from{transform:translateX(-110%)}to{transform:translateX(120%)}}
@keyframes drawDash{from{stroke-dashoffset:var(--len,320)}to{stroke-dashoffset:0}}
@keyframes spin{to{transform:rotate(360deg)}}

@media (prefers-reduced-motion:no-preference){
  .floating-bar{animation:slideDownIn 0.48s var(--ease) 0ms both}
  .icon-rail{animation:slideRightIn 0.48s var(--ease) 80ms both}
  .footer{animation:liftIn 0.48s var(--ease) 520ms both}
  .view-enter .anim{animation:liftIn 0.56s var(--spring) var(--d,0ms) both}
  .view-enter .hero-card::after{animation:sheenSweep 1.05s var(--ease) 420ms 1 both}
  .view-enter .hero-arc{stroke-dasharray:var(--len,260);animation:drawDash 0.9s var(--ease) 260ms both}
  .enter-row{animation:rowIn 0.42s var(--ease) var(--d,0ms) both}
  .grow-y{animation:growY 0.72s var(--spring) var(--d,140ms) both}
  .grow-x{animation:growX 0.72s var(--ease) var(--d,140ms) both}
  .draw-line{stroke-dasharray:var(--len,220);animation:drawDash 0.85s var(--ease) 240ms both}
  .is-loading .ico-refresh{animation:spin 0.75s linear infinite}
  body,.floating-bar,.icon-rail,.card,.mini-card,.footer,.mobile-nav,dialog{transition:background-color 0.22s ease,color 0.22s ease,border-color 0.22s ease,box-shadow 0.22s ease}
}
@media (prefers-reduced-motion:reduce){
  *,*::before,*::after{transition-duration:0.01ms !important;animation-duration:0.01ms !important}
}
</style>
</head>
<body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true">
  <defs>
    <linearGradient id="sparkGrad" x1="0" y1="0" x2="0" y2="1">
      <stop offset="0%" stop-color="#CC3D0E" stop-opacity="0.28"/>
      <stop offset="100%" stop-color="#CC3D0E" stop-opacity="0"/>
    </linearGradient>
  </defs>
</svg>

<div class="app-wrap">
  <header class="floating-bar">
    <button type="button" id="brand-replay" class="brand-btn" aria-label="Putar ulang animasi dashboard" title="Putar ulang animasi">
      <span class="brand-mark" aria-hidden="true">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M6 3h12v18l-3-2-3 2-3-2-3 2V3z"/><path d="M9.5 8.5h5M9.5 12.5h3.5"/></svg>
      </span>
      <span class="brand-name">Kasir Mini</span>
    </button>

    <nav class="top-nav" aria-label="Navigasi utama">
      <button type="button" class="nav-pill" data-nav="ringkasan" aria-current="page">Ringkasan</button>
      <button type="button" class="nav-pill" data-nav="riwayat">Riwayat</button>
      <button type="button" class="nav-pill" data-nav="menu">Menu</button>
      <button type="button" class="nav-pill" data-nav="perangkat">Perangkat</button>
    </nav>

    <div class="top-right">
      <div class="conn-chip" aria-live="polite"><span id="conn-dot" class="dot" aria-hidden="true"></span><span id="conn-text">Memuat...</span></div>
      <button type="button" id="btn-refresh" class="icon-btn" aria-label="Muat ulang data" title="Muat ulang data">
        <svg class="ico ico-refresh" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M20 12a8 8 0 1 1-2.3-5.7L20 8.5"/><path d="M20 4v4.5h-4.5"/></svg>
      </button>
      <button type="button" id="btn-theme" class="icon-btn" aria-pressed="false" aria-label="Aktifkan mode gelap" title="Aktifkan mode gelap">
        <svg id="ico-moon" class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M20 14.5A8.5 8.5 0 0 1 9.5 4a8.5 8.5 0 1 0 10.5 10.5z"/></svg>
        <svg id="ico-sun" class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><circle cx="12" cy="12" r="4"/><path d="M12 2.5v2.5M12 19v2.5M2.5 12H5M19 12h2.5M5.3 5.3l1.8 1.8M16.9 16.9l1.8 1.8M18.7 5.3l-1.8 1.8M7.1 16.9l-1.8 1.8"/></svg>
      </button>
      <button type="button" id="btn-settings" class="icon-btn" aria-label="Pengaturan koneksi" title="Pengaturan koneksi">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M4 7h16M4 17h16"/><circle cx="9" cy="7" r="2.5" fill="var(--surface)"/><circle cx="15" cy="17" r="2.5" fill="var(--surface)"/></svg>
      </button>
    </div>
  </header>

  <div class="body-layout">
    <aside class="icon-rail" aria-label="Navigasi cepat">
      <button type="button" class="rail-btn" data-nav="ringkasan" aria-current="page" aria-label="Ringkasan" title="Ringkasan">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linejoin="round" aria-hidden="true"><rect x="3" y="3" width="7" height="7" rx="2"/><rect x="14" y="3" width="7" height="7" rx="2"/><rect x="3" y="14" width="7" height="7" rx="2"/><rect x="14" y="14" width="7" height="7" rx="2"/></svg>
      </button>
      <button type="button" class="rail-btn" data-nav="riwayat" aria-label="Riwayat transaksi" title="Riwayat transaksi">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 3h12v18l-3-2-3 2-3-2-3 2V3z"/><path d="M9 8h6M9 12h6M9 16h4"/></svg>
      </button>
      <button type="button" class="rail-btn" data-nav="menu" aria-label="Analitik menu" title="Analitik menu">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M4 19h16"/><path d="M7 16v-5M12 16V6M17 16v-8"/></svg>
      </button>
      <button type="button" class="rail-btn" data-nav="perangkat" aria-label="Status perangkat" title="Status perangkat">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0"/><circle cx="12" cy="19" r="1.3" fill="currentColor"/></svg>
      </button>
      <span class="rail-sep" aria-hidden="true"></span>
      <button type="button" id="rail-export" class="rail-btn" aria-label="Unduh CSV" title="Unduh CSV" disabled>
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 4v11m0 0-4-4m4 4 4-4M5 19h14"/></svg>
      </button>
      <button type="button" id="rail-settings" class="rail-btn" aria-label="Pengaturan" title="Pengaturan">
        <svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M4 7h16M4 17h16"/><circle cx="9" cy="7" r="2.5" fill="var(--surface)"/><circle cx="15" cy="17" r="2.5" fill="var(--surface)"/></svg>
      </button>
    </aside>

    <main>
      <div id="banner-wrap" class="banner" role="status" hidden><span id="banner-text"></span><button type="button" id="btn-banner-settings" class="btn">Pengaturan</button></div>

      <!-- VIEW 1: RINGKASAN -->
      <section id="view-ringkasan" class="view view-enter" data-view="ringkasan" aria-label="Ringkasan penjualan">
        <div class="greet-row anim" style="--d:70ms">
          <div>
            <h1 class="page-title">Ringkasan Kasir Mini</h1>
            <p id="ov-sub" class="page-sub">Memantau transaksi dari alat Kasir Mini ESP32.</p>
          </div>
          <div class="seg" role="group" aria-label="Pilih periode laporan">
            <button type="button" class="seg-btn" data-period="today" aria-pressed="false">Hari ini</button>
            <button type="button" class="seg-btn" data-period="all" aria-pressed="true">Semua</button>
          </div>
        </div>

        <div class="bento-top">
          <div class="card hero-card anim" style="--d:130ms">
            <svg class="hero-ornament" viewBox="0 0 180 180" aria-hidden="true">
              <circle class="hero-arc" cx="120" cy="60" r="46" style="--len:290"/>
              <circle class="hero-arc" cx="120" cy="60" r="72" stroke-dasharray="10 8" style="--len:455"/>
              <circle class="hero-arc" cx="120" cy="60" r="98" opacity="0.55" style="--len:620"/>
            </svg>
            <div class="hero-top">
              <span class="hero-kicker">Omzet Lunas</span>
              <span class="hero-icon" aria-hidden="true"><svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linejoin="round"><path d="M4 7h16v10H4z"/><circle cx="12" cy="12" r="2.5"/></svg></span>
            </div>
            <div>
              <p id="omzet-value" class="hero-amount num">Rp0</p>
              <p id="omzet-sub" class="hero-caption">Memuat data transaksi...</p>
            </div>
            <div class="hero-progress-wrap">
              <div class="hero-progress-meta"><span>Rasio lunas</span><span id="ratio-label" class="num">0%</span></div>
              <div class="hero-track" aria-hidden="true"><div id="ratio-fill" class="hero-fill" style="width:0%"></div></div>
            </div>
            <div class="hero-actions">
              <button type="button" id="hero-export" class="btn btn-white" disabled>Unduh CSV</button>
              <button type="button" id="hero-refresh" class="btn btn-ghost-hero">Muat ulang</button>
            </div>
          </div>

          <div class="kpi-grid">
            <div class="card card-lift kpi-card anim" style="--d:190ms">
              <div class="kpi-head"><span class="kpi-label">Transaksi Lunas</span><span class="kpi-ico" aria-hidden="true"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12 4 4 10-10"/></svg></span></div>
              <div><p id="kpi-lunas" class="kpi-val num">0</p><p class="kpi-note">Selesai dibayar</p></div>
            </div>
            <div class="card card-lift kpi-card anim" style="--d:240ms">
              <div class="kpi-head"><span class="kpi-label">Menunggu Bayar</span><span class="kpi-ico accent" aria-hidden="true"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><circle cx="12" cy="12" r="8"/><path d="M12 8v4l2.5 2.5"/></svg></span></div>
              <div><p id="kpi-pending" class="kpi-val num">0</p><p class="kpi-note">Status pending</p></div>
            </div>
            <div class="card card-lift kpi-card anim" style="--d:290ms">
              <div class="kpi-head"><span class="kpi-label">Dibatalkan</span><span class="kpi-ico" aria-hidden="true"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"><path d="m6 6 12 12M18 6 6 18"/></svg></span></div>
              <div><p id="kpi-batal" class="kpi-val num">0</p><p class="kpi-note">Transaksi batal</p></div>
            </div>
            <div class="card card-lift kpi-card anim" style="--d:340ms">
              <div class="kpi-head"><span class="kpi-label">Rata-rata</span><span class="kpi-ico accent" aria-hidden="true"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 17l5-5 4 4 7-8"/></svg></span></div>
              <div>
                <p id="kpi-avg" class="kpi-val num">Rp0</p>
                <div class="spark-wrap" aria-hidden="true"><svg id="kpi-spark" class="spark-svg" viewBox="0 0 120 28" preserveAspectRatio="none"></svg></div>
              </div>
            </div>
          </div>

          <div class="card card-lift bento-chart anim" style="--d:270ms">
            <div class="card-head">
              <div><h2 class="card-title">Pendapatan per Menu</h2><p class="card-sub">Transaksi berstatus lunas</p></div>
              <div class="legend"><span class="legend-item"><span class="swatch food" aria-hidden="true"></span>Makanan</span><span class="legend-item"><span class="swatch drink" aria-hidden="true"></span>Minuman</span></div>
            </div>
            <div id="vchart-wrap">
              <div id="vchart" class="vchart"></div>
              <div id="vchart-labels" class="vchart-labels"></div>
            </div>
            <div id="vchart-empty" class="state-box" hidden><p class="state-title">Belum ada penjualan lunas</p><p class="state-desc">Grafik terisi otomatis setelah ada transaksi lunas.</p></div>
          </div>
        </div>

        <!-- MIDDLE SUPPORTING ROW -->
        <div class="bento-mid">
          <div class="card card-lift anim" style="--d:360ms">
            <div class="card-head">
              <div><h2 class="card-title">Top 3 Menu Terjual</h2><p class="card-sub">Peringkat berdasarkan jumlah porsi lunas</p></div>
              <button type="button" class="btn-link" data-nav="menu">Lihat 5 menu</button>
            </div>
            <div id="top3-grid" class="mini-grid"></div>
          </div>

          <div class="card card-lift anim" style="--d:420ms">
            <div class="card-head">
              <div><h2 class="card-title">Komposisi Status &amp; Kategori</h2><p class="card-sub">Ringkasan proporsi transaksi dan porsi</p></div>
            </div>
            <div class="combo-body">
              <div class="donut-box">
                <svg class="donut-svg" viewBox="0 0 120 120" aria-hidden="true">
                  <circle class="donut-bg" cx="60" cy="60" r="46"/>
                  <circle id="d-lunas" class="donut-seg" cx="60" cy="60" r="46" stroke="var(--donut-lunas)"/>
                  <circle id="d-pending" class="donut-seg" cx="60" cy="60" r="46" stroke="var(--donut-pending)"/>
                  <circle id="d-batal" class="donut-seg" cx="60" cy="60" r="46" stroke="var(--donut-batal)"/>
                </svg>
                <div class="donut-center"><span id="donut-pct" class="donut-pct num">0%</span><span class="donut-lbl">Lunas</span></div>
              </div>
              <div>
                <div class="split-meta"><strong>Makanan vs Minuman</strong><span id="ov-cat-tot" class="num">0 porsi</span></div>
                <div class="split-bar" aria-hidden="true"><div id="ov-split-food" class="split-seg food" style="width:0%"></div><div id="ov-split-drink" class="split-seg drink" style="width:0%"></div></div>
                <div class="split-meta"><span id="ov-food-lbl" class="num">Makanan 0%</span><span id="ov-drink-lbl" class="num">Minuman 0%</span></div>
                <div class="donut-legend">
                  <span class="dl-item"><span class="dl-dot" style="background:var(--donut-lunas)" aria-hidden="true"></span>Lunas <strong id="dl-lunas" class="num">0</strong></span>
                  <span class="dl-item"><span class="dl-dot" style="background:var(--donut-pending)" aria-hidden="true"></span>Pending <strong id="dl-pending" class="num">0</strong></span>
                  <span class="dl-item"><span class="dl-dot" style="background:var(--donut-batal)" aria-hidden="true"></span>Batal <strong id="dl-batal" class="num">0</strong></span>
                </div>
              </div>
            </div>
          </div>
        </div>

        <div class="bento-bottom">
          <div class="card anim" style="--d:460ms">
            <div class="card-head">
              <div><h2 id="ops-title" class="card-title">Status Koneksi &amp; Perangkat</h2><p id="ops-note" class="card-sub">Menunggu sambungan sumber data.</p></div>
              <span id="pending-badge" class="badge badge-pending num" hidden>0</span>
            </div>
            <ul id="pending-list" class="pending-list" hidden></ul>
            <dl id="ops-meta" class="meta-list">
              <div class="meta-row"><dt>Sumber aktif</dt><dd id="ov-source">Belum tersambung</dd></div>
              <div class="meta-row"><dt>Mode koneksi</dt><dd id="ov-mode">Otomatis</dd></div>
              <div class="meta-row"><dt>Sinkronisasi</dt><dd id="ov-sync" class="num">Belum ada</dd></div>
              <div class="meta-row"><dt>Transaksi terakhir</dt><dd id="ov-latest" class="num">Belum ada</dd></div>
              <div id="ov-sd-row" class="meta-row" hidden><dt>SD card ESP32</dt><dd id="ov-sd">-</dd></div>
              <div id="ov-ip-row" class="meta-row" hidden><dt>Alamat alat</dt><dd id="ov-ip" class="mono">-</dd></div>
              <div id="ov-rssi-row" class="meta-row" hidden><dt>Sinyal WiFi</dt><dd id="ov-rssi" class="num">-</dd></div>
            </dl>
            <div class="ops-actions">
              <button type="button" id="ops-btn-settings" class="btn btn-dark">Pengaturan</button>
              <button type="button" id="ops-btn-pending" class="btn" hidden>Lihat di Riwayat</button>
            </div>
          </div>

          <div class="card anim" style="--d:510ms">
            <div class="card-head">
              <div><h2 class="card-title">Aktivitas Terbaru</h2><p id="ov-trx-info" class="card-sub num">0 transaksi</p></div>
              <button type="button" class="btn-link" data-nav="riwayat">Buka penuh</button>
            </div>
            <div class="controls">
              <div class="search-box">
                <label for="ov-cari" class="sr">Cari transaksi</label>
                <svg class="search-ico ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" aria-hidden="true"><circle cx="11" cy="11" r="7"/><path d="m20 20-4-4"/></svg>
                <input id="ov-cari" class="input input-search" type="search" placeholder="Cari nomor atau menu..." autocomplete="off">
                <button type="button" id="ov-clear-search" class="clear-btn" hidden>Hapus</button>
              </div>
              <div class="filter-pills" role="tablist" aria-label="Filter status aktivitas">
                <button type="button" class="fpill" role="tab" data-filter="all" aria-selected="true">Semua <span class="fpill-cnt num" data-cnt="all">0</span></button>
                <button type="button" class="fpill" role="tab" data-filter="1" aria-selected="false">Lunas <span class="fpill-cnt num" data-cnt="1">0</span></button>
                <button type="button" class="fpill" role="tab" data-filter="0" aria-selected="false">Pending <span class="fpill-cnt num" data-cnt="0">0</span></button>
                <button type="button" class="fpill" role="tab" data-filter="2" aria-selected="false">Batal <span class="fpill-cnt num" data-cnt="2">0</span></button>
              </div>
            </div>
            <div id="ov-state-box"></div>
            <div id="ov-tbl-wrap" class="tbl-wrap" hidden><table class="tbl"><thead><tr><th scope="col">No</th><th scope="col">Waktu</th><th scope="col">Pesanan</th><th scope="col">Status</th><th scope="col">Total</th></tr></thead><tbody id="ov-tbody"></tbody></table></div>
            <ul id="ov-mcards" class="mcards" hidden></ul>
          </div>
        </div>
      </section>

      <!-- VIEW 2: RIWAYAT -->
      <section id="view-riwayat" class="view" data-view="riwayat" aria-label="Riwayat transaksi lengkap" hidden>
        <div class="greet-row anim" style="--d:60ms">
          <div><h1 class="page-title">Riwayat Transaksi</h1><p id="rw-sub" class="page-sub num">0 transaksi tercatat</p></div>
          <div style="display:flex;flex-wrap:wrap;gap:8px;align-items:center">
            <div class="seg" role="group" aria-label="Pilih periode riwayat"><button type="button" class="seg-btn" data-period="today" aria-pressed="false">Hari ini</button><button type="button" class="seg-btn" data-period="all" aria-pressed="true">Semua</button></div>
            <button type="button" id="rw-export" class="btn btn-dark" disabled>Unduh CSV</button>
          </div>
        </div>
        <div class="card anim" style="--d:130ms">
          <div class="controls">
            <div class="field">
              <label for="rw-cari" class="field-label">Cari transaksi</label>
              <div class="search-box">
                <svg class="search-ico ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" aria-hidden="true"><circle cx="11" cy="11" r="7"/><path d="m20 20-4-4"/></svg>
                <input id="rw-cari" class="input input-search" type="search" placeholder="Cari nomor atau menu..." autocomplete="off">
                <button type="button" id="rw-clear-search" class="clear-btn" hidden>Hapus</button>
              </div>
            </div>
            <div class="filter-pills" role="tablist" aria-label="Filter status riwayat">
              <button type="button" class="fpill" role="tab" data-filter="all" aria-selected="true">Semua <span class="fpill-cnt num" data-cnt="all">0</span></button>
              <button type="button" class="fpill" role="tab" data-filter="1" aria-selected="false">Lunas <span class="fpill-cnt num" data-cnt="1">0</span></button>
              <button type="button" class="fpill" role="tab" data-filter="0" aria-selected="false">Pending <span class="fpill-cnt num" data-cnt="0">0</span></button>
              <button type="button" class="fpill" role="tab" data-filter="2" aria-selected="false">Batal <span class="fpill-cnt num" data-cnt="2">0</span></button>
            </div>
          </div>
          <div id="rw-state-box"></div>
          <div id="rw-tbl-wrap" class="tbl-wrap" hidden><table class="tbl"><thead><tr><th scope="col">No</th><th scope="col">Waktu</th><th scope="col">Pesanan</th><th scope="col">Status</th><th scope="col">Total</th></tr></thead><tbody id="rw-tbody"></tbody></table></div>
          <ul id="rw-mcards" class="mcards" hidden></ul>
        </div>
      </section>

      <!-- VIEW 3: MENU -->
      <section id="view-menu" class="view" data-view="menu" aria-label="Analitik menu terjual" hidden>
        <div class="greet-row anim" style="--d:60ms">
          <div><h1 class="page-title">Menu Terjual</h1><p class="page-sub">Performa 5 menu dari transaksi berstatus lunas.</p></div>
          <div class="seg" role="group" aria-label="Pilih periode menu"><button type="button" class="seg-btn" data-period="today" aria-pressed="false">Hari ini</button><button type="button" class="seg-btn" data-period="all" aria-pressed="true">Semua</button></div>
        </div>
        <div class="menu-top">
          <div class="card hero-card anim" style="--d:130ms">
            <svg class="hero-ornament" viewBox="0 0 180 180" aria-hidden="true"><circle class="hero-arc" cx="120" cy="60" r="46" style="--len:290"/><circle class="hero-arc" cx="120" cy="60" r="76" stroke-dasharray="10 8" style="--len:480"/></svg>
            <div class="hero-top"><span class="hero-kicker">Menu Terlaris</span><span class="hero-icon" aria-hidden="true"><svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M4 19h16"/><path d="M7 16v-4M12 16V6M17 16v-8"/></svg></span></div>
            <div><p id="top-menu-name" class="hero-amount" style="font-size:clamp(1.85rem,4vw,2.6rem)">Belum ada data</p><p id="top-menu-sub" class="hero-caption">Selesaikan transaksi lunas untuk melihat menu terlaris.</p></div>
            <div class="hero-progress-wrap"><div class="hero-progress-meta"><span>Porsi dari total terjual</span><span id="top-menu-pct" class="num">0%</span></div><div class="hero-track" aria-hidden="true"><div id="top-menu-fill" class="hero-fill" style="width:0%"></div></div></div>
          </div>
          <div class="card anim" style="--d:210ms">
            <div class="card-head"><div><h2 class="card-title">Makanan vs Minuman</h2><p class="card-sub">Perbandingan porsi dan pendapatan</p></div></div>
            <div class="cat-row"><div class="cat-meta"><strong>Makanan (3 menu)</strong><span id="cat-food-val" class="num">0 porsi &middot; Rp0</span></div><div class="cat-track" aria-hidden="true"><div id="cat-food-fill" class="cat-fill" style="width:0%"></div></div></div>
            <div class="cat-row"><div class="cat-meta"><strong>Minuman (2 menu)</strong><span id="cat-drink-val" class="num">0 porsi &middot; Rp0</span></div><div class="cat-track" aria-hidden="true"><div id="cat-drink-fill" class="cat-fill drink" style="width:0%"></div></div></div>
          </div>
        </div>
        <div id="menu-cards" class="menu-cards anim" style="--d:280ms"></div>
      </section>

      <!-- VIEW 4: PERANGKAT -->
      <section id="view-perangkat" class="view" data-view="perangkat" aria-label="Status perangkat dan koneksi" hidden>
        <div class="greet-row anim" style="--d:60ms"><div><h1 class="page-title">Perangkat &amp; Koneksi</h1><p class="page-sub">Atur jalur data antara Firebase Cloud dan ESP32 Lokal.</p></div></div>
        <div class="dev-grid">
          <div class="card anim" style="--d:130ms">
            <div class="card-head"><div><h2 class="card-title">Status Sambungan &amp; ESP32</h2><p id="dev-conn-desc" class="card-sub">Menunggu informasi koneksi.</p></div></div>
            <dl class="meta-list">
              <div class="meta-row"><dt>Sumber aktif</dt><dd id="dev-source">Belum tersambung</dd></div>
              <div class="meta-row"><dt>Mode koneksi</dt><dd id="dev-mode">Otomatis</dd></div>
              <div class="meta-row"><dt>URL Firebase</dt><dd id="dev-fb" class="mono">-</dd></div>
              <div class="meta-row"><dt>Alamat ESP32</dt><dd id="dev-esp" class="mono">Belum diisi</dd></div>
              <div class="meta-row"><dt>Sinkronisasi terakhir</dt><dd id="dev-sync" class="num">Belum ada</dd></div>
              <div class="meta-row"><dt>SD card ESP32</dt><dd id="dev-sd">Hanya tampil di mode ESP32</dd></div>
              <div class="meta-row"><dt>Sinyal WiFi</dt><dd id="dev-rssi" class="num">Hanya tampil di mode ESP32</dd></div>
              <div class="meta-row"><dt>Jam NTP</dt><dd id="dev-ntp">Hanya tampil di mode ESP32</dd></div>
            </dl>
            <div class="ops-actions"><button type="button" id="dev-refresh" class="btn btn-dark">Muat ulang</button><button type="button" id="dev-toggle-poll" class="btn">Jeda pembaruan</button><button type="button" id="dev-toggle-theme" class="btn">Mode Gelap</button></div>
          </div>
          <div class="card anim" style="--d:210ms">
            <div class="card-head"><div><h2 class="card-title">Pilih Sumber Cepat</h2><p class="card-sub">Perubahan langsung disimpan di browser ini.</p></div></div>
            <button type="button" class="mode-btn" data-quick-mode="auto" aria-pressed="true"><span><strong>Otomatis</strong><small>Prioritas host saat ini, fallback ke sumber cadangan</small></span><span class="mode-pill">Rekomendasi</span></button>
            <button type="button" class="mode-btn" data-quick-mode="firebase" aria-pressed="false"><span><strong>Firebase Cloud</strong><small>Akses dari mana saja lewat internet</small></span><span class="mode-pill">Cloud</span></button>
            <button type="button" class="mode-btn" data-quick-mode="esp32" aria-pressed="false"><span><strong>ESP32 Lokal</strong><small>Langsung ke IP alat atau http://kasir.local</small></span><span class="mode-pill">Lokal</span></button>
            <div class="ops-actions"><button type="button" id="dev-open-settings" class="btn">Buka Pengaturan Lanjutan</button></div>
          </div>
        </div>
      </section>
    </main>
  </div>

  <footer class="footer">
    <div><strong id="poll-label" style="color:var(--ink)">Pembaruan otomatis aktif setiap 3 detik.</strong> <span id="footer-sync" class="num">Belum pernah sinkronisasi.</span></div>
    <button type="button" id="btn-toggle-poll" class="btn">Jeda pembaruan</button>
  </footer>
</div>

<nav class="mobile-nav" aria-label="Navigasi seluler">
  <button type="button" class="mnav-btn" data-nav="ringkasan" aria-current="page"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linejoin="round" aria-hidden="true"><rect x="3" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="3" width="7" height="7" rx="1.5"/><rect x="3" y="14" width="7" height="7" rx="1.5"/><rect x="14" y="14" width="7" height="7" rx="1.5"/></svg><span>Ringkasan</span></button>
  <button type="button" class="mnav-btn" data-nav="riwayat"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 3h12v18l-3-2-3 2-3-2-3 2V3z"/><path d="M9 8h6M9 12h4"/></svg><span>Riwayat</span></button>
  <button type="button" class="mnav-btn" data-nav="menu"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M4 19h16"/><path d="M7 16v-5M12 16V6M17 16v-8"/></svg><span>Menu</span></button>
  <button type="button" class="mnav-btn" data-nav="perangkat"><svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><path d="M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0"/><circle cx="12" cy="19" r="1.2" fill="currentColor"/></svg><span>Perangkat</span></button>
</nav>

<dialog id="modal-settings" aria-labelledby="dlg-title">
  <form id="form-settings" method="dialog" novalidate>
    <div class="dlg-head"><h2 id="dlg-title" class="dlg-title">Pengaturan Koneksi</h2><button type="button" id="btn-dlg-close" class="btn" aria-label="Tutup pengaturan">Tutup</button></div>
    <div class="dlg-body">
      <div class="field"><label for="cfg-mode" class="field-label">Mode koneksi</label><select id="cfg-mode" class="input"><option value="auto">Otomatis (prioritas host saat ini, fallback otomatis)</option><option value="firebase">Firebase Cloud saja</option><option value="esp32">ESP32 Lokal saja</option></select><p class="field-hint">Saat dibuka dari laptop/HP, mode otomatis membaca Firebase lalu beralih ke ESP32 lokal jika diisi.</p></div>
      <div class="field"><label for="cfg-firebase" class="field-label">URL Firebase Realtime Database</label><input id="cfg-firebase" class="input mono" type="url" placeholder="https://kasir-kasiran-ed9cd-default-rtdb.firebaseio.com" autocomplete="off"><p class="field-hint">Tanpa tanda garis miring (/) atau .json di akhir.</p></div>
      <div class="field"><label for="cfg-esp32" class="field-label">Alamat ESP32 Lokal (opsional)</label><input id="cfg-esp32" class="input mono" type="url" placeholder="http://192.168.43.100" autocomplete="off"><p class="field-hint">Isi IP dari Serial Monitor atau http://kasir.local jika tidak dibuka langsung dari ESP32.</p></div>
      <p id="cfg-error" class="form-err" role="alert" hidden></p>
    </div>
    <div class="dlg-foot"><button type="button" id="btn-cfg-reset" class="btn btn-left">Reset bawaan</button><button type="button" id="btn-dlg-cancel" class="btn">Batal</button><button type="submit" id="btn-cfg-save" class="btn btn-dark">Simpan &amp; sambungkan</button></div>
  </form>
</dialog>

<script>
(function(){
  'use strict';
  const DEFAULT_FIREBASE = 'https://kasir-kasiran-ed9cd-default-rtdb.firebaseio.com';
  const STORAGE_KEY = 'kasirfay_cfg_v1';
  const CANON_MENU = ['Nasi Goreng', 'Mie Ayam', 'Soto Ayam', 'Es Teh', 'Es Jeruk'];
  const SHORT_MENU = ['Nasgor', 'Mie Ayam', 'Soto', 'Es Teh', 'Es Jeruk'];
  const CANON_CAT = ['Makanan', 'Makanan', 'Makanan', 'Minuman', 'Minuman'];
  const CANON_PRICE = [15000, 12000, 13000, 5000, 6000];
  const STATUS_LABEL = ['Pending', 'Lunas', 'Batal'];
  const STATUS_CLASS = ['badge-pending', 'badge-lunas', 'badge-batal'];
  const CIRC = 2 * Math.PI * 46;
  const reduceMotion = Boolean(window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches);
  const $ = function(id){ return document.getElementById(id); };
  const esc = function(s){ return String(s == null ? '' : s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;').replace(/'/g,'&#39;'); };
  const rp = function(n){ return 'Rp' + Math.round(Number(n) || 0).toLocaleString('id-ID'); };
  const rpShort = function(n){ const v = Math.round(Number(n) || 0); return v >= 1e6 ? (v / 1e6).toFixed(1).replace('.0','') + 'jt' : v >= 1e3 ? Math.round(v / 1e3) + 'rb' : String(v); };
  const cleanUrl = function(u){ return String(u || '').trim().replace(/\/+$/, ''); };
  const isValidUrl = function(u){ try{ const p = new URL(u); return p.protocol === 'http:' || p.protocol === 'https:'; }catch(_){ return false; } };
  const loadCfg = function(){
    try{
      const p = JSON.parse(localStorage.getItem(STORAGE_KEY) || 'null');
      if(p && typeof p === 'object') return { mode: (p.mode === 'firebase' || p.mode === 'esp32') ? p.mode : 'auto', firebaseUrl: cleanUrl(p.firebaseUrl) || DEFAULT_FIREBASE, esp32Url: cleanUrl(p.esp32Url) };
    }catch(_){}
    return { mode: 'auto', firebaseUrl: DEFAULT_FIREBASE, esp32Url: '' };
  };
  const saveCfg = function(c){ try{ localStorage.setItem(STORAGE_KEY, JSON.stringify(c)); }catch(_){} };
  const isEspHost = location.protocol === 'http:' && !['localhost', '127.0.0.1', ''].includes(location.hostname);

  const state = {
    view: 'ringkasan', cfg: loadCfg(), trx: [], menu: CANON_MENU.slice(), harga: CANON_PRICE.slice(),
    source: '', fallbackNote: '', espMeta: null, lastSync: null, lastError: '',
    hasLoadedOnce: false, firstAnimated: false, lastSig: '',
    displayed: { omzet: 0, lunas: 0, pending: 0, batal: 0, avg: 0 }, rafs: {},
    loading: false, pollingPaused: false, period: 'all', statusFilter: 'all', search: '', timerId: null, lastTrigger: null
  };

  function animateValue(key, elId, target, fmt){
    const el = $(elId);
    if(!el) return;
    const end = Math.round(Number(target) || 0);
    if(state.rafs[key]){ cancelAnimationFrame(state.rafs[key]); delete state.rafs[key]; }
    if(reduceMotion || !state.hasLoadedOnce){ state.displayed[key] = end; el.textContent = fmt(end); return; }
    const start = state.displayed[key] || 0;
    if(start === end){ el.textContent = fmt(end); return; }
    const dur = state.firstAnimated ? 420 : 720, t0 = performance.now();
    (function tick(now){
      const p = Math.min(1, (now - t0) / dur);
      const val = Math.round(start + (end - start) * (1 - Math.pow(1 - p, 3)));
      state.displayed[key] = val; el.textContent = fmt(val);
      if(p < 1) state.rafs[key] = requestAnimationFrame(tick);
      else { state.displayed[key] = end; delete state.rafs[key]; }
    })(t0);
  }

  const localDateKey = function(ms){ const d = new Date(ms); return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' + String(d.getDate()).padStart(2, '0'); };
  const formatTime = function(ms){ if(!ms || ms <= 0) return 'Jam belum sinkron'; const d = new Date(ms); return isNaN(d.getTime()) ? 'Jam belum sinkron' : d.toLocaleString('id-ID', { day: 'numeric', month: 'short', hour: '2-digit', minute: '2-digit' }); };
  const formatClock = function(d){ return d.toLocaleTimeString('id-ID', { hour: '2-digit', minute: '2-digit', second: '2-digit' }); };
  const statusCode = function(r){ if(typeof r === 'number') return (r === 1 || r === 2) ? r : 0; const s = String(r || '').toUpperCase(); return s[0] === 'L' ? 1 : s[0] === 'B' ? 2 : 0; };

  function normalizeFirebase(data){
    const list = [];
    if(data && typeof data === 'object'){
      Object.keys(data).forEach(function(k){
        const t = data[k]; if(!t || typeof t !== 'object') return;
        const qty = [0,0,0,0,0], extras = [];
        if(t.item && typeof t.item === 'object'){
          Object.keys(t.item).forEach(function(n){
            const c = Number(t.item[n]) || 0; if(c <= 0) return;
            const i = CANON_MENU.findIndex(function(m){ return m.toLowerCase() === n.trim().toLowerCase(); });
            if(i >= 0) qty[i] += c; else extras.push({ name: n, qty: c });
          });
        }
        const rw = Number(t.waktu) || 0, rk = Number(t.waktuKirim) || 0;
        const wMs = rw > 0 ? (rw > 1e12 ? rw : rw * 1000) : (rk > 0 ? (rk > 1e12 ? rk : rk * 1000) : 0);
        list.push({ id: k, no: Number(t.no) || 0, waktuMs: wMs, total: Number(t.total) || 0, status: statusCode(t.status), qty: qty, extras: extras });
      });
    }
    list.sort(function(a, b){ return (b.waktuMs - a.waktuMs) || (b.no - a.no); });
    return { trx: list, menu: CANON_MENU.slice(), harga: CANON_PRICE.slice(), espMeta: null };
  }

  function normalizeEsp(data){
    if(!data || typeof data !== 'object' || !Array.isArray(data.trx)) throw new Error('Format data dari ESP32 tidak sesuai.');
    const menu = (Array.isArray(data.menu) && data.menu.length === 5) ? data.menu.map(String) : CANON_MENU.slice();
    const harga = (Array.isArray(data.harga) && data.harga.length === 5) ? data.harga.map(function(v){ return Number(v) || 0; }) : CANON_PRICE.slice();
    const list = [];
    data.trx.forEach(function(t, i){
      if(!t || typeof t !== 'object') return;
      const qty = [0,0,0,0,0]; if(Array.isArray(t.qty)) for(let k = 0; k < 5; k++) qty[k] = Number(t.qty[k]) || 0;
      const rw = Number(t.waktu) || 0;
      list.push({ id: 'esp-' + (t.no || i), no: Number(t.no) || 0, waktuMs: rw > 0 ? (rw > 1e12 ? rw : rw * 1000) : 0, total: Number(t.total) || 0, status: statusCode(t.status), qty: qty, extras: [] });
    });
    list.sort(function(a, b){ return (b.waktuMs - a.waktuMs) || (b.no - a.no); });
    return { trx: list, menu: menu, harga: harga, espMeta: { sd: Boolean(data.sd), ip: data.ip ? String(data.ip) : '', rssi: typeof data.rssi === 'number' ? data.rssi : null, jamSinkron: Boolean(data.jamSinkron) } };
  }

  async function fetchJson(url, ms){
    const ctrl = new AbortController(), tid = setTimeout(function(){ ctrl.abort(); }, ms);
    try{
      const res = await fetch(url, { cache: 'no-store', signal: ctrl.signal });
      if(!res.ok) throw new Error((res.status === 401 || res.status === 403) ? ('Akses ditolak (HTTP ' + res.status + '). Cek aturan Firebase RTDB.') : ('Server menjawab HTTP ' + res.status + '.'));
      return await res.json();
    }catch(err){ throw (err && err.name === 'AbortError') ? new Error('Waktu tunggu habis (' + Math.round(ms / 1000) + ' detik).') : err; }
    finally{ clearTimeout(tid); }
  }

  const espUrl = function(){ return state.cfg.esp32Url ? cleanUrl(state.cfg.esp32Url) + '/data' : (isEspHost ? '/data' : ''); };
  const fbUrl = function(){ const b = cleanUrl(state.cfg.firebaseUrl).replace(/\.json$/i, ''); return b ? b + '/transaksi.json' : ''; };
  const getEsp = async function(){ const u = espUrl(); if(!u) throw new Error('Alamat ESP32 lokal belum diisi.'); return { source: 'ESP32 Lokal', data: normalizeEsp(await fetchJson(u, 4000)) }; };
  const getFb = async function(){ const u = fbUrl(); if(!u) throw new Error('URL Firebase belum diisi.'); return { source: 'Firebase', data: normalizeFirebase(await fetchJson(u, 6000)) }; };

  async function muat(){
    if(state.loading) return;
    state.loading = true; state.fallbackNote = '';
    const btn = $('btn-refresh'); btn.disabled = true; btn.classList.add('is-loading');
    if(!state.hasLoadedOnce) render();
    try{
      let res = null, m = state.cfg.mode;
      if(m === 'firebase') res = await getFb();
      else if(m === 'esp32') res = await getEsp();
      else if(isEspHost){
        try{ res = await getEsp(); }catch(e1){ try{ res = await getFb(); state.fallbackNote = 'ESP32 lokal tidak merespons. Menampilkan data dari Firebase.'; }catch(e2){ throw new Error('ESP32 lokal: ' + e1.message + ' | Firebase: ' + e2.message); } }
      }else{
        try{ res = await getFb(); }catch(e1){
          if(espUrl()){ try{ res = await getEsp(); state.fallbackNote = 'Firebase tidak merespons. Menampilkan data dari ESP32 lokal.'; }catch(e2){ throw new Error('Firebase: ' + e1.message + ' | ESP32 lokal: ' + e2.message); } }
          else throw new Error('Firebase: ' + e1.message + ' Isi alamat ESP32 lokal di Pengaturan untuk mode offline.');
        }
      }
      state.trx = res.data.trx; state.menu = res.data.menu; state.harga = res.data.harga; state.espMeta = res.data.espMeta;
      state.source = res.source; state.lastSync = new Date(); state.lastError = ''; state.hasLoadedOnce = true;
    }catch(err){ state.lastError = (err && err.message) ? err.message : 'Periksa koneksi WiFi atau URL sumber data.'; if(!state.hasLoadedOnce) state.source = ''; }
    finally{ state.loading = false; btn.disabled = false; btn.classList.remove('is-loading'); render(); }
  }

  function itemEntries(t){
    const arr = [];
    for(let k = 0; k < 5; k++) if(t.qty[k] > 0) arr.push({ name: state.menu[k], qty: t.qty[k] });
    if(t.extras && t.extras.length) t.extras.forEach(function(e){ arr.push(e); });
    return arr;
  }
  const itemText = function(t){ const a = itemEntries(t); return a.length ? a.map(function(x){ return x.name + ' x' + x.qty; }).join(', ') : 'Tanpa rincian item'; };
  const tagsHtml = function(t){ const a = itemEntries(t); return a.length ? '<div class="tags">' + a.map(function(x){ return '<span class="tag">' + esc(x.name) + ' &times;' + esc(x.qty) + '</span>'; }).join('') + '</div>' : '<span class="tag">Tanpa rincian</span>'; };
  const periodTrx = function(){ if(state.period === 'all') return state.trx; const tk = localDateKey(Date.now()); return state.trx.filter(function(t){ return t.waktuMs > 0 && localDateKey(t.waktuMs) === tk; }); };
  const filterTrx = function(list){
    const q = state.search.trim().toLowerCase();
    return list.filter(function(t){ return (state.statusFilter === 'all' || String(t.status) === state.statusFilter) && (!q || ('#' + t.no + ' ' + itemText(t) + ' ' + STATUS_LABEL[t.status]).toLowerCase().indexOf(q) >= 0); });
  };
  const modeLabel = function(){ return state.cfg.mode === 'firebase' ? 'Firebase saja' : state.cfg.mode === 'esp32' ? 'ESP32 lokal saja' : 'Otomatis'; };
  const rssiText = function(d){ return d + ' dBm (' + (d >= -60 ? 'Kuat' : d >= -75 ? 'Sedang' : 'Lemah') + ')'; };
  const foodIcon = '<svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M4 12h16a8 8 0 0 1-16 0z"/><path d="M9 7v2M12 6v3M15 7v2"/></svg>';
  const drinkIcon = '<svg class="ico-sm" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 7h12l-1.5 13h-9L6 7z"/><path d="M12 7l2-4"/></svg>';

  function stateBoxHtml(filtEmpty){
    if(!state.hasLoadedOnce && state.loading) return '<div class="state-box" role="status"><p class="state-title">Memuat transaksi...</p><p class="state-desc">Menghubungi sumber data Kasir Mini.</p></div>';
    if(!state.hasLoadedOnce && state.lastError) return '<div class="state-box err" role="alert"><p class="state-title">Gagal memuat data</p><p class="state-desc">' + esc(state.lastError) + '</p><div class="state-actions"><button type="button" class="btn btn-dark" data-action="retry">Coba lagi</button><button type="button" class="btn" data-action="settings">Pengaturan</button></div></div>';
    if(state.trx.length === 0) return '<div class="state-box"><p class="state-title">Belum ada transaksi tercatat</p><p class="state-desc">Buat pesanan di alat Kasir Mini lalu tekan Selesai untuk mulai memantau.</p></div>';
    if(filtEmpty) return '<div class="state-box"><p class="state-title">Tidak ada transaksi yang cocok</p><p class="state-desc">Ubah kata pencarian atau filter status.</p><div class="state-actions"><button type="button" class="btn" data-action="reset-filter">Reset filter</button></div></div>';
    return '';
  }

  function renderSparkline(lunasList, enter){
    const svg = $('kpi-spark');
    const chron = lunasList.slice().sort(function(a, b){ return (a.waktuMs - b.waktuMs) || (a.no - b.no); });
    if(chron.length === 0){
      svg.innerHTML = '<line x1="0" y1="22" x2="120" y2="22" stroke="var(--border)" stroke-width="2" stroke-dasharray="4 4"/>';
      return;
    }
    if(chron.length === 1){
      svg.innerHTML = '<line x1="0" y1="16" x2="120" y2="16" stroke="var(--spark-stroke)" stroke-width="2" stroke-opacity="0.35"/><circle class="spark-dot" cx="60" cy="16" r="3.5"/>';
      return;
    }
    const vals = chron.map(function(t){ return t.total; });
    const min = Math.min.apply(null, vals), max = Math.max.apply(null, vals), span = Math.max(1, max - min);
    const pts = vals.map(function(v, i){
      const x = Math.round((i / (vals.length - 1)) * 116) + 2;
      const y = Math.round(23 - ((v - min) / span) * 18);
      return [x, y];
    });
    const d = pts.map(function(p, i){ return (i ? 'L' : 'M') + p[0] + ' ' + p[1]; }).join(' ');
    const area = d + ' L' + pts[pts.length - 1][0] + ' 27 L' + pts[0][0] + ' 27 Z';
    const last = pts[pts.length - 1];
    svg.innerHTML = '<path class="spark-area" d="' + area + '"/><path class="spark-line' + (enter ? ' draw-line' : '') + '" d="' + d + '" style="--len:240"/><circle class="spark-dot" cx="' + last[0] + '" cy="' + last[1] + '" r="3"/>';
  }

  function renderDonut(lunasN, pendingN, batalN){
    const total = lunasN + pendingN + batalN;
    const pct = total ? Math.round((lunasN / total) * 100) : 0;
    $('donut-pct').textContent = pct + '%';
    $('dl-lunas').textContent = String(lunasN);
    $('dl-pending').textContent = String(pendingN);
    $('dl-batal').textContent = String(batalN);
    const segs = [['d-lunas', lunasN], ['d-pending', pendingN], ['d-batal', batalN]];
    let offset = 0;
    segs.forEach(function(pair){
      const el = $(pair[0]), len = total ? (pair[1] / total) * CIRC : 0;
      el.style.strokeDasharray = (len > 0 ? len.toFixed(2) : '0') + ' ' + CIRC.toFixed(2);
      el.style.strokeDashoffset = (-offset).toFixed(2);
      el.style.opacity = len > 0 ? '1' : '0';
      offset += len;
    });
  }

  function renderHistory(prefix, list, enter, maxRows){
    const box = $(prefix + '-state-box'), wrap = $(prefix + '-tbl-wrap'), tbody = $(prefix + '-tbody'), cards = $(prefix + '-mcards');
    const msg = stateBoxHtml(list.length === 0);
    if(msg){ box.innerHTML = msg; box.hidden = false; wrap.hidden = true; cards.hidden = true; return; }
    const show = maxRows ? list.slice(0, maxRows) : list;
    box.hidden = true; box.innerHTML = ''; wrap.hidden = false; cards.hidden = false;
    tbody.innerHTML = show.map(function(t, i){
      const c = (enter && i < 10) ? ' class="enter-row" style="--d:' + (i * 40) + 'ms"' : '';
      return '<tr' + c + '><td class="mono" style="font-weight:700">#' + esc(t.no) + '</td><td class="num" style="color:var(--ink-2);white-space:nowrap">' + esc(formatTime(t.waktuMs)) + '</td><td>' + tagsHtml(t) + '</td><td><span class="badge ' + STATUS_CLASS[t.status] + '">' + STATUS_LABEL[t.status] + '</span></td><td class="num" style="font-weight:700;white-space:nowrap">' + esc(rp(t.total)) + '</td></tr>';
    }).join('');
    cards.innerHTML = show.map(function(t, i){
      return '<li class="mcard st-' + t.status + ((enter && i < 10) ? ' enter-row' : '') + '" style="--d:' + (i * 40) + 'ms"><div class="mcard-row"><span class="mono" style="font-weight:700">#' + esc(t.no) + '</span><span class="badge ' + STATUS_CLASS[t.status] + '">' + STATUS_LABEL[t.status] + '</span></div>' + tagsHtml(t) + '<div class="mcard-foot"><span class="num" style="font-size:0.8125rem;color:var(--ink-2)">' + esc(formatTime(t.waktuMs)) + '</span><strong class="num">' + esc(rp(t.total)) + '</strong></div></li>';
    }).join('');
  }

  function replayAllAnim(){
    if(reduceMotion) return;
    const active = $('view-' + state.view);
    if(!active) return;
    active.classList.remove('view-enter'); void active.offsetWidth; active.classList.add('view-enter');
    active.querySelectorAll('.grow-y,.grow-x,.draw-line,.enter-row').forEach(function(el){ el.style.animation = 'none'; void el.offsetWidth; el.style.animation = ''; });
    if(state.view === 'ringkasan'){ state.displayed.omzet = 0; state.displayed.lunas = 0; state.displayed.avg = 0; state.firstAnimated = false; state.lastSig = ''; render(); }
  }

  function setView(v){
    if(v === state.view) return;
    state.view = v;
    document.querySelectorAll('.view').forEach(function(sec){ sec.hidden = sec.getAttribute('data-view') !== v; });
    document.querySelectorAll('button[data-nav]').forEach(function(btn){
      if(btn.classList.contains('btn-link')) return;
      if(btn.getAttribute('data-nav') === v) btn.setAttribute('aria-current', 'page'); else btn.removeAttribute('aria-current');
    });
    if(!reduceMotion){
      const active = $('view-' + v);
      active.classList.remove('view-enter'); void active.offsetWidth; active.classList.add('view-enter');
      active.querySelectorAll('.grow-y,.grow-x,.draw-line,.enter-row').forEach(function(el){ el.style.animation = 'none'; void el.offsetWidth; el.style.animation = ''; });
    }
    window.scrollTo({ top: 0, behavior: reduceMotion ? 'auto' : 'smooth' });
  }

  function render(){
    const dot = $('conn-dot'), ct = $('conn-text'); dot.className = 'dot';
    if(!state.hasLoadedOnce && state.loading) ct.textContent = 'Memuat...';
    else if(state.lastError && !state.hasLoadedOnce){ dot.classList.add('err'); ct.textContent = 'Terputus'; }
    else if(state.lastError && state.hasLoadedOnce){ dot.classList.add('warn'); ct.textContent = state.source + ' (gagal muat)'; }
    else if(state.fallbackNote){ dot.classList.add('warn'); ct.textContent = state.source + ' (fallback)'; }
    else if(state.source){ dot.classList.add('ok'); ct.textContent = 'Terhubung: ' + state.source; }
    else ct.textContent = 'Menunggu';

    const banner = $('banner-wrap');
    if(state.fallbackNote){ banner.hidden = false; $('banner-text').textContent = state.fallbackNote; }
    else if(state.lastError && state.hasLoadedOnce){ banner.hidden = false; $('banner-text').textContent = 'Pembaruan terakhir gagal: ' + state.lastError; }
    else banner.hidden = true;

    document.querySelectorAll('[data-period]').forEach(function(b){ b.setAttribute('aria-pressed', String(b.getAttribute('data-period') === state.period)); });
    document.querySelectorAll('[data-filter]').forEach(function(b){ b.setAttribute('aria-selected', String(b.getAttribute('data-filter') === state.statusFilter)); });
    document.querySelectorAll('[data-quick-mode]').forEach(function(b){ b.setAttribute('aria-pressed', String(b.getAttribute('data-quick-mode') === state.cfg.mode)); });
    $('ov-clear-search').hidden = state.search.length === 0;
    $('rw-clear-search').hidden = state.search.length === 0;

    const pTrx = periodTrx();
    const lunas = pTrx.filter(function(t){ return t.status === 1; });
    const pending = pTrx.filter(function(t){ return t.status === 0; });
    const batal = pTrx.filter(function(t){ return t.status === 2; });
    const omzet = lunas.reduce(function(s, t){ return s + t.total; }, 0);
    const avg = lunas.length ? Math.round(omzet / lunas.length) : 0;
    const ratio = pTrx.length ? Math.round((lunas.length / pTrx.length) * 100) : 0;

    animateValue('omzet', 'omzet-value', omzet, rp);
    animateValue('lunas', 'kpi-lunas', lunas.length, String);
    animateValue('pending', 'kpi-pending', pending.length, String);
    animateValue('batal', 'kpi-batal', batal.length, String);
    animateValue('avg', 'kpi-avg', avg, rp);

    $('ratio-label').textContent = ratio + '%';
    $('ratio-fill').style.width = ratio + '%';
    if(!state.firstAnimated && state.hasLoadedOnce) $('ratio-fill').classList.add('grow-x');

    $('ov-sub').textContent = state.source ? ('Sumber aktif: ' + state.source + ' (' + modeLabel() + ')') : 'Memantau transaksi dari alat Kasir Mini ESP32.';
    const unsynced = state.trx.filter(function(t){ return !t.waktuMs; }).length;
    $('omzet-sub').textContent = !state.hasLoadedOnce && state.loading ? 'Memuat data transaksi...' : state.period === 'today' ? (lunas.length + ' dari ' + pTrx.length + ' transaksi hari ini' + (unsynced ? ' (' + unsynced + ' tanpa jam)' : '')) : (lunas.length + ' dari ' + pTrx.length + ' transaksi tercatat');

    const syncTxt = state.lastSync ? formatClock(state.lastSync) : 'Belum ada';
    const latestTxt = state.trx.length ? ('#' + state.trx[0].no + ' · ' + formatTime(state.trx[0].waktuMs)) : 'Belum ada';
    $('ov-source').textContent = state.source || 'Belum tersambung'; $('ov-mode').textContent = modeLabel(); $('ov-sync').textContent = syncTxt; $('ov-latest').textContent = latestTxt;
    $('dev-source').textContent = state.source || 'Belum tersambung'; $('dev-mode').textContent = modeLabel(); $('dev-fb').textContent = cleanUrl(state.cfg.firebaseUrl);
    $('dev-esp').textContent = cleanUrl(state.cfg.esp32Url) || (isEspHost ? location.origin : 'Belum diisi'); $('dev-sync').textContent = syncTxt;
    $('dev-conn-desc').textContent = state.source ? ('Tersambung aktif ke ' + state.source + '.') : (state.lastError || 'Menunggu sambungan sumber data.');
    if(state.espMeta){
      const sdTxt = state.espMeta.sd ? 'Aktif (tersimpan ke file)' : 'Belum terpasang (RAM)';
      const rssiTxt = typeof state.espMeta.rssi === 'number' ? rssiText(state.espMeta.rssi) : '-';
      $('ov-sd-row').hidden = false; $('ov-sd').textContent = sdTxt;
      $('ov-ip-row').hidden = !state.espMeta.ip; $('ov-ip').textContent = state.espMeta.ip || '-';
      $('ov-rssi-row').hidden = typeof state.espMeta.rssi !== 'number'; $('ov-rssi').textContent = rssiTxt;
      $('dev-sd').textContent = sdTxt; $('dev-rssi').textContent = rssiTxt; $('dev-ntp').textContent = state.espMeta.jamSinkron ? 'Tersinkron (WIB)' : 'Belum sinkron';
    }else{
      $('ov-sd-row').hidden = true; $('ov-ip-row').hidden = true; $('ov-rssi-row').hidden = true;
      $('dev-sd').textContent = 'Hanya tampil di mode ESP32'; $('dev-rssi').textContent = 'Hanya tampil di mode ESP32'; $('dev-ntp').textContent = 'Hanya tampil di mode ESP32';
    }

    const dis = pTrx.length === 0;
    $('hero-export').disabled = dis; $('rw-export').disabled = dis; $('rail-export').disabled = dis;
    $('poll-label').textContent = state.pollingPaused ? 'Pembaruan otomatis dijeda.' : 'Pembaruan otomatis aktif setiap 3 detik.';
    $('footer-sync').textContent = state.lastSync ? ('Sinkronisasi: ' + syncTxt) : 'Belum pernah sinkronisasi.';
    const pTxt = state.pollingPaused ? 'Lanjutkan pembaruan' : 'Jeda pembaruan';
    $('btn-toggle-poll').textContent = pTxt; $('dev-toggle-poll').textContent = pTxt;

    document.querySelectorAll('[data-cnt="all"]').forEach(function(e){ e.textContent = String(pTrx.length); });
    document.querySelectorAll('[data-cnt="1"]').forEach(function(e){ e.textContent = String(lunas.length); });
    document.querySelectorAll('[data-cnt="0"]').forEach(function(e){ e.textContent = String(pending.length); });
    document.querySelectorAll('[data-cnt="2"]').forEach(function(e){ e.textContent = String(batal.length); });

    const filtered = filterTrx(pTrx);
    $('ov-trx-info').textContent = filtered.length + ' transaksi';
    $('rw-sub').textContent = filtered.length + ' transaksi ditampilkan';

    const sig = JSON.stringify({ h: state.hasLoadedOnce, l: state.loading, e: state.hasLoadedOnce ? '' : state.lastError, s: state.source, p: state.period, f: state.statusFilter, q: state.search, em: state.espMeta, t: state.trx });
    const firstEnter = state.hasLoadedOnce && !state.firstAnimated;
    if(sig === state.lastSig && !firstEnter) return;
    state.lastSig = sig;

    renderSparkline(lunas, firstEnter);
    renderDonut(lunas.length, pending.length, batal.length);

    // Pending / Ops card
    const pList = $('pending-list'), pBadge = $('pending-badge'), opsMeta = $('ops-meta'), btnP = $('ops-btn-pending');
    if(pending.length > 0){
      $('ops-title').textContent = 'Menunggu Pembayaran';
      $('ops-note').textContent = 'Tahan tombol Selesai 2 detik di alat untuk menandai lunas.';
      pBadge.hidden = false; pBadge.textContent = pending.length + ' aktif'; pList.hidden = false; opsMeta.hidden = true; btnP.hidden = false;
      pList.innerHTML = pending.slice(0, 3).map(function(t, i){
        return '<li class="pending-item' + (firstEnter ? ' enter-row' : '') + '" style="--d:' + (i * 55) + 'ms"><div class="pending-main"><div style="display:flex;gap:8px;align-items:baseline;flex-wrap:wrap"><span class="pending-no mono">#' + esc(t.no) + '</span><span class="pending-time num">' + esc(formatTime(t.waktuMs)) + '</span></div>' + tagsHtml(t) + '</div><div class="pending-total num">' + esc(rp(t.total)) + '</div></li>';
      }).join('');
    }else{
      $('ops-title').textContent = 'Status Koneksi & Perangkat';
      $('ops-note').textContent = state.hasLoadedOnce ? 'Tidak ada pesanan yang menunggu pembayaran.' : 'Menunggu sambungan sumber data.';
      pBadge.hidden = true; pList.hidden = true; opsMeta.hidden = false; btnP.hidden = true;
    }

    // Menu aggregations
    const qtyArr = [0,0,0,0,0], revArr = [0,0,0,0,0];
    let grandQty = 0, foodQty = 0, foodRev = 0, drinkQty = 0, drinkRev = 0;
    lunas.forEach(function(t){
      for(let k = 0; k < 5; k++){
        const q = t.qty[k] || 0, r = q * (state.harga[k] || CANON_PRICE[k]);
        qtyArr[k] += q; revArr[k] += r; grandQty += q;
        if(k < 3){ foodQty += q; foodRev += r; } else { drinkQty += q; drinkRev += r; }
      }
    });
    const maxRev = Math.max.apply(null, revArr.concat([0])), maxQty = Math.max.apply(null, qtyArr.concat([0]));
    const fPct = grandQty ? Math.round((foodQty / grandQty) * 100) : 0;
    const dPct = grandQty ? (100 - fPct) : 0;
    $('ov-cat-tot').textContent = grandQty + ' porsi';
    $('ov-split-food').style.width = fPct + '%'; $('ov-split-drink').style.width = dPct + '%';
    $('ov-food-lbl').textContent = 'Makanan ' + fPct + '%'; $('ov-drink-lbl').textContent = 'Minuman ' + dPct + '%';
    if(firstEnter){ $('ov-split-food').classList.add('grow-x'); $('ov-split-drink').classList.add('grow-x'); }

    // Capsule-Track Vertical Bar Chart
    if(maxRev === 0){
      $('vchart-wrap').hidden = true; $('vchart-empty').hidden = false;
    }else{
      $('vchart-wrap').hidden = false; $('vchart-empty').hidden = true;
      $('vchart').innerHTML = revArr.map(function(v, k){
        const pct = v > 0 ? Math.max(12, Math.round((v / maxRev) * 100)) : 0;
        const bar = v > 0 ? '<div class="vbar-bar' + (k >= 3 ? ' drink' : '') + (firstEnter ? ' grow-y' : '') + '" style="height:' + pct + '%;--d:' + (150 + k * 80) + 'ms" title="' + esc(state.menu[k]) + ': ' + esc(rp(v)) + ' (' + qtyArr[k] + ' porsi)"></div>' : '';
        return '<div class="vbar-col"><span class="vbar-val num">' + (v > 0 ? rpShort(v) : '0') + '</span><div class="vbar-track">' + bar + '</div></div>';
      }).join('');
      $('vchart-labels').innerHTML = SHORT_MENU.map(function(lbl, k){ return '<span class="vbar-lbl">' + esc(lbl) + '<span class="vbar-qty num">' + qtyArr[k] + 'x</span></span>'; }).join('');
    }

    // Ranked menus
    const ranked = [0,1,2,3,4].map(function(k){ return { idx: k, name: state.menu[k], cat: CANON_CAT[k], price: state.harga[k] || CANON_PRICE[k], qty: qtyArr[k], rev: revArr[k] }; }).sort(function(a, b){ return b.qty - a.qty || b.rev - a.rev || a.idx - b.idx; });

    // Top 3 nested mini-cards on Overview
    $('top3-grid').innerHTML = ranked.slice(0, 3).map(function(m, i){
      const isTop = i === 0 && m.qty > 0;
      return '<div class="mini-card' + (isTop ? ' top' : '') + (firstEnter ? ' enter-row' : '') + '" style="--d:' + (180 + i * 65) + 'ms">' +
        '<div class="mini-top"><span class="mini-ico">' + (m.idx < 3 ? foodIcon : drinkIcon) + '</span><span class="mini-rank">#' + (i + 1) + '</span></div>' +
        '<div><p class="mini-name">' + esc(m.name) + '</p><div class="mini-meta num"><strong>' + m.qty + ' porsi</strong><span>' + esc(rpShort(m.rev)) + '</span></div></div>' +
      '</div>';
    }).join('');

    // Menu View
    if(grandQty > 0){
      const top = ranked[0], tPct = Math.round((top.qty / grandQty) * 100);
      $('top-menu-name').textContent = top.name;
      $('top-menu-sub').textContent = top.qty + ' porsi terjual · ' + rp(top.rev) + ' (' + top.cat + ')';
      $('top-menu-pct').textContent = tPct + '%'; $('top-menu-fill').style.width = tPct + '%';
      if(firstEnter) $('top-menu-fill').classList.add('grow-x');
    }else{
      $('top-menu-name').textContent = 'Belum ada data'; $('top-menu-sub').textContent = 'Selesaikan transaksi lunas untuk melihat menu terlaris.';
      $('top-menu-pct').textContent = '0%'; $('top-menu-fill').style.width = '0%';
    }
    $('cat-food-val').textContent = foodQty + ' porsi · ' + rp(foodRev);
    $('cat-drink-val').textContent = drinkQty + ' porsi · ' + rp(drinkRev);
    $('cat-food-fill').style.width = fPct + '%'; $('cat-drink-fill').style.width = dPct + '%';
    if(firstEnter){ $('cat-food-fill').classList.add('grow-x'); $('cat-drink-fill').classList.add('grow-x'); }
    $('menu-cards').innerHTML = ranked.map(function(m, i){
      const isTop = i === 0 && m.qty > 0, pct = maxQty > 0 ? Math.round((m.qty / maxQty) * 100) : 0, sh = grandQty > 0 ? Math.round((m.qty / grandQty) * 100) : 0;
      return '<div class="card card-lift mitem-card' + (isTop ? ' is-top' : '') + (firstEnter ? ' enter-row' : '') + '" style="--d:' + (i * 60) + 'ms"><div class="mitem-head"><div style="display:flex;align-items:center;gap:10px"><span class="mitem-rank">' + String(i + 1).padStart(2, '0') + '</span><div><strong style="display:block">' + esc(m.name) + '</strong><span class="mitem-price">' + esc(m.cat) + ' · ' + esc(rp(m.price)) + '</span></div></div>' + (isTop ? '<span class="badge badge-pending">Terlaris</span>' : '') + '</div><div class="mitem-stats"><span class="mitem-qty num">' + m.qty + ' porsi</span><span class="mitem-sub num">' + esc(rp(m.rev)) + (grandQty ? ' (' + sh + '%)' : '') + '</span></div><div class="cat-track" aria-hidden="true"><div class="cat-fill' + (m.idx >= 3 ? ' drink' : '') + (firstEnter ? ' grow-x' : '') + '" style="width:' + pct + '%;--d:' + (120 + i * 70) + 'ms"></div></div></div>';
    }).join('');

    renderHistory('ov', filtered, firstEnter, 6);
    renderHistory('rw', filtered, firstEnter, 0);
    if(firstEnter) state.firstAnimated = true;
  }

  function startPoll(){ stopPoll(); if(!state.pollingPaused) state.timerId = setInterval(function(){ if(!document.hidden && !state.pollingPaused) muat(); }, 3000); }
  function stopPoll(){ if(state.timerId){ clearInterval(state.timerId); state.timerId = null; } }
  function csvCell(v){ const s = String(v == null ? '' : v); return /[",\n\r]/.test(s) ? '"' + s.replace(/"/g, '""') + '"' : s; }
  function unduhCsv(){
    const list = filterTrx(periodTrx()); if(!list.length) return;
    const rows = [['No', 'Waktu', 'Status', 'Pesanan', 'Total']];
    list.forEach(function(t){ rows.push([t.no, formatTime(t.waktuMs), STATUS_LABEL[t.status], itemText(t), t.total]); });
    const url = URL.createObjectURL(new Blob([rows.map(function(r){ return r.map(csvCell).join(','); }).join('\r\n')], { type: 'text/csv;charset=utf-8;' }));
    const a = document.createElement('a'); a.href = url; a.download = 'kasir-mini-' + localDateKey(Date.now()) + '.csv';
    document.body.appendChild(a); a.click(); document.body.removeChild(a); setTimeout(function(){ URL.revokeObjectURL(url); }, 1000);
  }
  function openSettings(trigger, hint){
    state.lastTrigger = trigger || document.activeElement;
    $('cfg-mode').value = state.cfg.mode; $('cfg-firebase').value = state.cfg.firebaseUrl; $('cfg-esp32').value = state.cfg.esp32Url;
    const err = $('cfg-error'); if(hint){ err.textContent = hint; err.hidden = false; } else { err.textContent = ''; err.hidden = true; }
    const dlg = $('modal-settings'); if(typeof dlg.showModal === 'function') dlg.showModal(); else dlg.setAttribute('open', ''); $('cfg-mode').focus();
  }
  function closeSettings(){ const dlg = $('modal-settings'); if(typeof dlg.close === 'function' && dlg.open) dlg.close(); else dlg.removeAttribute('open'); if(state.lastTrigger && state.lastTrigger.focus) state.lastTrigger.focus(); }
  function setSearch(val){ state.search = val; if($('ov-cari').value !== val) $('ov-cari').value = val; if($('rw-cari').value !== val) $('rw-cari').value = val; render(); }

  $('brand-replay').addEventListener('click', replayAllAnim);
  document.querySelectorAll('[data-nav]').forEach(function(b){ b.addEventListener('click', function(){ setView(b.getAttribute('data-nav')); }); });
  document.querySelectorAll('[data-period]').forEach(function(b){ b.addEventListener('click', function(){ state.period = b.getAttribute('data-period'); render(); }); });
  document.querySelectorAll('[data-filter]').forEach(function(b){ b.addEventListener('click', function(){ state.statusFilter = b.getAttribute('data-filter'); render(); }); });
  document.querySelectorAll('[data-quick-mode]').forEach(function(b){
    b.addEventListener('click', function(){
      const m = b.getAttribute('data-quick-mode');
      if(m === 'esp32' && !espUrl()){ openSettings(b, 'Masukkan alamat ESP32 lokal (contoh: http://192.168.43.100).'); $('cfg-mode').value = 'esp32'; return; }
      state.cfg = { mode: m, firebaseUrl: state.cfg.firebaseUrl, esp32Url: state.cfg.esp32Url }; saveCfg(state.cfg);
      state.hasLoadedOnce = false; state.firstAnimated = false; state.lastSig = ''; state.lastError = ''; muat();
    });
  });
  ['ov-cari', 'rw-cari'].forEach(function(id){ $(id).addEventListener('input', function(e){ setSearch(e.target.value); }); });
  $('ov-clear-search').addEventListener('click', function(){ setSearch(''); $('ov-cari').focus(); });
  $('rw-clear-search').addEventListener('click', function(){ setSearch(''); $('rw-cari').focus(); });
  ['btn-refresh', 'hero-refresh', 'dev-refresh'].forEach(function(id){ $(id).addEventListener('click', muat); });
  ['hero-export', 'rw-export', 'rail-export'].forEach(function(id){ $(id).addEventListener('click', unduhCsv); });
  ['btn-toggle-poll', 'dev-toggle-poll'].forEach(function(id){ $(id).addEventListener('click', function(){ state.pollingPaused = !state.pollingPaused; if(state.pollingPaused) stopPoll(); else { startPoll(); muat(); } render(); }); });
  ['btn-settings', 'rail-settings', 'ops-btn-settings', 'btn-banner-settings', 'dev-open-settings'].forEach(function(id){ $(id).addEventListener('click', function(){ openSettings($(id)); }); });
  $('ops-btn-pending').addEventListener('click', function(){ state.statusFilter = '0'; setView('riwayat'); render(); });
  document.addEventListener('click', function(e){
    const act = e.target.closest && e.target.closest('[data-action]'); if(!act) return;
    const a = act.getAttribute('data-action');
    if(a === 'retry') muat(); else if(a === 'settings') openSettings(act);
    else if(a === 'reset-filter'){ state.search = ''; state.statusFilter = 'all'; state.period = 'all'; $('ov-cari').value = ''; $('rw-cari').value = ''; render(); }
  });
  $('btn-dlg-close').addEventListener('click', closeSettings);
  $('btn-dlg-cancel').addEventListener('click', closeSettings);
  $('modal-settings').addEventListener('cancel', function(e){ e.preventDefault(); closeSettings(); });
  $('modal-settings').addEventListener('click', function(e){ if(e.target === $('modal-settings')) closeSettings(); });
  $('btn-cfg-reset').addEventListener('click', function(){ $('cfg-mode').value = 'auto'; $('cfg-firebase').value = DEFAULT_FIREBASE; $('cfg-esp32').value = ''; $('cfg-error').hidden = true; });
  $('form-settings').addEventListener('submit', function(e){
    e.preventDefault();
    const mode = $('cfg-mode').value, fb = cleanUrl($('cfg-firebase').value).replace(/\.json$/i, ''), esp = cleanUrl($('cfg-esp32').value), err = $('cfg-error');
    if((mode === 'firebase' || (mode === 'auto' && fb)) && (!fb || !isValidUrl(fb))){ err.textContent = 'URL Firebase tidak valid. Gunakan https://nama-project.firebaseio.com'; err.hidden = false; $('cfg-firebase').focus(); return; }
    if(esp && !isValidUrl(esp)){ err.textContent = 'Alamat ESP32 lokal tidak valid. Contoh: http://192.168.43.100'; err.hidden = false; $('cfg-esp32').focus(); return; }
    if(mode === 'esp32' && !esp && !isEspHost){ err.textContent = 'Masukkan alamat ESP32 lokal (contoh: http://192.168.43.100).'; err.hidden = false; $('cfg-esp32').focus(); return; }
    err.hidden = true; state.cfg = { mode: mode, firebaseUrl: fb || DEFAULT_FIREBASE, esp32Url: esp }; saveCfg(state.cfg);
    state.hasLoadedOnce = false; state.firstAnimated = false; state.lastSig = ''; state.lastError = ''; closeSettings(); muat();
  });
  const THEME_KEY = 'kasirfay_theme_v1';
  function applyTheme(t, persist){
    const mode = t === 'dark' ? 'dark' : 'light';
    const isDark = mode === 'dark';
    document.documentElement.setAttribute('data-theme', mode);
    if(persist){ try{ localStorage.setItem(THEME_KEY, mode); }catch(_){} }
    const btn = $('btn-theme');
    btn.setAttribute('aria-pressed', String(isDark));
    const lbl = isDark ? 'Aktifkan mode terang' : 'Aktifkan mode gelap';
    btn.setAttribute('aria-label', lbl);
    btn.setAttribute('title', lbl);
    if(isDark){ $('ico-moon').setAttribute('hidden', ''); $('ico-sun').removeAttribute('hidden'); }
    else{ $('ico-moon').removeAttribute('hidden'); $('ico-sun').setAttribute('hidden', ''); }
    $('dev-toggle-theme').textContent = isDark ? 'Mode Terang' : 'Mode Gelap';
  }
  function toggleTheme(){
    applyTheme(document.documentElement.getAttribute('data-theme') === 'dark' ? 'light' : 'dark', true);
  }
  $('btn-theme').addEventListener('click', toggleTheme);
  $('dev-toggle-theme').addEventListener('click', toggleTheme);
  applyTheme(document.documentElement.getAttribute('data-theme'), false);

  document.addEventListener('visibilitychange', function(){ if(!document.hidden && !state.pollingPaused) muat(); });
  muat(); startPoll();
})();
</script>
</body>
</html>
)KASIRHTML";
