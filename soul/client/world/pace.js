// How many pictures a second the 3D views draw, and how many they really drew.

/** What somebody picked in Settings. Nothing means the view's own number, which goes with Detail. While a DAW's sound or a take runs, as many as the screen can is never more than 60. */
export const chosen = (frames, sounding) => ({ 30: 30, 60: 60, most: sounding ? 60 : Infinity })[frames];
/** The view's own number, the one a table, a match or a pinball machine asks for, and the one that was picked. */
export const rateFor = (own, asked, picked) => asked ? Math.min(asked, picked ?? asked) : picked ?? own;

/** Says for every picture of the screen whether to draw on it. */
export class Pace {
  due = -Infinity; last = -Infinity;
  /** `steady` keeps to the number on any screen, 75 or 144 pictures a second too. Without it a view is drawn on the first picture after its time is up. */
  now(now, rate, steady = rate >= 60) {
    const gap = 1000 / rate;
    if (steady ? now < this.due - 1 : now - this.last < gap - 3) return false;
    // On time, give or take a screen's own unevenness, counts from here. Otherwise one that's slightly off would skip or add a picture now and then, which looks like a hitch.
    const late = now - this.due; this.due = (late < 1 || late > gap ? now : this.due) + gap; this.last = now; return true;
  }
}

/** Counts what was drawn, once a second. */
export class Counter {
  a = 0; n = 0; last = -Infinity; value = null;
  /** True when there's a new number. */
  drew(now) {
    if (now - this.last > 1000) { this.a = now; this.n = 0; this.last = now; return false; }
    this.last = now; ++this.n; if (now - this.a < 1000) return false;
    this.value = Math.round(this.n * 1000 / (now - this.a)); this.a = now; this.n = 0; return true;
  }
}
