// People in a room: a character, the name over their head, and what they're doing.
import * as THREE from 'three';
import { Character } from '../characters/character.js'; import { stride } from '../characters/steps.js';
import { PARTS } from '../characters/look.js';
export { lookFor } from '../characters/look.js';
import { emoteOf } from '../characters/emotes.js';
import { work, letGo } from '../sports/moves.js'; import { Playing, PLAYPOSE } from './playing.js'; import { Drink } from './props.js'; import { Singer } from './singer.js'; import { Seating, lowered } from './seating.js';
/** What the room calls a pose is a number: 0 standing, 1 walking, 2 sitting, 3 waving, 4 dancing, 5 at the desk, 6 to 10 on a machine in the gym, 11 to 14 at an instrument, and from 20 on an emote. */
const POSES = ['idle', 'walk', 'sit', 'wave', 'dance', 'desk'], HIPS = 0.5;

export class Avatar {
  constructor(look, name) {
    this.character = new Character(look); this.group = this.character.group; this.body = this.character.body; this.pose = 0; this.voice = 0; this.sit = 0; this.music = 0; this.seating = new Seating();
    this.tag = tag(name); this.tag.position.y = 2.02; this.group.add(this.tag);
  }
  /** A feeling on their face for a while. */
  show(feeling, seconds) { this.character.feel(feeling, seconds); }
  /** Eyes on somebody else in the room, or on nobody. */
  lookAt(p) { if (!p) return void this.character.lookAt(null); this.gaze ??= new THREE.Vector3(); this.gaze.set(p.x, p.y + p.avatar.character.height * 0.88 - p.avatar.sit * 0.4, p.z); this.character.lookAt(this.gaze); }
  get look() { return this.character.look; }
  /** Notes they've played, for their hands. */
  played(list) { this.playing?.hit(list); }
  dress(look) { letGo(this); this.character.dress(look); }
  update(dt, distance) {
    // On the way to a seat or up from it, somebody is still walking or standing, whatever the room says.
    const seatedNow = this.pose === 2 || this.pose === 5 || this.pose === 12 || this.pose === 14, way = this.way ??= { x: 0, y: 0, z: 0, a: 0 }, at = this.group.position; way.x = at.x; way.y = at.y; way.z = at.z; way.a = this.group.rotation.y;
    const doing = this.seating.step(dt, way, seatedNow, this.chair, 0.41 * this.character.scale); at.set(way.x, way.y, way.z); this.group.rotation.y = way.a; if (doing) this.pose = doing === 'walk' ? 1 : 0; const low = doing === 'lowering'; if (low) this.character.state.down = this.seating.bent;
    const c = this.character, emote = emoteOf(this.pose), sitting = this.pose === 2 || this.pose === 5 || this.pose === 12 || this.pose === 14; if (distance > 26) return;
    { const kind = PLAYPOSE[this.pose] && (this.pose === 13 ? this.band === 'bass' ? 'bass' : 'guitar' : PLAYPOSE[this.pose]); if ((this.playing?.kind ?? null) !== (kind || null) || this.pose === 13 && this.playing && this.playing.paint !== this.paint) { this.playing?.dispose(); this.playing = kind ? new Playing(this, kind) : null; } this.playing?.update(dt); if ((this.drink?.what ?? null) !== (this.using ? null : this.hold ?? null)) { this.drink?.dispose(); this.drink = this.hold && !this.using ? new Drink(this, this.hold) : null; } this.drink?.update(dt); this.using?.update(dt); const pole = this.pole && this.pose === 0 && !this.drink ? this.pole : null; if ((this.singer?.pole ?? null) !== pole) { this.singer?.dispose(); this.singer = pole ? new Singer(this, pole) : null; } this.singer?.update(dt); }
    if (this.pose >= 6 && this.pose <= 10 && !emote) { work(this, dt, distance); if (this.double) { this.double.speak(this.mouth, this.voice, dt); this.double.tired = 0.7; this.double.feel('focus'); } return; }
    if (this.double) letGo(this);
    // Steps are as long as the ground covered, so feet don't slide, and people run when they're quick.
    const g = this.group.position, went = this.from ? Math.hypot(g.x - this.from.x, g.z - this.from.z) / Math.max(0.001, dt) : 0; this.from = { x: g.x, z: g.z }; this.speed = (this.speed ?? 0) + (Math.min(6, went) - (this.speed ?? 0)) * (1 - Math.exp(-dt * 10));
    const stance = PARTS.stance[c.look.stance] ?? 'idle';
    // Steps get longer with speed, bodies lean into bends and into a start, and lean back to stop.
    let running; { const st = c.state, turn = this.facing === undefined ? 0 : Math.atan2(Math.sin(this.group.rotation.y - this.facing), Math.cos(this.group.rotation.y - this.facing)) / Math.max(0.001, dt); this.facing = this.group.rotation.y;
      running = stride(c, this.speed, dt, { turning: turn, moving: this.pose === 1 }) === 'run'; st.swagger = { idle: 0.45, crossed: 0.3, nod: 0.8, lean: 1 }[stance] ?? 0.5;
      c.ground = !low && (this.pose === 0 || this.pose === 1 || this.pose === 3) && !emote; c.flying = (c.flying ?? 0) + ((running ? 1 : 0) - (c.flying ?? 0)) * (1 - Math.exp(-dt * 12)); }
    if (this.pose !== this.was) { this.was = this.pose; if (emote) { c.stop(emote.move, 0.01); c.playing.delete(emote.move); this.ends = emote.secs ? c.time + emote.secs : Infinity; c.feel(emote.feel, emote.secs ? emote.secs + 0.4 : 0); } else c.feel('calm'); }
    // Seated at the desk or in a chair, only the top half joins in.
    const grooving = this.music > 0.02 && !this.voice && (sitting || !this.pose || this.playing);
    c.change(low ? 'lowering' : emote && c.time < this.ends ? emote.move : this.pose === 1 ? running ? 'run' : 'walk' : emote ? stance : this.pose ? this.pose === 12 || this.pose === 14 ? 'sit' : POSES[this.pose] ?? stance : grooving && stance === 'idle' ? 'nod' : stance, { fade: low ? 0.12 : this.pose === 1 ? 0.22 : 0.3 });
    if (sitting && grooving) { if (!c.isPlaying('seatednod')) c.play('seatednod', { over: true, fade: 0.5 }); } else if (c.isPlaying('seatednod')) c.stop('seatednod', 0.5);
    if (!emote) c.feel(grooving ? 'vibing' : 'calm');
    // Hands talk too.
    this.said = this.voice > 0.04 ? Math.min(1, (this.said ?? 0) + dt * 2) : Math.max(0, (this.said ?? 0) - dt * 0.8); if (this.said > 0.5 && !emote && !this.playing && !this.using && this.pose !== 1) { if (!c.isPlaying('talking')) c.play('talking', { only: this.drink ? 'armL' : 'upper', fade: 0.4, much: sitting ? 0.5 : 0.8 }); } else if (c.isPlaying('talking') && this.said < 0.2) c.stop('talking', 0.45);
    c.state.beat = this.beat; c.speak(this.mouth, this.voice, dt); c.update(dt, distance); this.playing?.after(); this.drink?.after(); this.using?.after(dt); this.singer?.after(); c.bone('head').scale.setScalar(this.eyes ? 0.0001 : 1); c.foot.visible = !sitting;
    // Tall or short, everyone sits on the chair and not in it.
    this.sit = low ? lowered(this.seating.bent) : sitting ? 1 : this.sit * Math.exp(-dt * 30); const hips = c.joints[0][1] * c.scale - 0.4 * c.scale * c.joints[0][1] / 0.93; this.body.position.y = this.sit * (HIPS - hips);
    this.tag.position.y = c.height + 0.2 - this.sit * 0.4;
  }
  rename(name, more) { const y = this.tag.position.y; this.group.remove(this.tag); this.tag.material.map.dispose(); this.tag.material.dispose(); this.tag = tag(name, more); this.tag.position.y = y; this.group.add(this.tag); }
  dispose() { letGo(this); this.using?.dispose(); this.using = null; this.playing?.dispose(); this.playing = null; this.drink?.dispose(); this.drink = null; this.character.dispose(); this.tag.material.map.dispose(); this.tag.material.dispose(); }
}

