# Running a Soul server

People meet on a Soul server. It holds accounts, studios, files and project versions, and introduces people's computers to each other. Voices, DAW sound and screens then go straight from one computer to the other, encrypted; the server doesn't hear them.

**On your own computer:** in Soul, "Soul server", then "Start it". People on your network can reach it.

**By hand:** `npm ci && node build.mjs`, then `node dist-server/soul-server.mjs --data=/somewhere/soul --client=dist`. It needs Node 24 and nothing else.

| Setting | What it's for | Otherwise |
|---|---|---|
| `SOUL_PORT`, `SOUL_HOST` | Where it listens | 8787 on 127.0.0.1 |
| `SOUL_DATA` | The folder everything is kept in | `data` |
| `SOUL_CLIENT` | The built pages, so that people can join from a browser | `../dist` |
| `SOUL_SIGNUPS=closed` | Nobody new can make an account | open |
| `SOUL_ADMINS` | Names of accounts that handle reports, with commas | none |
| `SOUL_MAX_FILE_GB`, `SOUL_MAX_STUDIO_GB` | The biggest file, and the most a studio can hold | 1, 5 |
| `SOUL_STUN` | Helps two computers find each other through routers, with commas, such as `stun:stun.example.com:3478` | none |
| `SOUL_TURN`, `SOUL_TURN_SECRET` | A relay for the roughly one in ten connections that can't be direct: coturn with `use-auth-secret` | none |
| `SOUL_COURT=premium` | Only people given access may play basketball. The gym stays free. An administrator's `access` command wins over this | free |
| `SOUL_SEASON_DAYS` | How long a ranked season lasts | 90 |
| `SOUL_TRUST_PROXY=1` | Read visitors' addresses from the reverse proxy in front | off |

Settings also work as `--port=8787` and so on. They show in the list of running programs that way, so keep the relay's secret in the environment.

**On the internet** it needs HTTPS, from a reverse proxy that also passes WebSockets (`/ws`). Browsers don't allow microphones on pages without it. Without STUN and TURN, only people on the same network can hear each other.

**Backups.** `backups/` gets a copy of the database every night and keeps seven. The files themselves are in `blobs/`: copy both. To go back, stop the server, put a copy in place of `soul.db`, remove `soul.db-wal` and `soul.db-shm`, and start it.

**Updating and going back.** Stop it, copy the whole data folder, replace the program, start it. To go back, put the old program and the copied folder back; a newer database isn't promised to work with an older program.
