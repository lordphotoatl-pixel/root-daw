// What stands in the Soul Arcade: card tables, a football table and cabinets. Built like everything in models.js.
import * as THREE from 'three';
import { surface, plain, glow, picture } from './textures.js';

const kept = new Map();
const lit = (texture, strength) => { if (!kept.has(texture.uuid)) { const m = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: texture, emissiveIntensity: strength, roughness: 0.25 }); m.userData.metres = 1; kept.set(texture.uuid, m); } return kept.get(texture.uuid); };
const cloth = texture => { if (!kept.has(texture.uuid)) { const m = new THREE.MeshStandardMaterial({ map: texture, roughness: 0.95 }); m.userData.metres = 1; kept.set(texture.uuid, m); } return kept.get(texture.uuid); };
const felt = (name, colour, draw) => cloth(picture(`felt ${name}`, 1024, 640, (g, w, h) => { const l = g.createRadialGradient(w / 2, h / 2, 40, w / 2, h / 2, w * 0.6); l.addColorStop(0, colour[0]); l.addColorStop(1, colour[1]); g.fillStyle = l; g.fillRect(0, 0, w, h); g.strokeStyle = 'rgba(255,255,255,.4)'; g.fillStyle = 'rgba(255,255,255,.5)'; g.lineWidth = 4; g.textAlign = 'center'; draw(g, w, h); }));
const chip = (kit, colour, x, y, z, n) => { for (let i = 0; i < n; ++i) kit.tube(0.02, 0.0055, plain(i % 2 ? '#e9e6e0' : colour, 0.4), x, y + i * 0.006, z, 0.02, 20); };
const card = (kit, x, y, z, r) => kit.box(0.063, 0.0012, 0.088, plain('#f1efea', 0.5), x, y, z, 0, 0, r);
const seat = (kit, x, z) => { kit.tube(0.18, 0.055, surface('leather'), x, 0.6, z, 0.17); kit.tube(0.022, 0.6, plain('#c9ccd2', 0.2, 1), x, 0, z); kit.tube(0.18, 0.014, plain('#c9ccd2', 0.2, 1), x, 0, z); };
const legs = (kit, x, z, h) => { for (const a of [-x, x]) { kit.tube(0.07, h, surface('walnut'), a, 0, z, 0.09); kit.box(0.4, 0.05, 0.6, surface('walnut'), a, 0, z, 0.02); } };

