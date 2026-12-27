// The page around the engine: choosing a round, touch, controllers. GPL-2.0, like the engine.
import { Match, code, pack } from './engine.js';
import * as setup from './setup.js';
const $ = i => document.getElementById(i), q = new URLSearchParams(location.search), touch = matchMedia('(pointer:coarse)').matches || q.has('touch');
const content = await (await fetch('content.json')).json();
for (const t of ['Any place', ...Object.keys(content.themes).filter(t => !content.themes[t].hidden)]) $('theme').add(new Option(t, t));
window.match = null; let match = null, last = 0;
code().catch(() => {}); pack('base').catch(() => {});                       // fetched while the player chooses

$('go').onclick = async () => {
  if (match) return;
  const who = $('who').value, themes = [...$('theme').options].slice(1).map(o => o.value), level = +$('level').value;
  const set = { ...setup.defaults(), land: $('land').value, theme: $('theme').value === 'Any place' ? themes[Math.random() * themes.length | 0] : $('theme').value, turn: 45 };
  if (q.get('seed')) set.seed = `{${q.get('seed')}}`;
  const teams = [q.has('watch') ? 2 : 0, who === 'two' ? 0 : level, ...(who === 'three' ? [level] : [])].map((l, i) => ({ ...setup.randomTeam(content, i, l), count: +$('hogs').value, seat: 0, owner: 'Player' }));
  $('go').disabled = true; $('game').hidden = false;
  const canvas = Object.assign(document.createElement('canvas'), { id: 'canvas', tabIndex: 0 }); $('game').prepend(canvas);
  document.querySelectorAll('.pad').forEach(p => (p.hidden = !touch));
  const m = match = window.match = new Match(canvas, setup.describe(content, { teams: setup.unnamed(teams), set }, 0, {}), {
    send() {}, stat(k, t) { (m.stats ??= []).push(k + t); },
    end(done) { window.lastStats = m.stats; over(done ? (m.stats ?? []).find(s => s[0] === 'r')?.slice(1) ?? 'The round is over.' : 'The round was ended.'); }, error(t) { over(t); } }, { music: !q.has('quiet') });
  $('note').textContent = 'Loading…'; $('menu').style.zIndex = 5;
  try {
    if (await m.load(n => ($('note').textContent = `Loading… ${(n / 1e6).toFixed(0)} MB`))) { $('menu').hidden = true; canvas.focus(); }
  } catch (e) { console.error(e); if (!m.over) m.end(String(e.message ?? e)); }
};
function over(text) { match = null; $('menu').hidden = false; $('game').hidden = true; $('canvas')?.remove(); $('go').disabled = false; $('note').textContent = text; $('go').focus(); }
$('end').onclick = () => match?.end();
// Whoever shows this page may set window.leaveGame; otherwise it goes back to where the player came from.
$('leave').onclick = () => (window.leaveGame ? window.leaveGame() : history.back());

// Keys for the engine, as its own settings name them (engine.js: KEYS)
const KEY = { up: 'ArrowUp', down: 'ArrowDown', left: 'ArrowLeft', right: 'ArrowRight', fire: 'Space', jump: 'Enter', hjump: 'Backspace', precise: 'ShiftLeft', switch: 'Tab' };
const CODE = { ArrowUp: 38, ArrowDown: 40, ArrowLeft: 37, ArrowRight: 39, Space: 32, Enter: 13, Backspace: 8, ShiftLeft: 16, Tab: 9, Digit1: 49, Digit2: 50, Digit3: 51, Digit4: 52, Digit5: 53 };
const down = new Set(); let seconds = 3;
function key(name, on) {
  if (!match?.started) return;
  if (name === 'weapons') { if (on) match.M._WebWeapons(); return; }
  if (name === 't5') { if (on) { seconds = seconds % 5 + 1; tap('Digit' + seconds); } return; }
  if (name === 'fire' && match.M._WebMenuOpen()) { if (on) match.M._WebPut(); return; }     // choosing a weapon
  const code = KEY[name]; if (on === down.has(code)) return;
  down[on ? 'add' : 'delete'](code); send(code, on);
}
const send = (code, on) => $('canvas')?.dispatchEvent(new KeyboardEvent(on ? 'keydown' : 'keyup', { code, key: code === 'Space' ? ' ' : code === 'ShiftLeft' ? 'Shift' : code.replace('Digit', ''), keyCode: CODE[code], which: CODE[code], location: code === 'ShiftLeft' ? 1 : 0, bubbles: true, cancelable: true }));
const tap = code => { send(code, true); setTimeout(() => send(code, false), 60); };
for (const b of document.querySelectorAll('[data-k]')) {
  const k = b.dataset.k, up = e => { e.preventDefault(); key(k, false); };
  b.addEventListener('pointerdown', e => { e.preventDefault(); try { b.setPointerCapture(e.pointerId); } catch {} key(k, true); });
  b.addEventListener('pointerup', up); b.addEventListener('pointercancel', up); b.addEventListener('contextmenu', e => e.preventDefault());
}
addEventListener('blur', () => { for (const c of [...down]) { send(c, false); down.delete(c); } });

