// Direct lines between people: voice, a shared screen, and a separate channel for music.
// Some networks don't let two computers find each other. Then voice and music go through the server, a little later but just as good.
const PATIENCE = 6000;
/** `say(to, data)` passes a message through the server. */
export class Mesh {
  constructor(say, calls) { this.say = say; this.calls = calls; this.lines = new Map(); this.servers = []; this.mic = null; this.screen = null; this.talking = false; this.whisper = null; this.since = new Map(); }
  get ids() { return [...this.lines.keys()]; }
  open(id, me) {
    if (this.lines.has(id)) return this.lines.get(id);
    const pc = new RTCPeerConnection({ iceServers: this.servers, bundlePolicy: 'max-bundle' }), line = { id, pc, polite: me < id, tag: Math.random().toString(36).slice(2, 10), theirs: null, making: false, ignoring: false, waiting: [], opened: performance.now() };
    this.lines.set(id, line); this.wait(id);
    // Both sides make the music channel by number, so neither has to go first.
    const music = line.music = pc.createDataChannel('music', { negotiated: true, id: 1, ordered: false, maxPacketLifeTime: 600 });
    music.binaryType = 'arraybuffer';
    music.onmessage = e => this.calls.music(id, e.data);
    music.onopen = () => this.calls.changed(id, 'open');
    music.onclose = () => { if (this.lines.get(id) === line) this.close(id); };      // they hung up, so make room for a new line
    pc.onicecandidate = ({ candidate }) => this.tell(line, { candidate: candidate?.toJSON() ?? null });
    pc.ontrack = ({ track }) => { if (this.lines.get(id) !== line) return; if (track.kind === 'audio') { line.audio = track; this.calls.voice(id, track); } else { line.video = track; track.onunmute = track.onmute = () => this.calls.changed(id, 'video'); this.calls.changed(id, 'video'); }};
    // The side that answers has nothing to offer before it has been asked. Two first offers that cross can leave a line that never opens.
    pc.onnegotiationneeded = async () => { if (!line.polite && !pc.remoteDescription) return; try { line.making = true; await pc.setLocalDescription(); this.tell(line, { description: pc.localDescription.toJSON() }); } catch { /* closed meanwhile */ } finally { line.making = false; } };
    pc.onconnectionstatechange = () => { this.calls.changed(id, pc.connectionState); if (pc.connectionState === 'failed') pc.restartIce(); if (pc.connectionState === 'connected') { line.worked = true; this.since.delete(id); } else if (line.worked) this.wait(id, pc.connectionState === 'failed' ? PATIENCE : 0); if (line.worked && line.audio && this.direct(id)) this.calls.voice(id, line.audio); };
    // The side with the smaller id offers; the other answers with the same places for voice and picture.
    if (line.polite) { line.voice = pc.addTransceiver('audio', { direction: 'sendrecv' }).sender; line.picture = pc.addTransceiver('video', { direction: 'sendrecv' }).sender; this.fill(line); }
    return line;
  }
  direct(id) { return this.lines.get(id)?.pc.connectionState === 'connected'; }
  /** From now on this line is being waited for. One that was away for a moment, between two tries, has waited all along. */
  wait(id, already = 0) { const w = this.since.get(id), now = performance.now(); if (!w || (w.gone && now - w.gone > 3000)) this.since.set(id, { at: now - already, gone: 0 }); else { w.gone = 0; if (already) w.at = Math.min(w.at, now - already - 1); } }
  /** Who there should be a line to, also when it's the other side that opens it. */
  want(ids) { for (const id of ids) if (!this.lines.has(id)) this.wait(id); for (const [id, w] of this.since) if (!ids.has(id) && !this.lines.has(id)) w.gone ||= performance.now(); }
  /** Whoever has been waited for long enough: their sound goes the other way round. */
  around(id) { const w = this.since.get(id), now = performance.now(); return !!w && !this.direct(id) && !(w.gone && now - w.gone > 3000) && now - w.at > PATIENCE; }
  get detours() { return [...this.since.keys()].filter(id => this.around(id)); }
  forget(id) { this.close(id); this.since.delete(id); }
  async fill(line) {
    if (!line.voice) return;
    // Each line has a copy of the microphone, so that a whisper can go to one person only.
    if (line.micFrom !== this.mic) { line.micFrom = this.mic; line.mic?.stop(); line.mic = this.mic?.clone() ?? null; if (line.mic) line.mic.enabled = false; await line.voice.replaceTrack(line.mic).catch(() => {}); }
    if (line.mic) line.mic.enabled = this.talking && (!this.whisper || this.whisper === line.id);
    if (line.screenFrom !== this.screen) { line.screenFrom = this.screen; await line.picture.replaceTrack(this.screen).catch(() => {}); }
  }
  /** How long their voice is on its way, in seconds: over the line, and waiting here until it plays evenly. */
  async lateness(id) { const line = this.lines.get(id); if (this.around(id)) return this.calls.held(id); if (line?.pc.connectionState !== 'connected') return null; let way = null, held = 0; try { for (const s of (await line.pc.getStats()).values()) { if (s.type === 'candidate-pair' && s.nominated && s.currentRoundTripTime !== undefined) way = s.currentRoundTripTime / 2; if (s.type === 'inbound-rtp' && s.kind === 'audio' && s.jitterBufferEmittedCount) { const [d, n] = line.held ?? [0, 0]; held = s.jitterBufferEmittedCount > n ? (s.jitterBufferDelay - d) / (s.jitterBufferEmittedCount - n) : 0; line.held = [s.jitterBufferDelay, s.jitterBufferEmittedCount]; } } } catch { return null; } return way === null ? null : Math.min(0.8, way + held + 0.045); }
  /** Every message says which line it's from and which it's for, so one from before a reconnection can't confuse a new line. */
  tell(line, data) { if (this.lines.get(line.id) === line) this.say(line.id, { ...data, from: line.tag, to: line.theirs }); }
  async hear(id, me, data) {
    let line = this.lines.get(id);
    if (line && data.to && data.to !== line.tag) return;
    if (line?.theirs && data.from && data.from !== line.theirs) { if (data.description?.type !== 'offer') return; this.close(id); line = null; }
    if (data.lost) { if (line?.tag === data.lost) { this.close(id); if (me < id) this.open(id, me); } return; }
    // Part of a line this side has already hung up, such as when they came in twice: they're waiting for an answer that won't come.
    if (!line && 'candidate' in data) { this.say(id, { lost: data.from }); return; }
    line ??= this.open(id, me);
    line.theirs ??= data.from ?? null;
    const { pc } = line;
    try {
      if (data.description) {
        const { description } = data;
        if (!['offer', 'answer', 'rollback'].includes(description.type)) return;
        const clash = description.type === 'offer' && (line.making || (pc.signalingState !== 'stable' && !line.settling));      // an answer that's still going in makes room for an offer
        line.ignoring = !line.polite && clash;
        if (line.ignoring) return;
        line.settling = description.type === 'answer';
        try { await pc.setRemoteDescription(description); } finally { line.settling = false; }
        for (const c of line.waiting.splice(0)) await pc.addIceCandidate(c).catch(() => {});
        if (description.type === 'offer') {
          if (!line.voice) { const [a, b] = pc.getTransceivers(); if (a && b) { a.direction = b.direction = 'sendrecv'; line.voice = a.sender; line.picture = b.sender; await this.fill(line); } }
          await pc.setLocalDescription();
          this.tell(line, { description: pc.localDescription.toJSON() });
        }
      } else if ('candidate' in data) {
        if (!pc.remoteDescription) line.waiting.push(data.candidate ?? undefined);
        else await pc.addIceCandidate(data.candidate ?? undefined).catch(error => { if (!line.ignoring) throw error; });
      }
    } catch (error) { console.warn('line', error.message); }
  }
  setMic(track) { this.mic = track; for (const line of this.lines.values()) this.fill(line); }
  setTalking(on, whisper = null) { this.talking = on; this.whisper = whisper; for (const line of this.lines.values()) if (line.mic) line.mic.enabled = on && (!whisper || whisper === line.id); }
  setScreen(track) { this.screen = track; for (const line of this.lines.values()) this.fill(line); }
  /** Sends a piece of music to everyone, except down a line that's already full. */
  music(bytes) { let sent = 0; for (const { music } of this.lines.values()) if (music.readyState === 'open' && music.bufferedAmount < 400000) { try { music.send(bytes); ++sent; } catch { /* closing */ } } return sent + (this.detours.length ? this.calls.around(2, this.detours, bytes) : 0); }
  close(id) { const line = this.lines.get(id); if (!line) return; this.lines.delete(id); if (line.worked) this.since.delete(id); const w = this.since.get(id); if (w) w.gone = performance.now(); line.mic?.stop(); line.pc.onconnectionstatechange = line.pc.onnegotiationneeded = line.pc.ontrack = line.pc.onicecandidate = null; line.pc.close(); this.calls.closed(id); }
  closeAll() { for (const id of this.ids) this.close(id); this.since.clear(); }
  async stats(id) {
    const line = this.lines.get(id);
    if (!line) return this.around(id) ? { state: 'around' } : null;
    const out = { state: this.around(id) ? 'around' : line.pc.connectionState };
    for (const r of (await line.pc.getStats()).values()) {
      if (r.type === 'candidate-pair' && r.nominated && r.state === 'succeeded') { out.trip = r.currentRoundTripTime; out.up = r.availableOutgoingBitrate; const local = (await line.pc.getStats()).get(r.localCandidateId); out.way = local?.candidateType; }
      if (r.type === 'inbound-rtp' && r.kind === 'audio') { out.jitter = r.jitter; out.lost = r.packetsLost; out.voiceDelay = r.jitterBufferEmittedCount ? r.jitterBufferDelay / r.jitterBufferEmittedCount : 0; }
    }
    return out;
  }
}
