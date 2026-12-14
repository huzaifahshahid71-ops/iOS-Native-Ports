// The relay's paper echoes (0.6.0, src/index.js's Echoes class): an echo kept and sent back, what an echo
// may be, the newest kept per map, one address's per map and per day, old ones dropped, nothing of the
// sender kept but a hash, and the Worker's front door (a relay without the binding answers 404), against a
// mock of the Durable Object runtime. Run before every deploy, with run_compat.sh (docs/ONLINE_RELAY.md):
//
//   node echoes.mjs ../src/index.js     (exit 0 and "echoes: N checks passed")
import { pathToFileURL } from "node:url";

class MockResponse {
  constructor(body, init = {}) {
    this.status = init.status ?? 200;
    this.headers = new Headers(init.headers ?? {});
    this.body = body;
  }
  async text() {
    return this.body === null || this.body === undefined ? "" : String(this.body);
  }
}
globalThis.Response = MockResponse;

let now = Date.UTC(2026, 10, 12, 12, 0, 0);
Date.now = () => now;

function storage() {
  const m = new Map();
  return {
    m,
    async get(k) {
      return m.get(k);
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

function makeArea() {
  const st = storage();
  return { obj: new mod.Echoes({ id: { toString: () => "echoes-1" }, storage: st }, {}), st };
}

async function post(a, body, ip = "203.0.113.5", area = "gor") {
  const res = await a.obj.fetch(new Request("https://relay/echoes?area=" + area, {
    method: "POST", body, headers: { "CF-Connecting-IP": ip },
  }));
  return { status: res.status, text: String(res.body) };
}

async function get(a, area = "gor") {
  const res = await a.obj.fetch(new Request("https://relay/echoes?area=" + area));
  return { status: res.status, text: String(res.body) };
}

// a walk of n samples, starting at x0 (each "x,y,z,dir,pose")
function walk(n, x0 = 0) {
  return Array.from({ length: n }, (_, i) => `${x0 + i * 12},0,${-20 + i},9,1`).join(" ");
}

// --- an echo left, then fetched ---
{
  const a = makeArea();
  const empty = await get(a);
  check("an empty area: no echoes", empty.status === 200 && empty.text === "echoes 0\n", empty);
  const sent = await post(a, "echo gor_01 0 250 " + walk(24));
  check("an echo left", sent.status === 200 && sent.text === "ok\n", sent);
  const got = await get(a);
  const lines = got.text.trim().split("\n");
  check("it comes back", lines[0] === "echoes 1" && lines.length === 2, got);
  check("its line: map, hero, every, the samples as sent", lines[1] === "gor_01 0 250 " + walk(24), lines[1]);
  check("nothing of the sender kept but a hash",
        ![...a.st.m.values()].some((v) => JSON.stringify(v).includes("203.0.113.5")), [...a.st.m.values()]);
  check("no hash sent to the games", !/[0-9a-f]{16}/.test(got.text), got.text);
}

// --- what an echo may be ---
{
  const a = makeArea();
  const bad = async (body, why) => {
    const r = await post(a, body);
    check(why, r.status === 400 && r.text.startsWith("bad:"), r);
  };
  await bad("echo gor_01 0 250 " + walk(3), "too few samples");
  await bad("echo gor_01 0 250 " + walk(41), "too many samples");
  await bad("echo tik_01 0 250 " + walk(8), "a map of another area");
  await bad("echo gor_01 16 250 " + walk(8), "a hero past the numbers");
  await bad("echo gor_01 0 50 " + walk(8), "samples too close together");
  await bad("echo gor_01 0 5000 " + walk(8), "samples too far apart");
  await bad("echo gor_01 0 250 " + walk(7) + " 1,2,3,36,0", "a facing past 35");
  await bad("echo gor_01 0 250 " + walk(7) + " 1,2,3,0,16", "a pose past the numbers");
  await bad("echo gor_01 0 250 " + walk(7) + " 99999,0,0,0,0", "a place out of bounds");
  await bad("echo gor_01 0 250 " + walk(7) + " hello", "free text");
  await bad("note gor_01 0 250 " + walk(8), "not an echo");
  const big = await post(a, "echo gor_01 0 250 " + walk(7) + " " + "1".repeat(1100));
  check("a body past the size limit", big.status === 400, big);
  check("nothing kept of the refused", (await get(a)).text === "echoes 0\n");
}

// --- the newest kept and shown, one address's per map, its day ---
{
  const a = makeArea();
  for (let i = 0; i < 15; i++) {
    now += 1000;
    await post(a, "echo gor_02 1 250 " + walk(8, i * 100), "198.51.100." + (i + 1));
  }
  check("a map keeps its newest twelve", a.st.m.get("m:gor_02").length === 12, a.st.m.get("m:gor_02").length);
  const got = (await get(a)).text.trim().split("\n");
  check("three a map sent, newest first", got[0] === "echoes 3" && got[1] === "gor_02 1 250 " + walk(8, 1400), got);
  // one address: at most two on a map, a third replaces its oldest
  for (let i = 0; i < 3; i++) {
    now += 1000;
    await post(a, "echo gor_03 0 250 " + walk(8, i * 500), "192.0.2.7");
  }
  const mine = a.st.m.get("m:gor_03");
  check("one address keeps two on a map", mine.length === 2 && mine[0].s === walk(8, 500) && mine[1].s === walk(8, 1000),
        mine.map((e) => e.s.slice(0, 8)));
  // the day's allowance (60 an area)
  let refused = null;
  for (let i = 0; i < 61 && refused === null; i++) {
    const r = await post(a, "echo gor_04 0 250 " + walk(8), "192.0.2.99");
    if (r.status !== 200) {
      refused = [i, r];
    }
  }
  check("an address's 61st echo in an area today", refused !== null && refused[0] === 60 && refused[1].status === 429 &&
        refused[1].text.startsWith("today:"), refused);
  now += 24 * 3600e3;
  check("the next day, it may again", (await post(a, "echo gor_04 0 250 " + walk(8), "192.0.2.99")).status === 200);
}

// --- old echoes go ---
{
  const a = makeArea();
  await post(a, "echo gor_05 0 250 " + walk(8));
  now += 15 * 24 * 3600e3;
  check("an echo past two weeks isn't sent", (await get(a)).text === "echoes 0\n");
  await post(a, "echo gor_05 0 250 " + walk(8, 9));
  check("and is dropped when the map is next written", a.st.m.get("m:gor_05").length === 1);
}

// --- the Worker's front door ---
{
  let named = null;
  const env = {
    ECHOES: { idFromName: (n) => (named = n), get: () => ({ fetch: async () => new MockResponse("echoes 0") }) },
  };
  const ask = async (path, e = env) => (await mod.default.fetch(new Request("https://relay" + path), e)).status;
  check("an area's echoes", (await ask("/echoes?area=gor")) === 200);
  check("named by the area", named === "echoes:gor", named);
  check("not an area", (await ask("/echoes?area=GOR1")) === 400);
  check("a relay without the echoes binding", (await ask("/echoes?area=gor", {})) === 404);
}

console.log("echoes: " + passed + " checks passed" + (failed ? ", " + failed + " FAILED" : ""));
process.exit(failed ? 1 : 0);
