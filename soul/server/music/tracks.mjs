// The sound files people bring for playing to others: a DJ's crate now, and whatever else a place plays. Each belongs to one person and is only given out while it's meant to be heard.
const SOUND = /\.(wav|aif|aiff|flac|ogg|opus|mp3|m4a)$/i, MB = 1024 ** 2;

export class Tracks {
  constructor({ store, settings, refuse, receive, forget, text, id }) {
    Object.assign(this, { store, refuse, receive, forget, text, id }); this.most = { track: 150 * MB, person: 1024 * MB, all: 20 * 1024 * MB, count: 200, ...settings.music };
    store.script(`CREATE TABLE IF NOT EXISTS music_tracks (id TEXT PRIMARY KEY, by TEXT NOT NULL, place TEXT NOT NULL, name TEXT NOT NULL, sha TEXT NOT NULL, size INTEGER NOT NULL, seconds REAL, bpm REAL, first REAL, at INTEGER NOT NULL);
      CREATE INDEX IF NOT EXISTS tracksByPerson ON music_tracks (by, place); CREATE INDEX IF NOT EXISTS tracksBySha ON music_tracks (sha);`);
  }
  get(track) { return this.store.get('SELECT * FROM music_tracks WHERE id = ?', String(track)); }
  out(t) { return t && { id: t.id, name: t.name, seconds: t.seconds, bpm: t.bpm, first: t.first, size: t.size, at: t.at }; }
  mine(user, place) { return this.store.all('SELECT * FROM music_tracks WHERE by = ? AND place = ? ORDER BY at DESC, rowid DESC', user, place).map(t => this.out(t)); }
  used(user) { return this.store.get('SELECT COALESCE(SUM(size), 0) AS n FROM music_tracks WHERE by = ?', user).n; }
  room(user, place) {
    if (this.store.get('SELECT COUNT(*) AS n FROM music_tracks WHERE by = ? AND place = ?', user, place).n >= this.most.count) this.refuse(409, `You can keep ${this.most.count} tracks here. Take one out first.`);
    if (this.store.get('SELECT COALESCE(SUM(size), 0) AS n FROM music_tracks').n >= this.most.all) this.refuse(413, 'This server has no room for more music just now.');
  }
  title(name) { return this.text(String(name).replace(/\.\w+$/, '').replace(/[_]+/g, ' '), 80) || 'Untitled'; }
  /** Takes in a file somebody sends. */
  async add(req, user, place, name) {
    if (!SOUND.test(name)) this.refuse(415, 'That isn’t a sound file Soul can play.');
    this.room(user, place);
    const got = await this.receive(req, `music ${user}`, name, { most: this.most.person, used: () => this.used(user), largest: this.most.track, full: 'Your music storage is full. Take a track out first.' });
    return this.keep(user, place, name, got);
  }
  keep(user, place, name, { sha, size }) {
    const had = this.store.get('SELECT * FROM music_tracks WHERE by = ? AND place = ? AND sha = ?', user, place, sha); if (had) return had;
    const track = this.id(); this.store.run('INSERT INTO music_tracks (id, by, place, name, sha, size, at) VALUES (?, ?, ?, ?, ?, ?, ?)', track, user, place, this.title(name), sha, size, Date.now()); return this.get(track);
  }
  /** One that's already in a studio's files needn't be sent again. */
  copy(user, place, file) { if (!SOUND.test(file.name)) this.refuse(415, 'That isn’t a sound file Soul can play.'); if (file.size > this.most.track) this.refuse(413, 'That file is too big.'); this.room(user, place); if (this.used(user) + file.size > this.most.person) this.refuse(413, 'Your music storage is full. Take a track out first.'); return this.keep(user, place, file.name, file); }
  /** Length and tempo are worked out by the program that first opens it. */
  know(track, { seconds, bpm, first }) { const good = (v, low, high) => Number.isFinite(v) && v >= low && v <= high ? v : null; this.store.run('UPDATE music_tracks SET seconds = COALESCE(?, seconds), bpm = COALESCE(?, bpm), first = COALESCE(?, first) WHERE id = ?', good(seconds, 0.01, 86400), good(bpm, 40, 240), good(first, 0, 60), track); }
  drop(track) { this.store.run('DELETE FROM music_tracks WHERE id = ?', track.id); this.forget(track.sha); }
  /** Somebody's account is gone, and their music with it. */
  gone(user) { for (const t of this.store.all('SELECT * FROM music_tracks WHERE by = ?', user)) this.drop(t); }
  tidy() { for (const { by } of this.store.all('SELECT DISTINCT by FROM music_tracks WHERE by NOT IN (SELECT id FROM users)')) this.gone(by); }
}
