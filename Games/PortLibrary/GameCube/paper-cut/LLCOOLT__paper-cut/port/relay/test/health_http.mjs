// GET /health, /health.json and /budget through the worker's front door, as an operator reads them: on a new
// relay, and on one whose storage still holds what a 0.6.0 relay wrote under the health records' own keys (its hubs'
// day count, a number or a string, under "h:<day>": a 0.6.0 relay's /health threw on it, Cloudflare's 500 "error
// code: 1101", and its /budget said "hubs NaN"). Each must answer 200 with a well-formed report, the day's counts
// added after it must show, and the legacy values must never be taken as counts.
//
//   node health_http.mjs new.mjs        (run_compat.sh runs it on this folder's worker)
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

function makeStorage() {
  const store = new Map();
  const copy = (v) => (v === undefined ? undefined : structuredClone(v));
  return {
    store,
    get: async (k) =>
      Array.isArray(k) ? new Map(k.filter((x) => store.has(x)).map((x) => [x, copy(store.get(x))])) : copy(store.get(k)),
    put: async (k, v) => void store.set(k, copy(v)),
    delete: async (k) => (Array.isArray(k) ? k.filter((x) => store.delete(x)).length : store.delete(k)),
    list: async ({ prefix = "" } = {}) =>
      new Map([...store.keys()].filter((k) => k.startsWith(prefix)).sort().map((k) => [k, copy(store.get(k))])),
  };
}

const mod = await import(pathToFileURL(process.argv[2]).href + "?" + Math.random());
const problems = [];
const check = (ok, what) => {
  if (!ok) {
    problems.push(what);
  }
};
const dayOf = (ago) => new Date(Date.now() - ago * 86400e3).toISOString().slice(0, 10);

// one relay: the worker's front door, its Lobby on a storage seeded with seed
function relay(seed) {
  const storage = makeStorage();
  for (const [k, v] of Object.entries(seed)) {
    storage.store.set(k, v);
  }
  const env = { RELAY_DAY_REQUESTS: "100000" };
  const lobby = new mod.Lobby({ id: { toString: () => "lobby" }, storage }, env);
  env.LOBBY = {
    idFromName: (n) => n,
    get: () => ({ fetch: async (url, init) => lobby.fetch(url instanceof Request ? url : new Request(url, init)) }),
  };
  let ip = 0;
  const get = async (path, init = {}) => {
    try {
      const res = await mod.default.fetch(
        new Request("https://relay" + path, { ...init, headers: { "CF-Connecting-IP": "198.51.100." + (++ip % 250) } }),
        env);
      return { status: res.status, text: await res.text() };
    } catch (e) {
      return { status: 500, text: "threw: " + (e && e.message) }; // (Cloudflare's 1101)
    }
  };
  return { get, storage, lobby };
}

async function read(r, label) {
  const text = await r.get("/health");
  const json = await r.get("/health.json");
  const budget = await r.get("/budget");
  check(text.status === 200 && text.text.startsWith("Paper Cut relay: health"), `${label}: /health ${text.status} ${text.text.slice(0, 80)}`);
  check(json.status === 200, `${label}: /health.json ${json.status} ${json.text.slice(0, 80)}`);
  check(budget.status === 200 && /^budget \d+ \d+ \d{4}-\d\d-\d\d\nhubs \d+ \d+/.test(budget.text),
        `${label}: /budget ${budget.status} ${JSON.stringify(budget.text)}`);
  let rep = null;
  try {
    rep = JSON.parse(json.text);
  } catch {
    problems.push(`${label}: /health.json isn't JSON`);
    return null;
  }
  check(Array.isArray(rep.days) && rep.days.length === 14, `${label}: ${rep.days && rep.days.length} days, not 14`);
  const c = rep.days[0].counts;
  for (const g of ["rooms", "join", "refused", "resume", "end", "close", "room_end", "play", "error"]) {
    check(c[g] && typeof c[g] === "object", `${label}: today has no ${g} counts`);
  }
  for (const d of rep.days) {
    for (const [g, names] of Object.entries(d.counts)) {
      for (const [n, v] of Object.entries(names)) {
        check(Number.isInteger(v) && v >= 0, `${label}: ${d.day} ${g}.${n} = ${v}`);
      }
    }
  }
  return rep;
}

// a new relay
const fresh = relay({});
const repFresh = await read(fresh, "a new relay");
check(repFresh && repFresh.days[0].counts.rooms.opened === 0, "a new relay: rooms counted from nowhere");

// a relay deployed over a 0.6.0 one's storage: today's and yesterday's "h:" the hubs' count (a number, a string)
const legacy = relay({
  ["h:" + dayOf(0)]: 1234,
  ["h:" + dayOf(1)]: "567",
  ["h:" + dayOf(3)]: { c: { "rooms.opened": 2 }, peak: { players: 3, rooms: 1 }, live: { players: 0, rooms: 0 } },
  ["d:" + dayOf(0)]: 20 * 64,
  "r:room-AAAA": { players: 2, list: null, listedAt: 0, at: Date.now() },
});
const rep1 = await read(legacy, "over a 0.6.0 relay");
check(rep1 && rep1.days[3].counts.rooms.opened === 2, "over a 0.6.0 relay: a real day's record lost");
check(rep1 && rep1.now.players === 2 && rep1.now.rooms === 1, "over a 0.6.0 relay: the room online not counted");
// a room's report after it (the day's first counts): today's record made anew, the legacy value replaced
let rep;
try {
  rep = await legacy.lobby.fetch(new Request("https://lobby/report", {
    method: "POST",
    body: JSON.stringify({ id: "room-BBBB", players: 2, h: { "rooms.opened": 1, "join.host": 1, "close.c1006": 1 } }),
  }));
} catch (e) {
  rep = { status: 500, text: async () => String(e) };
}
check(rep.status === 200, "over a 0.6.0 relay: a room's report refused (" + (await rep.text()).slice(0, 60) + ")");
const rep2 = await read(legacy, "over a 0.6.0 relay, after a report");
check(rep2 && rep2.days[0].counts.rooms.opened === 1 && rep2.days[0].counts.close.c1006 === 1,
      "over a 0.6.0 relay: the day's counts after it don't show");
check(rep2 && rep2.days[1].counts.rooms.opened === 0, "over a 0.6.0 relay: a hub count read as counts");

console.log("health over http: /health, /health.json and /budget on a new relay and over a 0.6.0 one's storage, " +
            (problems.length === 0 ? "as they should be" : "PROBLEMS"));
if (problems.length > 0) {
  console.log("HEALTH_HTTP: " + problems.join("\nHEALTH_HTTP: "));
  process.exit(1);
}
