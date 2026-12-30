// Keeps takes on this computer until they've safely arrived.
const open = () => new Promise((done, fail) => { const r = indexedDB.open('soul', 1); r.onupgradeneeded = () => r.result.createObjectStore('takes', { keyPath: 'id' }); r.onsuccess = () => done(r.result); r.onerror = () => fail(r.error); });
const run = async (mode, work) => { const db = await open(); try { return await new Promise((done, fail) => { const t = db.transaction('takes', mode), r = work(t.objectStore('takes')); t.oncomplete = () => done(r.result); t.onerror = t.onabort = () => fail(t.error); }); } finally { db.close(); } };
export const keep = take => run('readwrite', s => s.put(take));
export const kept = () => run('readonly', s => s.getAll());
export const let_go = id => run('readwrite', s => s.delete(id));
