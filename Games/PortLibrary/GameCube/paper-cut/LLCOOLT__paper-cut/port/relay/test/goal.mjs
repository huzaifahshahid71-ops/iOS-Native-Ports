// The relay's weekend goal (src/index.js's Goal class): the week's goal by the rotation, adds over its weekend
// only, for its own goal and within its most, the helpers counted once a device, an address's adds a day, nothing
// of the sender kept but hashes, and the Worker's front door (a relay without the binding answers 404), against a
// mock of the Durable Object runtime. Run before every deploy, with run_compat.sh (docs/ONLINE_RELAY.md):
//
//   node goal.mjs ../src/index.js     (exit 0 and "goal: N checks passed")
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

// a Saturday: 2026-11-28 12:00 UTC (week 2969's weekend)
let now = Date.UTC(2026, 10, 28, 12, 0, 0);
Date.now = () => now;
const week = Math.floor((Math.floor(now / 86400e3) + 3) / 7);

function storage() {
  const m = new Map();
  let alarm = null;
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
    async deleteAll() {
      m.clear();
    },
    async getAlarm() {
      return alarm;
    },
    async setAlarm(t) {
      alarm = t;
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

function makeGoal() {
  const st = storage();
  return { obj: new mod.Goal({ id: { toString: () => "goal-1" }, storage: st }, {}), st };
}

async function post(g, body, ip = "203.0.113.5", w = week) {
  const res = await g.obj.fetch(new Request("https://relay/goal/" + w, {
    method: "POST", body, headers: { "CF-Connecting-IP": ip },
  }));
  return { status: res.status, text: String(res.body) };
}

async function get(g, w = week) {
  const res = await g.obj.fetch(new Request("https://relay/goal/" + w));
  return { status: res.status, text: String(res.body) };
}

const kind = (week * 5 + 3) % 8;
const token = (n) => n.toString(16).padStart(16, "0");

// --- the week's goal, an add, the line back ---
{
  const g = makeGoal();
  const empty = (await get(g)).text.trim().split(" ");
  check("the week's line", empty[0] === "goal" && Number(empty[1]) === week && Number(empty[2]) === kind, empty);
  check("nothing yet, open on a Saturday", empty[4] === "0" && empty[5] === "0" && empty[6] === "1", empty);
  const added = (await post(g, "add " + kind + " 120 " + token(1))).text.trim().split(" ");
  check("an add counted", added[4] === "120" && added[5] === "1", added);
  const again = (await post(g, "add " + kind + " 30 " + token(1), "198.51.100.9")).text.trim().split(" ");
  check("the same device again: one helper still", again[4] === "150" && again[5] === "1", again);
  const other = (await post(g, "add " + kind + " 5 " + token(2), "198.51.100.10")).text.trim().split(" ");
  check("another device: two helpers", other[4] === "155" && other[5] === "2", other);
  const kept = JSON.stringify([...g.st.m.values()]);
  check("no address kept", !kept.includes("203.0.113.5") && !kept.includes("198.51.100"), kept);
  check("no token kept", !kept.includes(token(1)) && !kept.includes(token(2)), kept);
}

// --- what an add may be ---
{
  const g = makeGoal();
  const bad = async (body, why) => {
    const r = await post(g, body);
    check(why, r.status === 400 && r.text.startsWith("bad:"), r);
  };
  await bad("add " + ((kind + 1) % 8) + " 10 " + token(3), "another goal's kind");
  await bad("add " + kind + " 0 " + token(3), "nothing added");
  await bad("add " + kind + " 99999999 " + token(3), "past the goal's most for one session");
  await bad("add " + kind + " 10 hello", "not a token");
  await bad("take " + kind + " 10 " + token(3), "not an add");
  check("nothing counted of the refused", (await get(g)).text.trim().split(" ")[4] === "0");
}

// --- the weekend only ---
{
  const g = makeGoal();
  const saved = now;
  now = Date.UTC(2026, 10, 25, 12, 0, 0); // that week's Wednesday
  const closed = await post(g, "add " + kind + " 10 " + token(4));
  check("a Wednesday: closed", closed.status === 409 && closed.text.startsWith("closed:"), closed);
  check("its line says so", (await get(g)).text.trim().split(" ")[6] === "0");
  now = Date.UTC(2026, 10, 30, 5, 0, 0); // the Monday after, before 06:00
  check("Monday early: still open", (await post(g, "add " + kind + " 10 " + token(4))).status === 200);
  now = Date.UTC(2026, 10, 30, 7, 0, 0);
  check("Monday after 06:00: closed", (await post(g, "add " + kind + " 10 " + token(4))).status === 409);
  now = saved;
}

// --- an address's day ---
{
  const g = makeGoal();
  let refused = null;
  for (let i = 0; i < 6 && refused === null; i++) {
    const r = await post(g, "add " + kind + " 1 " + token(10 + i), "192.0.2.99");
    if (r.status !== 200) {
      refused = { i, r };
    }
  }
  check("four adds a day from one address", refused !== null && refused.i === 4 && refused.r.status === 429, refused);
}

// --- the front door ---
{
  const worker = mod.default;
  const res = await worker.fetch(new Request("https://relay/goal/" + week), {});
  check("no binding: not here", res.status === 404, { status: res.status, body: String(res.body) });
}

console.log((failed === 0 ? "" : failed + " FAILED, ") + "goal: " + passed + " checks passed");
process.exit(failed === 0 ? 0 : 1);
