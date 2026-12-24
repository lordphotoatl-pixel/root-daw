// What an administrator can say, in the court's own box or with tools/sports.mjs. One line is one command.
export const HELP = `access free | premium            who may use the court: everyone, or only people given access
grant <name> [days]              give someone the court, for good or for some days
revoke <name>                    take that back
who <name>                       level, rating, attributes, access
tournament new "<name>" <single|double> <1|2|3|5> <half|full> <most> <minutes from now>
tournament start <id>            start now with whoever has signed up
tournament cancel <id>
tournament winner <id> <game> <entrant>    decide a game that couldn't be played
tournaments                      what's on, with ids
season                           which one it is and when it ends
season end                       close it now: trophies, and ratings halfway back to the middle
flags                            people whose timing looked like a machine's
flags close <number>
reset <name>                     take someone's rating, XP and attributes back to the start`;

export function command(line, { store, progress, tournaments, by = null, audit = () => {}, access }) {
  const words = [...String(line).matchAll(/"([^"]*)"|(\S+)/g)].map(m => m[1] ?? m[2]), [what, ...rest] = words, bad = why => { throw Object.assign(new Error(why), { said: true }); };
  const user = name => store.get('SELECT id, name FROM users WHERE name = ?', name ?? '') ?? bad(`Nobody is called ${name ?? '(nothing)'}.`);
  const did = (text, detail) => { audit(text, detail); return `${text}${detail ? `: ${detail}` : ''}`; };
  switch (what) {
    case 'access': if (!['free', 'premium'].includes(rest[0])) return `The court is ${access.mode()}.`; access.setMode(rest[0]); return did('court access', rest[0]);
    case 'grant': { const u = user(rest[0]), days = Number(rest[1]); access.grant(u.id, days > 0 ? days : null, 'admin'); return did('gave the court', `${u.name}${days > 0 ? `, ${days} days` : ''}`); }
    case 'revoke': { const u = user(rest[0]); access.revoke(u.id); return did('took back the court', u.name); }
    case 'who': { const u = user(rest[0]), p = progress.page(u.id); return `${u.name}: level ${p.level}, ${p.xp} XP, ${p.rank.name}${p.rating ? ` ${p.rating}` : ''}, ${Object.entries(p.attrs).map(([k, v]) => `${k} ${v}`).join(', ')}, court ${access.may(u.id) ? 'open' : 'closed'}`; }
    case 'reset': { const u = user(rest[0]); store.together(() => { for (const t of ['players', 'stats', 'days', 'xp', 'workouts']) store.run(`DELETE FROM sports_${t} WHERE user = ?`, u.id); }); return did('reset', u.name); }
    case 'tournaments': return tournaments.list().map(t => `${t.id}  ${t.status}  ${t.name}, ${t.size}v${t.size} ${t.kind}, ${t.count}/${t.most}, ${new Date(t.starts).toISOString()}`).join('\n') || 'None.';
    case 'tournament': {
      const [act, a, b, c, d, e, f] = rest;
      if (act === 'new') { const t = tournaments.create(by, { name: a, kind: b, size: Number(c), court: d, most: Number(e), starts: Date.now() + (Number(f) || 0) * 60000 }, true); return did('made a tournament', `${t.name} ${t.id}`); }
      const t = tournaments.get(String(a));
      if (act === 'start') { if (t.status !== 'open') bad('It has started already.'); tournaments.begin(t); return did('started a tournament', t.name); }
      if (act === 'cancel') { tournaments.cancel(by, t.id, true); return did('called off a tournament', t.name); }
      if (act === 'winner') { tournaments.result(t.id, String(b), String(c)); return did('decided a game', `${t.name} ${b}`); }
      return bad('Say new, start, cancel or winner.');
    }
    case 'season': { if (rest[0] === 'end') { const s = progress.season(true); return did('closed the season', `now season ${s.id}`); } const s = progress.season(); return `Season ${s.id}, until ${new Date(s.ends).toISOString().slice(0, 10)}.`; }
    case 'flags': { if (rest[0] === 'close') { store.run('UPDATE sports_flags SET closed = 1 WHERE id = ?', Number(rest[1])); return did('closed a flag', rest[1]); } return store.all('SELECT f.id, f.why, f.at, u.name FROM sports_flags f JOIN users u ON u.id = f.user WHERE closed = 0 ORDER BY f.id').map(f => `${f.id}  ${f.name}: ${f.why}, ${new Date(f.at).toISOString()}`).join('\n') || 'None.'; }
    case 'help': case undefined: return HELP;
    default: return bad(`There’s no “${what}”. Say help.`);
  }
}