function tag(name, { talking = false, music = false } = {}) {
  const canvas = document.createElement('canvas'), g = canvas.getContext('2d'), font = '600 40px Inter, "Segoe UI", system-ui, sans-serif';
  g.font = font;
  const extra = (talking ? 44 : 0) + (music ? 44 : 0), w = Math.ceil(g.measureText(name).width) + 56 + extra;
  canvas.width = w; canvas.height = 72;
  g.font = font; g.textBaseline = 'middle';
  g.fillStyle = 'rgba(12,13,20,.62)'; g.beginPath(); g.roundRect(2, 2, w - 4, 68, 34); g.fill(); g.strokeStyle = 'rgba(255,255,255,.24)'; g.lineWidth = 2; g.stroke();
  let x = 28;
  if (talking) { g.fillStyle = '#5ce0ac'; g.beginPath(); g.roundRect(x + 6, 17, 13, 24, 7); g.fill(); g.strokeStyle = '#5ce0ac'; g.lineWidth = 3.5; g.beginPath(); g.arc(x + 12.5, 33, 12, 0.1, Math.PI - 0.1); g.moveTo(x + 12.5, 46); g.lineTo(x + 12.5, 54); g.stroke(); x += 44; }
  if (music) { g.fillStyle = '#b9adff'; [16, 30, 22, 12].forEach((h, i) => { g.beginPath(); g.roundRect(x + i * 8, 36 - h / 2, 5, h, 2); g.fill(); }); x += 44; }
  g.fillStyle = '#fff'; g.fillText(name, x, 38);
  const texture = new THREE.CanvasTexture(canvas);
  texture.colorSpace = THREE.SRGBColorSpace;
  const sprite = new THREE.Sprite(new THREE.SpriteMaterial({ map: texture, transparent: true, depthWrite: false, toneMapped: false }));
  sprite.scale.set(w / 72 * 0.15, 0.15, 1);
  return sprite;
}