export const arcadeModels = {
  poker(kit) {
    const oval = (rx, rz, h, material, y) => { const m = kit.tube(1, h, material, 0, y, 0, 1, 56); m.scale.set(rx, 1, rz); return m; };
    legs(kit, 0.62, 0, 0.72); oval(1.32, 0.78, 0.07, surface('leather'), 0.72); oval(1.2, 0.66, 0.012, plain('#1d4a40', 0.95), 0.785); oval(1.33, 0.79, 0.012, glow('#d93848', 2.5), 0.71);
    for (const [x, z, a] of [[-0.8, 0.95, 0], [0.2, 1.1, 0], [1.1, 0.85, 0], [-1.1, -0.85, 0], [-0.2, -1.1, 0], [0.8, -0.95, 0]]) seat(kit, x, z, a);
    for (let i = 0; i < 5; ++i) card(kit, -0.16 + i * 0.08, 0.798, 0, 0); for (const [x, z, c] of [[-0.6, 0.3, '#d93848'], [-0.52, 0.33, '#2a4a78'], [0.62, 0.28, '#d93848'], [0.1, -0.4, '#2a4a78'], [0, 0.2, '#d93848'], [0.06, 0.21, '#1c1d22']]) chip(kit, c, x, 0.797, z, 4 + Math.round(Math.abs(x) * 8));
    return { w: 2.7, d: 2.2, h: 0.8 };
  },
  blackjack(kit) {
    const top = felt('blackjack', ['#571019', '#2c070d'], (g, w, h) => { g.font = '600 46px Inter, system-ui, sans-serif'; g.fillText('BLACKJACK PAYS 3 TO 2', w / 2, 190); g.font = '500 28px Inter, system-ui, sans-serif'; g.fillText('Dealer stands on 17. Play chips only.', w / 2, 240); for (let i = 0; i < 5; ++i) { g.beginPath(); g.arc(w / 2 + (i - 2) * 175, 470 - Math.abs(i - 2) ** 2 * 26, 52, 0, 7); g.stroke(); } });
    legs(kit, 0.65, 0, 0.88); kit.box(2.1, 0.08, 1.2, surface('leather'), 0, 0.88, 0, 0.035); kit.face(1.94, 1.04, top, 0, 0.9615, 0, -Math.PI / 2); kit.box(2.12, 0.012, 1.22, glow('#d93848', 2.5), 0, 0.872, 0, 0);
    kit.box(0.17, 0.1, 0.3, plain('#101117', 0.3), 0.8, 0.96, -0.3, 0.012); for (const [x, r] of [[-0.04, 0], [0.05, 0.1]]) card(kit, x, 0.964 + x * 0.02, -0.32, r); for (const x of [-0.33, 0.33]) { card(kit, x, 0.963, 0.1, 0.05); card(kit, x + 0.03, 0.965, 0.08, 0.05); chip(kit, '#2a4a78', x, 0.962, 0.24, 5); }
    for (const x of [-0.75, 0, 0.75]) seat(kit, x, 0.9);
    return { w: 2.15, d: 1.9, h: 1 };
  },
  /** A round table for four, with what's played on it: spades, dominoes, mixdown or tonk. */
  cardtable(kit, { c, t }) {
    kit.tube(0.36, 0.05, surface('walnut'), 0, 0, 0, 0.4, 32); kit.tube(0.07, 0.72, surface('walnut'), 0, 0, 0, 0.1); kit.tube(0.78, 0.06, surface('walnut'), 0, 0.72, 0, 0.76, 48); kit.tube(0.7, 0.012, plain(t === 'dominoes' ? '#1d4a40' : t === 'mixdown' ? '#262d33' : '#4a1720', 0.95), 0, 0.775, 0, 0.7, 48); kit.tube(0.79, 0.012, glow(c, 2.5), 0, 0.71, 0, 0.79, 48);
    for (const [x, z] of [[0, 1.02], [0, -1.02], [1.02, 0], [-1.02, 0]]) seat(kit, x, z);
    if (t === 'dominoes') for (let i = 0; i < 7; ++i) { const up = i === 3; kit.box(up ? 0.045 : 0.09, 0.014, up ? 0.09 : 0.045, plain('#f1ede2', 0.35), (i - 3) * 0.094 + (i < 3 ? 0.022 : i > 3 ? -0.022 : 0), 0.788, 0, 0.004); }
    else if (t === 'mixdown') ['#e5485a', '#f0b34a', '#58d39a', '#5fb0ee'].forEach((colour, i) => { const a = i * Math.PI / 2 + 0.4, x = Math.cos(a) * 0.3, z = Math.sin(a) * 0.3; kit.box(0.075, 0.003, 0.105, plain('#1d252b', 0.4), x, 0.788, z, 0, 0, -a); kit.box(0.05, 0.002, 0.03, glow(colour, 1.6), x, 0.791, z, 0, 0, -a); });
    else for (let i = 0; i < 4; ++i) { const a = i * Math.PI / 2, x = Math.sin(a) * 0.13, z = Math.cos(a) * 0.13; card(kit, x, 0.789 + i * 0.001, z, a); }
    if (t !== 'mixdown') for (const [x, z] of [[0.36, 0.3], [-0.38, -0.26]]) chip(kit, c, x, 0.788, z, 5);
    return { w: 2.2, d: 2.2, h: 0.8 };
  },
  football(kit) {
    const grass = cloth(picture('pitch', 1024, 600, (g, w, h) => { for (let i = 0; i < 10; ++i) { g.fillStyle = i % 2 ? '#2c6b46' : '#33784f'; g.fillRect(i * w / 10, 0, w / 10 + 1, h); } g.strokeStyle = 'rgba(255,255,255,.85)'; g.lineWidth = 6; g.strokeRect(14, 14, w - 28, h - 28); g.beginPath(); g.moveTo(w / 2, 14); g.lineTo(w / 2, h - 14); g.moveTo(w / 2 + 80, h / 2); g.arc(w / 2, h / 2, 80, 0, 7); g.stroke(); g.strokeRect(14, h / 2 - 120, 130, 240); g.strokeRect(w - 144, h / 2 - 120, 130, 240); }));
    for (const x of [-0.6, 0.6]) for (const z of [-0.3, 0.3]) kit.box(0.09, 0.72, 0.09, surface('walnut'), x, 0, z, 0.012);
    kit.box(1.45, 0.08, 0.86, surface('walnut'), 0, 0.7, 0, 0.01); kit.face(1.3, 0.72, grass, 0, 0.782, 0, -Math.PI / 2); for (const z of [-0.4, 0.4]) kit.box(1.45, 0.16, 0.06, surface('walnut'), 0, 0.77, z, 0.012); for (const x of [-0.7, 0.7]) kit.box(0.06, 0.16, 0.86, surface('walnut'), x, 0.77, 0, 0.012);
    for (let i = 0; i < 6; ++i) { const x = -0.5 + i * 0.2, side = i % 2 ? 1 : -1; kit.rod([x, 0.9, -0.62], [x, 0.9, 0.62], 0.008, plain('#c9ccd2', 0.18, 1)); kit.rod([x, 0.9, side * 0.54], [x, 0.9, side * 0.66], 0.018, plain('#17181c', 0.6)); for (const z of [-0.2, 0, 0.2]) { kit.box(0.025, 0.11, 0.035, plain(i % 2 ? '#d93848' : '#dfe7ec', 0.4), x, 0.8, z, 0.006); } }
    kit.add(new THREE.SphereGeometry(0.018, 14, 10), plain('#f4f4f0', 0.4), 0.07, 0.8, 0.08);
    return { w: 1.6, d: 1.3, h: 0.95 };
  },
  cabinet(kit, { c, t }) {
    const screens = {
      pong(g, w, h) { g.fillStyle = '#fff'; g.fillRect(40, 130, 14, 90); g.fillRect(w - 54, 220, 14, 90); g.fillRect(w * 0.6, 210, 18, 18); for (let y = 20; y < h; y += 34) g.fillRect(w / 2 - 3, y, 6, 18); g.font = '600 70px Inter, system-ui'; g.fillText('4', w * 0.38, 90); g.fillText('5', w * 0.62, 90); },
      code(g, w) { ['#d93848', '#f0b34a', '#63d6a2', '#5aa9e6', '#b48ce0', '#f2f5f7'].forEach((colour, n) => { for (let i = 0; i < 4; ++i) { g.fillStyle = ['#d93848', '#f0b34a', '#63d6a2', '#5aa9e6', '#b48ce0', '#f2f5f7'][(n * 2 + i * 3) % 6]; g.beginPath(); g.arc(w * 0.28 + i * 60, 52 + n * 60, 21, 0, 7); g.fill(); } }); },
      mines(g) { for (let x = 0; x < 9; ++x) for (let y = 0; y < 7; ++y) { const shut = (x * 7 + y * 5) % 3; g.fillStyle = shut ? '#5b6d7a' : '#26313a'; g.fillRect(36 + x * 50, 24 + y * 50, 46, 46); if (!shut) { g.fillStyle = '#7fc4ff'; g.font = '600 30px Inter, system-ui'; g.fillText(String(1 + (x + y) % 3), 59 + x * 50, 58 + y * 50); } } g.fillStyle = '#d93848'; g.fillRect(150, 90, 14, 14); } };
    const picture_ = picture(`cabinet ${t}`, 512, 384, (g, w, h) => { g.fillStyle = '#0b0f14'; g.fillRect(0, 0, w, h); g.textAlign = 'center'; screens[t](g, w, h); });
    for (const x of [-0.35, 0.35]) { kit.box(0.03, 1.8, 0.7, plain('#15171c', 0.4), x, 0, -0.05, 0.012); kit.box(0.034, 1.76, 0.02, glow(c, 3), x, 0.02, 0.3, 0); }
    kit.box(0.68, 0.95, 0.62, plain('#1d2026', 0.5), 0, 0, -0.05, 0.01); kit.box(0.68, 0.05, 0.34, plain('#101117', 0.4), 0, 0.95, 0.16, 0.01, 0.16); kit.box(0.68, 0.85, 0.3, plain('#101117', 0.5), 0, 0.95, -0.22, 0.01); kit.face(0.58, 0.45, lit(picture_, 1.1), 0, 1.33, -0.05, -0.14); kit.box(0.68, 0.2, 0.42, plain(c, 0.35), 0, 1.6, -0.14, 0.012);
    kit.rod([-0.16, 1.0, 0.17], [-0.16, 1.09, 0.18], 0.008, plain('#c9ccd2', 0.2, 1)); kit.add(new THREE.SphereGeometry(0.024, 16, 12), plain(c, 0.25), -0.16, 1.1, 0.18); for (const x of [0.06, 0.15]) kit.tube(0.018, 0.016, glow(c, 2), x, 1.0, 0.17, 0.018);
    return { w: 0.75, d: 0.75, h: 1.8 };
  },
};