// Fingers on the picture: drag looks around, two fingers zoom, a tap chooses a weapon or a place. The mouse does the same.
const at = new Map(); let moved = 0, gap = 0;
const spot = e => { const c = $('canvas'), r = c.getBoundingClientRect(), k = c.width / r.width; return [(e.clientX - r.left) * k, (e.clientY - r.top) * k]; };
$('game').addEventListener('pointerdown', e => { if (e.target.id !== 'canvas' || !match?.started) return; e.target.focus(); at.set(e.pointerId, spot(e)); moved = 0; gap = 0; if (e.button === 2) { key('weapons', true); at.clear(); } });
$('game').addEventListener('pointermove', e => {
  if (!match?.started || e.target.id !== 'canvas') return;
  const p = spot(e), o = at.get(e.pointerId);
  if (match.M._WebMenuOpen() || match.M._WebChoosing()) match.M._WebCursor(p[0], p[1]);
  if (!o) return;
  if (at.size === 1) { moved += Math.hypot(p[0] - o[0], p[1] - o[1]); if (moved > 12 && !match.M._WebMenuOpen()) match.M._WebPan(o[0] - p[0], o[1] - p[1]); }
  at.set(e.pointerId, p);
  if (at.size === 2) { const [a, b] = [...at.values()], g = Math.hypot(a[0] - b[0], a[1] - b[1]); if (gap && Math.abs(g / gap - 1) > .12) { match.M._WebZoom(g > gap ? 1 : -1); gap = g; } gap ||= g; moved = 99; }
});
const lift = e => { if (!at.has(e.pointerId)) return; const p = at.get(e.pointerId); at.delete(e.pointerId);
  if (e.type === 'pointerup' && moved <= 12 && match?.started && (match.M._WebMenuOpen() || match.M._WebChoosing())) {   // the engine sees where the mark is when it draws, so choose two pictures later
    match.M._WebCursor(p[0], p[1]); const m = match; requestAnimationFrame(() => requestAnimationFrame(() => { if (match === m) { m.M._WebCursor(p[0], p[1]); m.M._WebPut(); } })); } };
addEventListener('pointerup', lift); addEventListener('pointercancel', lift);
$('game').addEventListener('wheel', e => match?.started && match.M._WebZoom(e.deltaY < 0 ? 1 : -1), { passive: true });
$('game').addEventListener('contextmenu', e => e.preventDefault());

// Controllers: the standard layout
const MAP = [[0, 'fire'], [1, 'jump'], [3, 'hjump'], [4, 'hjump'], [6, 'precise'], [12, 'up'], [13, 'down'], [14, 'left'], [15, 'right']], was = {}; let held = 0;
function pads(ms) {
  const p = [...navigator.getGamepads?.() ?? []].find(Boolean); if (!p) return;
  const b = i => p.buttons[i]?.pressed, on = {}, [x, y] = [p.axes[0] ?? 0, p.axes[1] ?? 0];
  for (const [i, k] of MAP) on[k] ||= b(i);
  on.left ||= x < -.5; on.right ||= x > .5; on.up ||= y < -.5; on.down ||= y > .5; on.weapons = b(2) || b(9); on.t5 = b(5);
  if (!match?.started) { if (on.fire && !was.fire && !$('go').disabled) $('go').click(); if (on.jump && !was.jump) $('leave').click(); Object.assign(was, on); return; }
  if (match.M._WebMenuOpen() || match.M._WebChoosing()) {                    // the arrows move the mark
    const s = ms * .55, dx = (on.right - 0 || 0) - (on.left - 0 || 0), dy = (on.down - 0 || 0) - (on.up - 0 || 0);
    if (dx || dy) match.M._WebMouse(dx * s, dy * s); on.left = on.right = on.up = on.down = false;
    if (match.M._WebChoosing() && on.fire && !was.fire) { match.M._WebPut(); was.fire = true; }
  }
  const [rx, ry] = [p.axes[2] ?? 0, p.axes[3] ?? 0]; if (Math.hypot(rx, ry) > .25) match.M._WebPan(rx * ms, ry * ms);
  held = b(8) ? held + ms : 0; if (held > 1200) { held = 0; match.end(); return; }
  for (const k in on) if (!!on[k] !== !!was[k]) key(k, !!on[k]);
  Object.assign(was, on);
}
function frame(t) { const ms = Math.min(50, t - last); last = t; pads(ms); if (match?.started) $('r').style.visibility = match.M._WebMenuOpen() ? 'hidden' : ''; if (match && !document.hidden) match.step(t, 5); requestAnimationFrame(frame); }
requestAnimationFrame(frame);
addEventListener('resize', () => match?.resize());
if (q.has('auto')) { if (q.get('hogs')) $('hogs').value = q.get('hogs'); if (q.get('theme')) $('theme').value = q.get('theme'); if (q.get('who')) $('who').value = q.get('who'); $('go').click(); }
$('go').focus();
