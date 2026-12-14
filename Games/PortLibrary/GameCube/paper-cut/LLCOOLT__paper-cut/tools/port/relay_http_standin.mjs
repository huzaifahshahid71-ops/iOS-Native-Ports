// The relay's web side for tests, over plain HTTP on 127.0.0.1: the real worker (port/relay/src/index.js) run
// under node with the Durable Object runtime mocked as port/relay/test/compat.mjs mocks it (each object's
// storage a Map, kept for this server's life). A game started with $TTYD_RELAY_HTTP=http://127.0.0.1:<PORT>
// sends its leaderboard, daily seed, raid and bingo requests here (port/settings/relay_util.h, http.cpp's
// localTestUrl), so a test reaches the worker's own answers without the real relay or TLS.
//
//   node tools/port/relay_http_standin.mjs <PORT> [--seed FILE] [--fill BOARD=N ...] [--fill-daily N] [--seconds S]
//   (a scenario starts it through tools/port/relay_http_standin.py, a user_gen script)
//
// --seed FILE: before serving, each line "METHOD PATH [BODY]" is sent through the worker as an address of its
// own would (a board with others' runs on it already); "#" lines are comments. Every request is logged as
// "[relay-standin] METHOD PATH -> STATUS FIRSTLINE". It runs until killed (testpass.py stops it).
import http from "node:http";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

const here = path.dirname(fileURLToPath(import.meta.url));
const worker = path.resolve(here, "../../port/relay/src/index.js");

// A Durable Object's storage, as the classes use it (compat.mjs's makeStorage)
function makeStorage() {
  const store = new Map();
  let alarm = null;
  const copy = (v) => (v === undefined ? undefined : structuredClone(v));
  return {
    get: async (k) =>
      Array.isArray(k) ? new Map(k.filter((x) => store.has(x)).map((x) => [x, copy(store.get(x))])) : copy(store.get(k)),
    put: async (k, v) => {
      if (k !== null && typeof k === "object") {
        for (const [kk, vv] of Object.entries(k)) {
          store.set(kk, copy(vv));
        }
      } else {
        store.set(k, copy(v));
      }
    },
    delete: async (k) => (Array.isArray(k) ? k.filter((x) => store.delete(x)).length : store.delete(k)),
    list: async ({ prefix = "" } = {}) =>
      new Map([...store.keys()].filter((k) => k.startsWith(prefix)).sort().map((k) => [k, copy(store.get(k))])),
    getAlarm: async () => alarm,
    setAlarm: async (t) => void (alarm = t),
    deleteAlarm: async () => void (alarm = null),
    deleteAll: async () => {
      store.clear();
      alarm = null;
    },
  };
}

// a binding's Durable Objects: one per name, made the first time it's asked for (compat.mjs's namespace)
function namespace(Cls, env) {
  const objects = new Map();
  return {
    idFromName: (name) => name,
    get: (id) => {
      if (!objects.has(id)) {
        objects.set(id, new Cls({ id: { toString: () => String(id) }, storage: makeStorage(), waitUntil() {} }, env));
      }
      return objects.get(id);
    },
  };
}

const args = process.argv.slice(2);
const port = Number(args[0]);
if (!Number.isInteger(port) || port <= 0 || port > 65535) {
  console.error("usage: node relay_http_standin.mjs <PORT> [--seed FILE]");
  process.exit(2);
}
const seedAt = args.indexOf("--seed");
const seedFile = seedAt >= 0 ? args[seedAt + 1] : null;

const mod = await import(pathToFileURL(worker).href);
const env = {};
for (const [binding, cls] of [["NOTES", "Notes"], ["ECHOES", "Echoes"], ["BOARDS", "Board"], ["DAILY", "Daily"],
                              ["RAID", "Raid"], ["BINGO", "Bingo"], ["LOBBY", "Lobby"], ["MAIL", "Mail"]]) {
  if (typeof mod[cls] === "function") {
    env[binding] = namespace(mod[cls], env);
  }
}
const ctx = { waitUntil() {}, passThroughOnException() {} };

async function through(method, pathAndQuery, body, address) {
  const init = { method, headers: { "CF-Connecting-IP": address } };
  if (body !== undefined && body !== null && method !== "GET" && method !== "HEAD") {
    init.body = body;
  }
  const res = await mod.default.fetch(new Request("https://relay" + pathAndQuery, init), env, ctx);
  const bytes = Buffer.from(await res.arrayBuffer());
  const first = bytes.toString("utf8").split("\n")[0].slice(0, 80);
  console.log(`[relay-standin] ${method} ${pathAndQuery.split("&name=")[0]} -> ${res.status} ${first}`);
  return { res, bytes };
}

