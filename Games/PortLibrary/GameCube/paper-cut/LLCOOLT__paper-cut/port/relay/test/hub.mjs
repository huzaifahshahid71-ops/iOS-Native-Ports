// The relay's hub lobbies (0.6.0, src/index.js's Hub class) and the hubs' share of the day (the Lobby's
// /budget second line), against a mock of the Durable Object runtime. Run before every deploy, with
// run_compat.sh (docs/ONLINE_RELAY.md):
//
//   node hub.mjs ../src/index.js     (exit 0 and "hub: N checks passed")
import { pathToFileURL } from "node:url";

class MockResponse {
  constructor(body, init = {}) {
    this.status = init.status ?? 200;
    this.webSocket = init.webSocket ?? null;
    this.headers = new Headers(init.headers ?? {});
    this.body = body;
  }
  async text() {
    return this.body === null || this.body === undefined ? "" : String(this.body);
  }
}
globalThis.Response = MockResponse;

class MockWS {
  constructor() {
    this.received = [];
    this.closed = null;
    this.attachment = null;
    this.tags = [];
  }
  send(m) {
    if (this.closed) {
      throw new Error("closed");
    }
    this.received.push(typeof m === "string" ? m : "B " + Buffer.from(m).toString("hex"));
  }
  close(code, reason) {
    if (!this.closed) {
      this.closed = { code, reason };
    }
  }
  serializeAttachment(a) {
    this.attachment = structuredClone(a);
  }
  deserializeAttachment() {
    return this.attachment === null ? null : structuredClone(this.attachment);
  }
}
globalThis.WebSocketPair = class {
  constructor() {
    this[0] = new MockWS();
    this[1] = new MockWS();
  }
};

let now = Date.UTC(2026, 10, 12, 12, 0, 0);
Date.now = () => now;

function storage() {
  const m = new Map();
  return {
    async get(k) {
      return Array.isArray(k) ? new Map(k.map((x) => [x, m.get(x)])) : m.get(k);
    },
    async put(k, v) {
      m.set(k, structuredClone(v));
    },
    async delete(k) {
      for (const x of Array.isArray(k) ? k : [k]) {
        m.delete(x);
      }
    },
    async list({ prefix }) {
      return new Map([...m].filter(([k]) => k.startsWith(prefix)));
    },
  };
}

const mod = await import(pathToFileURL(process.argv[2] || new URL("../src/index.js", import.meta.url).pathname).href);
let failed = 0;
let passed = 0;
function check(what, ok, got) {
  if (ok) {
    passed++;
  } else {
    failed++;
    console.log("FAIL " + what + (got !== undefined ? ": " + JSON.stringify(got) : ""));
  }
}

// one Lobby, as the Worker has it; a hub, its walkers
const lobby = new mod.Lobby({ id: { toString: () => "lobby" }, storage: storage() }, {});
const lobbyNs = {
  idFromName: (n) => n,
  get: () => ({ fetch: async (url, init) => lobby.fetch(new Request(String(url), init)) }),
};

function makeHub(env = {}) {
  const sockets = [];
  const ctx = {
    id: { toString: () => "hub-1" },
    acceptWebSocket(ws, tags) {
      ws.tags = tags;
      sockets.push(ws);
    },
    getWebSockets(tag) {
      return sockets.filter((ws) => ws.tags.includes(tag) && !ws.gone);
    },
  };
  return { hub: new mod.Hub(ctx, { LOBBY: lobbyNs, ...env }), sockets };
}

async function join(h, name) {
  const res = await h.hub.fetch(new Request(`https://relay/hub/gor1?hp=1&name=${encodeURIComponent(name)}`));
  return res.status === 101 ? h.sockets[h.sockets.length - 1] : res;
}

function pose(x) {
  const b = new Uint8Array(76);
  b[0] = 1;
  b[4] = x;
  return b.buffer;
}

// --- walkers come, see each other, and their poses ---
{
  const h = makeHub();
  const a = await join(h, "Ann");
  check("the first walker's place", a.received[0] === "hub 0 16", a.received);
  await h.hub.webSocketMessage(a, pose(7));
  const b = await join(h, "Bo B");
  check("a newcomer's place", b.received[0] === "hub 1 16", b.received);
  check("a newcomer told who's there", b.received[1] === "here 0 Ann", b.received);
  check("a newcomer gets the last pose", b.received[2] && b.received[2].startsWith("B 4c0001000000"), b.received);
  check("the others told who came", a.received.includes("here 1 Bo%20B"), a.received);
  await h.hub.webSocketMessage(b, pose(9));
  check("a pose passed on, framed with its length and slot", a.received.at(-1).startsWith("B 4c0101000000"), a.received.at(-1));
  check("a pose never comes back to its sender", !b.received.some((m) => m.startsWith("B 4c01")), b.received);

  // held to HUB_POSES_A_SECOND a second
  const before = a.received.length;
  for (let i = 0; i < 8; i++) {
    await h.hub.webSocketMessage(b, pose(i));
  }
  check("poses over five a second dropped", a.received.length - before === 4, a.received.length - before);
  now += 1000;
  await h.hub.webSocketMessage(b, pose(1));
  check("the next second's pose passes", a.received.length - before === 5, a.received.length - before);

  // not the hub's: dropped
  const n = a.received.length;
  await h.hub.webSocketMessage(b, new Uint8Array([1, 2, 3]).buffer);
  await h.hub.webSocketMessage(b, new Uint8Array([9, 0, 0, 0]).buffer);
  await h.hub.webSocketMessage(b, "hello");
  check("a message of no hub kind or size goes nowhere", a.received.length === n, a.received.slice(n));

  // an emote, then another too soon
  await h.hub.webSocketMessage(b, new Uint8Array([2, 3, 0, 0]).buffer);
  await h.hub.webSocketMessage(b, new Uint8Array([3, 0, 12, 0, 0, 0, 0, 0]).buffer);
  check("an emote passed on", a.received.at(-1) === "B 04010203" + "0000", a.received.at(-1));
  now += 2000;
  await h.hub.webSocketMessage(b, new Uint8Array([3, 0, 12, 0, 0, 0, 0, 0]).buffer);
  check("a set phrase after the gap passed on", a.received.at(-1) === "B 0801030" + "00c0000000000", a.received.at(-1));

  // leaving: the others told, its place free for the next
  b.gone = true;
  await h.hub.webSocketClose(b, 1000);
  check("the others told who left", a.received.at(-1) === "left 1", a.received.at(-1));
  const c = await join(h, "Cy");
  check("a left place is taken again", c.received[0] === "hub 1 16", c.received);
}

