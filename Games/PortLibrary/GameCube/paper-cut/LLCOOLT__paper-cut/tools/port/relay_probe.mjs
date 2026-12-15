// relay_probe.mjs: a host and a guest in a room of their own on a relay (the local `wrangler dev` testpass starts,
// or another), the guest sending a stamped message every INTERVAL ms and the host sending it straight back. Logs
// every round trip over SLOW ms and every second the link carried nothing, with the wall clock, so a relay that
// stalls (CPU, its runtime, its proxy) shows by itself, apart from the games. Unframed (no ?framed=1): the relay
// passes each message on as it is.
//   node tools/port/relay_probe.mjs ws://127.0.0.1:8790 [seconds=600] [interval_ms=50] [out.log]
import fs from "node:fs";

const relay = (process.argv[2] || "ws://127.0.0.1:8790").replace(/\/$/, "");
const seconds = Number(process.argv[3] || 600);
const interval = Number(process.argv[4] || 50);
const out = process.argv[5] || null;
const SLOW = 250;
const chars = "23456789ABCDEFGHJKMNPQRSTUVWXYZ";
const code = Array.from({ length: 4 }, () => chars[Math.floor(Math.random() * chars.length)]).join("");

function log(s) {
  const line = new Date().toISOString() + " " + s;
  console.log(line);
  if (out) {
    fs.appendFileSync(out, line + "\n");
  }
}

function open(role) {
  return new Promise((resolve, reject) => {
    const ws = new WebSocket(relay + "/room/" + code + "?role=" + role);
    ws.binaryType = "arraybuffer";
    ws.onopen = () => resolve(ws);
    ws.onerror = (e) => reject(new Error(role + ": " + (e.message || "error")));
  });
}

const host = await open("host");
await new Promise((r) => setTimeout(r, 300));
const guest = await open("guest");
log("probe room " + code + " on " + relay + ", every " + interval + " ms for " + seconds + " s");

let sent = 0, got = 0, worst = 0, slow = 0, lastGot = Date.now();
const rtts = [];
host.onmessage = (ev) => {
  try {
    host.send(ev.data);
  } catch {
  }
};
guest.onmessage = (ev) => {
  const t = Number(new BigUint64Array(ev.data.slice(0, 8))[0]);
  const now = Date.now();
  const rtt = now - t;
  got++;
  rtts.push(rtt);
  if (rtt > worst) {
    worst = rtt;
  }
  if (rtt > SLOW) {
    slow++;
    log("slow round trip " + rtt + " ms (sent at " + new Date(t).toISOString() + ")");
  }
  lastGot = now;
};
for (const [n, ws] of [["host", host], ["guest", guest]]) {
  ws.onclose = (ev) => log(n + " closed: " + ev.code + " " + ev.reason);
}

const start = Date.now();
let quietLogged = 0;
const timer = setInterval(() => {
  const now = Date.now();
  if (guest.readyState === 1) {
    const b = new ArrayBuffer(64);
    new BigUint64Array(b, 0, 1)[0] = BigInt(now);
    guest.send(b);
    sent++;
  }
  if (now - lastGot > 1000 && now - quietLogged > 1000) {
    quietLogged = now;
    log("nothing back for " + (now - lastGot) + " ms");
  }
  if (now - start > seconds * 1000) {
    clearInterval(timer);
    rtts.sort((a, b) => a - b);
    const p = (q) => (rtts.length ? rtts[Math.min(rtts.length - 1, Math.floor(rtts.length * q))] : -1);
    log("done: sent " + sent + " got " + got + ", round trip p50 " + p(0.5) + " p99 " + p(0.99) + " worst " + worst +
        " ms, " + slow + " over " + SLOW + " ms");
    host.close(1000);
    guest.close(1000);
    setTimeout(() => process.exit(0), 300);
  }
}, interval);
