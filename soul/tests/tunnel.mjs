#!/usr/bin/env node
// Stands in for cloudflared in tests: says what the real one says, without going anywhere. FAKE_TUNNEL picks how it goes.
import { appendFileSync } from 'node:fs';
const how = process.env.FAKE_TUNNEL ?? 'good', log = process.env.FAKE_TUNNEL_LOG;
if (log) appendFileSync(log, `${process.pid} ${process.argv.slice(2).join(' ')} HOME=${process.env.HOME}\n`);
if (how === 'refused') { console.error('ERR Error unmarshaling QuickTunnel response: status_code="429 Too Many Requests"'); process.exit(1); }
console.error('INF Requesting new quick Tunnel on trycloudflare.com... https://api.trycloudflare.com/tunnel');
if (how !== 'silent') setTimeout(() => console.error(`INF |  https://made-up-${process.pid}.trycloudflare.com  |\nINF Registered tunnel connection connIndex=0`), 150);
setInterval(() => {}, 1000);