// --- a full hub, the day's budget ---
{
  const h = makeHub();
  for (let i = 0; i < 16; i++) {
    await join(h, "W" + i);
  }
  const res = await join(h, "Late");
  check("the 17th walker turned away", res.status === 409 && String(res.body).startsWith("full:"), res.status);
}
{
  // the hubs at their cap: a new walker turned away with "today"
  const h = makeHub({ RELAY_HUB_DAY_REQUESTS: "10" });
  const capped = { idFromName: (n) => n, get: () => ({ fetch: async () => new MockResponse("budget 50 100000 d\nhubs 10 10") }) };
  h.hub.env.LOBBY = capped;
  const res = await join(h, "Ann");
  check("hubs past their cap turned away", res.status === 429 && String(res.body).startsWith("today:"), res.status);
  h.hub.env.LOBBY = { idFromName: (n) => n, get: () => ({ fetch: async () => new MockResponse("budget 81000 100000 d\nhubs 0 30000") }) };
  const r2 = await join(h, "Ann");
  check("a day mostly used: hubs closed first", r2.status === 429, r2.status);
}

// --- the Lobby: the hubs' share counted on its own line ---
{
  const meter = (units, hub) =>
    lobby.fetch(new Request("https://lobby/meter", { method: "POST", body: JSON.stringify({ day: "x", units, hub }) }));
  await meter(2000, true);
  await meter(4000, false);
  const text = String((await lobby.fetch(new Request("https://lobby/budget"))).body);
  const m = text.match(/^budget (\d+) (\d+) \S+\nhubs (\d+) (\d+)/);
  check("/budget's two lines", m !== null, text);
  check("the hubs' share counted apart (with the walkers' closes above)", m && Number(m[3]) >= 100 && Number(m[3]) < 110 && Number(m[4]) === 30000, text);
  check("the day counts the hubs too", m && Number(m[1]) >= 300, text);
  // (0.7.0) the hubs' count and the day's health record never share a key: a health count, then a hub's meter,
  // and both still read right (before, /budget said "hubs NaN" and the day's health was written over)
  await lobby.fetch(new Request("https://lobby/count", { method: "POST", body: JSON.stringify({ h: { "join.host": 3 } }) }));
  await meter(2000, true);
  const t2 = String((await lobby.fetch(new Request("https://lobby/budget"))).body);
  check("hubs a number beside a day's health", /\nhubs \d+ \d+/.test(t2), t2);
  const health = String((await lobby.fetch(new Request("https://lobby/health"))).body);
  check("the day's health kept after a hub's meter", /joins: host 3,/.test(health), health.slice(0, 400));
}

// --- the flood cap closes a hub walker as a room's ---
{
  const h = makeHub();
  const a = await join(h, "Ann");
  for (let i = 0; i < 2100 && !a.closed; i++) { // (past the burst the cap takes: FLOOD_BURST_SECONDS of it)
    await h.hub.webSocketMessage(a, new Uint8Array([2, 0, 0, 0]).buffer);
  }
  check("a flood closed", a.closed && a.closed.code === 1008, a.closed);
}

// --- the Worker's front door ---
{
  const env = { HUBS: { idFromName: (n) => n, get: () => ({ fetch: async () => new MockResponse(null, { status: 101 }) }) } };
  const ask = async (path, up = true) =>
    (await mod.default.fetch(new Request("https://relay" + path, { headers: up ? { Upgrade: "websocket" } : {} }), env)).status;
  check("a hub's address", (await ask("/hub/tou3?hp=1")) === 101);
  check("no such place", (await ask("/hub/abc1?hp=1")) === 400);
  check("no such shard", (await ask("/hub/gor9?hp=1")) === 400);
  check("no hub protocol", (await ask("/hub/gor1")) === 400);
  check("not a WebSocket", (await ask("/hub/gor1?hp=1", false)) === 426);
}

console.log("hub: " + passed + " checks passed" + (failed ? ", " + failed + " FAILED" : ""));
process.exit(failed ? 1 : 0);