if (seedFile !== null) {
  let n = 0;
  for (const line of fs.readFileSync(seedFile, "utf8").split(/\r?\n/)) {
    if (line.trim() === "" || line.startsWith("#")) {
      continue;
    }
    const [method, p, ...rest] = line.split(" ");
    await through(method, p, rest.length > 0 ? rest.join(" ") : undefined, "198.51.100." + ++n);
  }
}

// --fill BOARD=N: the first time a game asks for leaderboard BOARD (any disc and version: the game's own), N
// others' runs are put on it first, each from an address of its own (a replay's first byte 0x78, as the worker
// asks), 5, 6, 7... minutes long
const fills = new Map();
for (let i = 0; i < args.length; i++) {
  if (args[i] === "--fill" && i + 1 < args.length) {
    const [board, n] = args[i + 1].split("=");
    fills.set(board, Number(n) || 0);
  }
}
const filled = new Set();
// --fill-daily N: the same for the first request of a day's daily seed board (a look or a time sent): N others'
// times on it first (each
// 20, 21, 22... minutes, from an address of its own, as the game sends one)
const dailyAt = args.indexOf("--fill-daily");
const dailyFill = dailyAt >= 0 ? Number(args[dailyAt + 1]) || 0 : 0;
async function fillFirst(pathAndQuery) {
  const url = new URL("https://relay" + pathAndQuery);
  const day = url.pathname.match(/^\/daily\/(\d{8})$/);
  if (day && dailyFill > 0 && !filled.has("daily|" + day[1])) {
    filled.add("daily|" + day[1]);
    for (let i = 0; i < dailyFill; i++) {
      await through("GET", `/daily/${day[1]}?name=Runner%20${i + 1}&ms=${(20 + i) * 60000}&game=G8ME01&v=dev`,
                    undefined, "198.51.100." + (150 + i));
    }
    return;
  }
  const board = url.searchParams.get("board") || "";
  const key = board + "|" + url.searchParams.get("game") + "|" + url.searchParams.get("v");
  if (url.pathname !== "/board" || !fills.has(board) || filled.has(key)) {
    return;
  }
  filled.add(key);
  const replay = Buffer.concat([Buffer.from([0x78]), Buffer.alloc(63, 1)]);
  for (let i = 0; i < fills.get(board); i++) {
    const q = new URLSearchParams(url.searchParams);
    q.set("frames", String((5 + i) * 3600));
    q.set("name", "Runner " + (i + 1));
    await through("POST", "/board?" + q.toString(), replay, "198.51.100." + (100 + i));
  }
}

let fillChain = Promise.resolve();
const server = http.createServer((req, res) => {
  const chunks = [];
  req.on("data", (c) => chunks.push(c));
  req.on("end", async () => {
    try {
      // (one fill at a time, and every request waits for the fills before it: two requests at once never pass
      // a fill under way, as a time sent before the last seeded one did, r12 daily_standin_board)
      const fill = fillChain.then(() => fillFirst(req.url));
      fillChain = fill.catch(() => {});
      await fill;
      const body = chunks.length > 0 ? Buffer.concat(chunks) : undefined;
      const { res: answer, bytes } = await through(req.method, req.url, body, "127.0.0.1");
      const headers = {};
      answer.headers.forEach((v, k) => (headers[k] = v));
      headers["content-length"] = String(bytes.length);
      headers["connection"] = "close";
      res.writeHead(answer.status, headers);
      res.end(bytes);
    } catch (e) {
      console.log(`[relay-standin] ${req.method} ${req.url} -> 500 ${String(e).slice(0, 80)}`);
      res.writeHead(500, { "content-type": "text/plain", connection: "close" });
      res.end("standin error");
    }
  });
});
server.listen(port, "127.0.0.1", () => console.log(`[relay-standin] serving the worker on http://127.0.0.1:${port}`));
// --seconds S: gone after S seconds (a test's own server never outlives it; default 900)
const secondsAt = args.indexOf("--seconds");
const seconds = secondsAt >= 0 ? Number(args[secondsAt + 1]) || 900 : 900;
setTimeout(() => {
  console.log("[relay-standin] time's up");
  process.exit(0);
}, seconds * 1000).unref();
