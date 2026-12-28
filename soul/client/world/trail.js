// Where somebody else has been. News of them comes about ten times a second and never quite evenly, so they're shown a moment
// behind it, walking along the line between one piece of news and the next at the speed they really went.
const SEATED = new Set([2, 5, 12, 14]), LATE = 170, EVERY = 100, turnTo = (from, to) => Math.atan2(Math.sin(to - from), Math.cos(to - from));
export class Trail {
  constructor({ x, y, z, a, pose }) { this.list = [{ at: -1e9, x, y, z, a, pose }]; }
  add(now, p) {
    const { list } = this, last = list.at(-1), far = Math.hypot(p.x - last.x, p.z - last.z);
    if (far > 4) { this.list = [{ at: now - LATE, ...p }]; return; }      // somewhere else altogether
    let at = now; const due = last.at + EVERY;
    if (now - last.at > EVERY * 3) list.push({ ...last, at: now - EVERY });      // they stood still until just now
    else at = Math.max(last.at + 20, due + (now - due) * 0.25);      // news that comes early or late still happened evenly
    list.push({ at, ...p }); if (list.length > 20) list.shift();
  }
  /** Puts `p` where they were a moment ago. */
  follow(now, p, dt) {
    const { list } = this, then = now - LATE; while (list.length > 1 && list[1].at <= then) list.shift();
    // Between standing and a seat there's no line to walk along: the seat takes care of that (seating.js).
    const a = list[0], b = list[1], t = b && SEATED.has(a.pose) === SEATED.has(b.pose) ? Math.max(0, Math.min(1, (then - a.at) / (b.at - a.at || 1))) : 0, to = b ?? a;
    p.x = a.x + (to.x - a.x) * t; p.y = a.y + (to.y - a.y) * t; p.z = a.z + (to.z - a.z) * t; p.a += turnTo(p.a, a.a + turnTo(a.a, to.a) * t) * (1 - Math.exp(-dt * 25)); p.pose = b && b.pose === 1 && t > 0 ? 1 : a.pose === 1 && !b && then - a.at > EVERY * 2 ? 0 : a.pose;
  }
}
