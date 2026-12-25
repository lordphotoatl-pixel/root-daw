// Whoever stands at the club's microphone holds the stand, the way singers do.
import * as THREE from 'three';
import { Hands } from './hands.js';
const V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), HIGH = 1.3;

export class Singer {
  /** pole: where the stand is on the floor. */
  constructor(avatar, pole) { this.avatar = avatar; this.pole = pole; this.fit = new Hands(avatar); }
  update(dt) {
    const { avatar: { group, character: c } } = this; group.updateMatrixWorld(true); const at = group.worldToLocal(V(this.pole.x, this.pole.y + HIGH, this.pole.z)), chest = group.worldToLocal(c.bone('chest').getWorldPosition(V())); at.y = Math.min(at.y, chest.y + 0.1);
    this.fit.put('R', { at, fingers: V(0.42, 0.06, 1), palm: V(1, 0, -0.42), part: [0.088, 0.012, 0.025], index: [1.3, 1.45], grip: [1.2, 1.35], thumb: [0.9, 0.12, 0.46, 0.55], elbow: V(-0.75, -1, -0.1) }, dt, 9);
  }
  after() { this.fit.after(); }
  dispose() { this.avatar.character.reach('R', null, 0); }
}
