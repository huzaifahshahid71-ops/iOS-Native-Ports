// The relay's letters from friends (0.6.0, src/index.js's Mail class): sending, taking, the key that claims a
// box, the box's limits, a letter's week and the relay's day, against a mock of the Durable Object runtime.
// Run before every deploy, with run_compat.sh (docs/ONLINE_RELAY.md):
//
//   node mail.mjs ../src/index.js     (exit 0 and "mail: N checks passed")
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
  let alarm = null;
  return {
    m,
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
    async deleteAll() {
      m.clear();
    },
    async list({ prefix }) {
      return new Map([...m].filter(([k]) => k.startsWith(prefix)));
    },
    async getAlarm() {
      return alarm;
    },
    async setAlarm(t) {
      alarm = t;
    },
    alarmAt: () => alarm,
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

// the Lobby (the day's meter), as the Worker has it
const lobby = new mod.Lobby({ id: { toString: () => "lobby" }, storage: storage() }, {});
const lobbyNs = {
  idFromName: (n) => n,
  get: () => ({ fetch: async (url, init) => lobby.fetch(new Request(String(url), init)) }),
};

function makeBox(env = {}) {
  const st = storage();
  return { box: new mod.Mail({ id: { toString: () => "mail-1" }, storage: st }, { LOBBY: lobbyNs, ...env }), st };
}

async function post(b, body, ip = "203.0.113.5", to = "K7P2QX9M") {
  const res = await b.box.fetch(new Request("https://relay/mail?to=" + to, {
    method: "POST", body, headers: { "CF-Connecting-IP": ip },
  }));
  return { status: res.status, text: String(res.body) };
}

const KEY = "0123456789abcdef0123456789abcdef";
const OTHER_KEY = "fedcba9876543210fedcba9876543210";

// --- a letter sent, then taken once ---
{
  const b = makeBox();
  const empty = await post(b, "take " + KEY);
  check("an empty box: no letters", empty.status === 200 && empty.text === "letters 0\n", empty);
  const sent = await post(b, "send ABCD2345 12 0");
  check("a letter sent", sent.status === 200 && /^ok [0-9a-f]{12}\n$/.test(sent.text), sent);
  now += 60e3;
  const two = await post(b, "send ABCD2345 3 9");
  check("a second", two.status === 200, two);
  const taken = await post(b, "take " + KEY);
  const lines = taken.text.trim().split("\n");
  check("both taken, oldest first", taken.status === 200 && lines[0] === "letters 2" && lines.length === 3, taken);
  check("a letter's line: id, from, phrase, word, when",
        /^[0-9a-f]{12} ABCD2345 12 0 \d+$/.test(lines[1]) && /^[0-9a-f]{12} ABCD2345 3 9 \d+$/.test(lines[2]), lines);
  const again = await post(b, "take " + KEY);
  check("taken letters are gone from the relay", again.text === "letters 0\n", again);
  check("the address isn't kept, only the key's hash",
        ![...b.st.m.values()].some((v) => JSON.stringify(v).includes("K7P2QX9M")) &&
        ![...b.st.m.values()].some((v) => JSON.stringify(v).includes(KEY)), [...b.st.m.keys()]);
  const thief = await post(b, "take " + OTHER_KEY);
  check("another key can't take the box's letters", thief.status === 403 && thief.text.startsWith("key:"), thief);
}

// --- what a letter may be ---
{
  const b = makeBox();
  const bad = async (body, why) => {
    const r = await post(b, body);
    check(why, r.status === 400 && r.text.startsWith("bad:"), r);
  };
  await bad("send ABCD2345 12", "a letter without its word");
  await bad("send abcd2345 12 0", "a sender that isn't an address");
  await bad("send ABCD2345 256 0", "a phrase past the numbers");
  await bad("send ABCD2345 1 1024", "a word past the numbers");
  await bad("send ABCD2345 hello there", "free text");
  await bad("take nothex", "a key that isn't one");
  await bad("read " + KEY, "neither send nor take");
  const self = await post(b, "send K7P2QX9M 1 1");
  check("a letter to its own sender's box", self.status === 400 && self.text.startsWith("self:"), self);
}

// --- one address's letters a day, the box's size ---
{
  const b = makeBox();
  for (let i = 0; i < 5; i++) {
    await post(b, "send ABCD2345 12 0", "198.51.100.1");
  }
  const sixth = await post(b, "send ABCD2345 12 0", "198.51.100.1");
  check("a sixth letter from one address today", sixth.status === 429 && sixth.text.startsWith("today:"), sixth);
  for (let i = 0; i < 15; i++) {
    await post(b, "send ABCD2345 13 0", "198.51.100." + (10 + Math.floor(i / 5)));
  }
  const full = await post(b, "send ABCD2345 13 0", "198.51.100.99");
  check("a full box refuses", full.status === 409 && full.text.startsWith("full:"), full);
  now += 24 * 3600e3;
  const tomorrow = await post(b, "take " + KEY);
  check("the box's twenty taken", tomorrow.text.startsWith("letters 20\n"), tomorrow.text.slice(0, 20));
  const next = await post(b, "send ABCD2345 12 0", "198.51.100.1");
  check("the next day, that address may write again", next.status === 200, next);
}

// --- a letter's week ---
{
  const b = makeBox();
  await post(b, "send ABCD2345 12 0");
  check("an alarm set for the week's end", b.st.alarmAt() === now + 7 * 24 * 3600e3, b.st.alarmAt());
  now += 7 * 24 * 3600e3 + 1000;
  const late = await post(b, "take " + KEY);
  check("a letter past its week isn't given", late.text === "letters 0\n", late);
  await post(b, "send ABCD2345 14 0");
  now += 8 * 24 * 3600e3;
  await b.box.alarm();
  check("the alarm empties a forgotten box", !b.st.m.has("l"), [...b.st.m.keys()]);
}

// --- the relay's day ---
{
  const b = makeBox();
  b.box.env.LOBBY = { idFromName: (n) => n, get: () => ({ fetch: async () => new MockResponse("budget 81000 100000 d\nhubs 0 30000") }) };
  const busy = await post(b, "send ABCD2345 12 0");
  check("a day mostly used: no letters sent", busy.status === 429 && busy.text.startsWith("today:"), busy);
  const take = await post(b, "take " + KEY);
  check("a day mostly used: letters still taken", take.status === 200, take);
}
{
  // every request counted in the day
  const before = String((await lobby.fetch(new Request("https://lobby/budget"))).body).match(/^budget (\d+)/)[1];
  const b = makeBox();
  await post(b, "take " + KEY);
  await post(b, "take " + KEY);
  const after = String((await lobby.fetch(new Request("https://lobby/budget"))).body).match(/^budget (\d+)/)[1];
  check("each request on the meter", Number(after) - Number(before) >= 4, [before, after]);
}

// --- the Worker's front door ---
{
  let named = null;
  const env = {
    MAIL: { idFromName: (n) => (named = n), get: () => ({ fetch: async () => new MockResponse("letters 0") }) },
  };
  const ask = async (path, method = "POST") =>
    (await mod.default.fetch(new Request("https://relay" + path, { method, body: method === "POST" ? "take " + KEY : undefined }), env)).status;
  check("a box's address", (await ask("/mail?to=K7P2QX9M")) === 200);
  check("the box named by a hash, not the address", named !== null && !named.includes("K7P2QX9M") && /^mail:[0-9a-f]{32}$/.test(named), named);
  check("not an address", (await ask("/mail?to=k7p2")) === 400);
  check("by GET", (await ask("/mail?to=K7P2QX9M", "GET")) === 400);
  const none = (await mod.default.fetch(new Request("https://relay/mail?to=K7P2QX9M", { method: "POST", body: "x" }), {})).status;
  check("a relay without the box binding", none === 404, none);
}

console.log("mail: " + passed + " checks passed" + (failed ? ", " + failed + " FAILED" : ""));
process.exit(failed ? 1 : 0);
