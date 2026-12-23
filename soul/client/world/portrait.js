// One person, turning slowly, for choosing how you look.
import * as THREE from 'three';
import { Avatar, lookFor } from './avatar.js';
export class Portrait {
  constructor(canvas) {
    this.canvas = canvas; this.renderer = new THREE.WebGLRenderer({ canvas, antialias: true, alpha: true }); this.renderer.toneMapping = THREE.ACESFilmicToneMapping; this.renderer.toneMappingExposure = 1.25;
    this.scene = new THREE.Scene(); this.camera = new THREE.PerspectiveCamera(30, 1, 0.1, 20); this.camera.position.set(0, 1.25, 4.1); this.camera.lookAt(0, 0.93, 0);
    const key = new THREE.DirectionalLight('#fff4ec', 3), rim = new THREE.DirectionalLight('#ff7a86', 2.2); key.position.set(2, 3, 3); rim.position.set(-2.5, 2, -2);
    this.scene.add(new THREE.HemisphereLight('#d5e4f0', '#50443c', 1.7), key, rim);
    const step = now => { this.running = requestAnimationFrame(step); if (now - (this.last ?? 0) < 32 || !canvas.clientWidth) return; const dt = Math.min(0.1, (now - (this.last ?? now)) / 1000); this.last = now; if (this.w !== canvas.clientWidth) { this.w = canvas.clientWidth; this.renderer.setPixelRatio(Math.min(2, devicePixelRatio)); this.renderer.setSize(canvas.clientWidth, canvas.clientHeight, false); this.camera.aspect = canvas.clientWidth / canvas.clientHeight; this.camera.updateProjectionMatrix(); } if (this.one) { this.one.group.rotation.y = Math.sin(now / 2600) * 0.7; this.one.update(dt, 2); } this.renderer.render(this.scene, this.camera); };
    this.running = requestAnimationFrame(step);
  }
  wear(avatar, id) { const look = lookFor(avatar, id), key = JSON.stringify(look); if (key === this.key) return; this.key = key; if (this.one) this.one.dress(look); else { this.one = new Avatar(look, ''); this.one.tag.visible = false; this.scene.add(this.one.group); } }
  dispose() { cancelAnimationFrame(this.running); this.one?.dispose(); this.renderer.dispose(); this.renderer.forceContextLoss(); }
}
