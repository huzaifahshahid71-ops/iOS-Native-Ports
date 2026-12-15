// The OBS overlay (port/include/port/obs_overlay.h, docs/OBS_OVERLAY.md): a browser source for streams. A small
// web server, on this computer only unless asked (127.0.0.1; "Other devices too" listens on the network),
// serves a page that polls /state.json ten times a second: the input display, the timer and its splits, the
// run's stats and the roguelike's run. Each panel has a page of its own (/input, /timer, /splits, /run,
// /rogue) to place apart in OBS. Read only; HTTP/1.0, one request a connection, GET only.
#ifdef _WIN32
#define NOMINMAX
#endif
#include "port/obs_overlay.h"
#include "port/labs.h"
#include "port/detach.h"
#include "port/display.h"
#include "port/lan_http.h"
#include "port/online.h"
#include "port/online_sock.h"
#include "port/practice.h"
#include "port/rogue.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

int* sOn;
int* sPort;
int* sLan;

// the state's JSON, made on the page's thread each few frames, served by the server's
std::mutex sStateLock;
std::string sState = "{}";
std::string sPage; // the page (its labels in the menu language), made when the language or set-up changes

struct Server {
  std::atomic<bool> stop{false};
  Socket listener = BAD_SOCKET;
  bool lan = false;
};
std::shared_ptr<Server> sServer;
int sRunningPort, sRunningLan = -1;
std::string sStatus; // why it isn't serving, or ""

std::string esc(const std::string& s) {
  std::string out;
  for (const char c : s) {
    switch (c) {
    case '"': out += "\\\""; break;
    case '\\': out += "\\\\"; break;
    case '\n': out += "\\n"; break;
    case '\r': break;
    case '\t': out += ' '; break;
    default:
      if (static_cast<unsigned char>(c) < 0x20) {
        out += ' ';
      } else {
        out += c;
      }
    }
  }
  return out;
}

std::string num(double v) {
  char t[32];
  std::snprintf(t, sizeof(t), "%.3f", v);
  return t;
}

std::string timeText(double seconds) {
  char t[32];
  portTimerFormat(seconds, t, sizeof(t));
  return t;
}

std::string inputJson(int chan) {
  unsigned short buttons = 0;
  signed char sticks[4] = {};
  unsigned char triggers[2] = {};
  if (!portInputDisplayPad(chan, &buttons, sticks, triggers) && chan != 0) {
    return "null";
  }
  // PAD_BUTTON_* (dolphin/pad.h)
  static const struct {
    const char* name;
    unsigned bit;
  } kButtons[] = {{"a", 0x100},  {"b", 0x200},     {"x", 0x400},    {"y", 0x800},  {"z", 0x10},
                  {"l", 0x40},   {"r", 0x20},      {"start", 0x1000}, {"up", 0x8}, {"down", 0x4},
                  {"left", 0x1}, {"right", 0x2}};
  std::string j = "{\"buttons\":{";
  for (size_t i = 0; i < sizeof(kButtons) / sizeof(kButtons[0]); i++) {
    j += std::string(i ? "," : "") + "\"" + kButtons[i].name + "\":" + ((buttons & kButtons[i].bit) ? "1" : "0");
  }
  j += "},\"stick\":[" + std::to_string(sticks[0]) + "," + std::to_string(sticks[1]) + "],\"cstick\":[" +
       std::to_string(sticks[2]) + "," + std::to_string(sticks[3]) + "],\"triggers\":[" + std::to_string(triggers[0]) +
       "," + std::to_string(triggers[1]) + "]}";
  return j;
}

std::string makeState() {
  std::string j = "{\"game\":\"" PORT_GAME_ID "\"";
  // the controllers
  j += ",\"input\":[" + inputJson(0);
  const int* second = portSettingsFind("second_player");
  if (second != nullptr && *second != 0) {
    j += "," + inputJson(1);
  }
  j += "]";
  // the timer
  const int state = portTimerState();
  j += ",\"timer\":{\"state\":\"" + std::string(state == PORT_TIMER_RUNNING ? "running" : state == PORT_TIMER_DONE ? "done" : "idle") +
       "\",\"game\":" + num(portTimerGameSeconds()) + ",\"real\":" + num(portTimerRealSeconds()) + ",\"text\":\"" +
       timeText(portTimerGameSeconds()) + "\",\"realText\":\"" + timeText(portTimerRealSeconds()) +
       "\",\"loading\":" + (portTimerLoading() ? "true" : "false") + "}";
  // the splits
  const int category = portSplitCategory();
  j += ",\"splits\":{\"category\":\"" +
       esc(category >= 0 && category < portSplitCategoryCount() ? portSplitCategoryName(category) : "") +
       "\",\"next\":" + std::to_string(portSplitNext());
  const double best = portSplitsBest();
  j += ",\"best\":" + (best >= 0 ? num(best) : std::string("null")) +
       ",\"bestText\":\"" + (best >= 0 ? timeText(best) : std::string()) + "\",\"list\":[";
  for (int i = 0; i < portSplitCount(); i++) {
    const double t = portSplitTime(i);
    j += std::string(i ? "," : "") + "{\"name\":\"" + esc(portSplitName(i)) + "\",\"time\":" +
         (t >= 0 ? num(t) : std::string("null")) + ",\"text\":\"" + (t >= 0 ? timeText(t) : std::string()) + "\"}";
  }
  j += "]}";
  // the run
  PortObsRun run;
  portObsRun(&run);
  if (run.in) {
    j += ",\"run\":{\"map\":\"" + esc(run.map) + "\",\"area\":\"" + esc(run.area) +
         "\",\"battle\":" + (run.battle ? "true" : "false") + ",\"story\":" + std::to_string(run.story) +
         ",\"coins\":" + std::to_string(run.coins) + ",\"hp\":" + std::to_string(run.hp) +
         ",\"maxHp\":" + std::to_string(run.maxHp) + ",\"fp\":" + std::to_string(run.fp) +
         ",\"maxFp\":" + std::to_string(run.maxFp) + ",\"level\":" + std::to_string(run.level) +
         ",\"starPoints\":" + std::to_string(run.starPoints) + ",\"starPieces\":" + std::to_string(run.starPieces) +
         ",\"shines\":" + std::to_string(run.shines) + ",\"partner\":" + std::to_string(run.partner) + "}";
  } else {
    j += ",\"run\":null";
  }
  // the roguelike: the run under way, the last one's end, the totals (read again when a run ends)
  static PortRogueTotals totals;
  static int totalsOf = -1;
  int result = 0, lastFloor = 0;
  unsigned long long lastMs = 0;
  const int ended = portRogueResult(&result, &lastFloor, &lastMs);
  if (ended != totalsOf) {
    portRogueHistoryTotals(&totals);
    totalsOf = ended;
  }
  j += ",\"rogue\":{\"active\":" + std::string(portRogueActive() ? "true" : "false");
  if (portRogueActive()) {
    const int kind = portRogueFloorKind();
    j += ",\"floor\":" + std::to_string(portRogueFloor()) + ",\"floors\":" + std::to_string(portRogueFloors()) +
         ",\"kind\":\"" + (kind == ROGUE_BOSS ? "boss" : kind == ROGUE_REST ? "rest" : "battle") +
         "\",\"difficulty\":" + std::to_string(portRogueDifficulty()) + ",\"seed\":" + std::to_string(portRogueSeed()) +
         ",\"daily\":" + (portRogueDaily() ? "true" : "false") + ",\"elapsed\":" + num(double(portRogueElapsed()) / 1000.0) +
         ",\"elapsedText\":\"" + timeText(double(portRogueElapsed()) / 1000.0) + "\"";
  }
  if (ended > 0) {
    j += ",\"last\":{\"result\":\"" + std::string(result == ROGUE_WON ? "won" : result == ROGUE_LOST ? "lost" : "left") +
         "\",\"floor\":" + std::to_string(lastFloor) + ",\"time\":\"" + timeText(double(lastMs) / 1000.0) +
         "\",\"cause\":\"" + esc(portRogueResultCause()) + "\"}";
  }
  j += ",\"runs\":" + std::to_string(totals.runs) + ",\"wins\":" + std::to_string(totals.wins) +
       ",\"bestFloor\":" + std::to_string(totals.bestFloor) + ",\"fastestWin\":\"" +
       (totals.fastestWin != 0 ? timeText(double(totals.fastestWin) / 1000.0) : std::string()) + "\"}";
  return j + "}";
}

// The page: transparent, each panel a dark card; ?show=input,timer,splits,run,rogue picks them (all by
// default), &scale=1.5 sizes it. Its labels come in the menu language.
std::string makePage() {
  std::string labels = "{";
  static const char* const kLabels[][2] = {
      {"splits", "Splits"}, {"best", "Personal best"},   {"run", "Run"},       {"hp", "HP"},         {"fp", "FP"},
      {"coins", "Coins"},   {"level", "Level"}, {"floor", "Floor"},   {"rogue", "Roguelike"}, {"runs", "Runs"},
      {"wins", "Wins"},     {"bestFloor", "Best floor"}, {"boss", "Boss"}, {"rest", "Rest floor"}, {"battle", "Battle"},
      {"daily", "Daily run"}, {"won", "Won"}, {"lost", "Lost"}, {"left", "Left early"}, {"loading", "Loading..."},
      {"story", "Story"},   {"points", "Star Points"}, {"fastest", "Fastest win"}};
  for (size_t i = 0; i < sizeof(kLabels) / sizeof(kLabels[0]); i++) {
    labels += std::string(i ? "," : "") + "\"" + kLabels[i][0] + "\":\"" + esc(portTr(kLabels[i][1])) + "\"";
  }
  labels += "}";
  return R"(<!doctype html><html><head><meta charset="utf-8"><title>Paper Cut overlay</title><style>
html,body{margin:0;background:transparent;color:#f4ecd8;font:600 16px/1.3 system-ui,sans-serif}
#root{display:flex;flex-direction:column;gap:8px;padding:8px;transform-origin:0 0}
.card{background:rgba(24,20,28,.78);border:2px solid rgba(240,200,96,.6);border-radius:10px;padding:8px 12px;width:max-content;min-width:180px}
.title{color:#f0c860;font-size:13px;text-transform:uppercase;letter-spacing:.06em;margin-bottom:4px}
.big{font:700 34px/1.1 ui-monospace,Consolas,monospace}
.dim{opacity:.6}.row{display:flex;justify-content:space-between;gap:16px}
.ahead{color:#7ee08a}.behind{color:#ff7a6a}.cur{color:#f0c860}
.pad{position:relative;width:228px;height:124px}
.btn{position:absolute;border-radius:50%;border:2px solid #f4ecd8;display:flex;align-items:center;justify-content:center;font-size:12px}
.on{background:#d8403a;border-color:#ffd070}
.gate{position:absolute;width:44px;height:44px;border-radius:50%;border:2px solid rgba(244,236,216,.6)}
.dot{position:absolute;width:12px;height:12px;border-radius:50%;background:#f0c860;margin:-6px 0 0 -6px}
.bar{position:absolute;height:8px;background:rgba(244,236,216,.25);border-radius:4px;overflow:hidden}
.bar i{display:block;height:100%;background:#f0c860}
</style></head><body><div id="root"></div><script>
const L=)" + labels + R"(;
const q=new URLSearchParams(location.search);
const show=(window.PANELS||q.get('show')||'input,timer,splits,run,rogue').split(',');
const root=document.getElementById('root');root.style.transform='scale('+(parseFloat(q.get('scale'))||1)+')';
const h=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'})[c]);
function pad(p){if(!p)return'';const b=p.buttons,B=(k,x,y,r,t)=>`<div class="btn ${b[k]?'on':''}" style="left:${x-r}px;top:${y-r}px;width:${2*r}px;height:${2*r}px">${t}</div>`;
const S=(x,y,v,c)=>`<div class="gate" style="left:${x-22}px;top:${y-22}px"></div><div class="dot" style="left:${x+v[0]/128*20}px;top:${y-v[1]/128*20}px;background:${c}"></div>`;
const T=(x,v,on)=>`<div class="bar" style="left:${x}px;top:4px;width:60px"><i style="width:${v/255*100}%;${on?'background:#d8403a':''}"></i></div>`;
return `<div class="pad">${T(14,p.triggers[0],b.l)}${T(154,p.triggers[1],b.r)}${S(36,46,p.stick,'#f0c860')}${S(150,96,p.cstick,'#f0a030')}
${B('a',196,52,13,'A')}${B('b',170,72,8,'B')}${B('x',222,36,8,'X')}${B('y',184,30,8,'Y')}${B('z',196,18,7,'Z')}${B('start',114,52,7,'')}
${B('up',78,82,6,'')}${B('down',78,110,6,'')}${B('left',64,96,6,'')}${B('right',92,96,6,'')}</div>`}
function card(t,body){return `<div class="card">${t?`<div class="title">${h(t)}</div>`:''}${body}</div>`}
function render(s){let o='';
for(const w of show){
if(w==='input'&&s.input)o+=card('',s.input.map(pad).join(''));
if(w==='timer'&&s.timer)o+=card('',`<div class="big ${s.timer.state==='done'?'cur':''}">${h(s.timer.text)}</div><div class="dim">${h(s.timer.realText)}${s.timer.loading?' · '+h(L.loading):''}</div>`);
if(w==='splits'&&s.splits&&s.splits.list.length){let r='';s.splits.list.forEach((x,i)=>{r+=`<div class="row ${i===s.splits.next?'cur':x.time===null?'dim':''}"><span>${h(x.name)}</span><span>${h(x.text||'-')}</span></div>`});
if(s.splits.bestText)r+=`<div class="row dim"><span>${h(L.best)}</span><span>${h(s.splits.bestText)}</span></div>`;o+=card(L.splits+(s.splits.category?' · '+s.splits.category:''),r)}
if(w==='run'&&s.run){const r=s.run;o+=card(r.area||r.map,`<div class="row"><span>${h(L.hp)} ${r.hp}/${r.maxHp}</span><span>${h(L.fp)} ${r.fp}/${r.maxFp}</span></div><div class="row"><span>${h(L.level)} ${r.level}</span><span>${h(L.coins)} ${r.coins}</span></div><div class="row dim"><span>${h(L.points)} ${r.starPoints}</span><span>${h(L.story)} ${r.story}</span></div>`)}
if(w==='rogue'&&s.rogue&&(s.rogue.active||s.rogue.runs)){const g=s.rogue;let r='';
if(g.active)r+=`<div class="big">${h(L.floor)} ${g.floor}/${g.floors}</div><div class="row"><span>${h(L[g.kind]||g.kind)}${g.daily?' · '+h(L.daily):''}</span><span>${h(g.elapsedText)}</span></div>`;
else if(g.last)r+=`<div class="row"><span>${h(L[g.last.result]||g.last.result)} · ${h(L.floor)} ${g.last.floor}</span><span>${h(g.last.time)}</span></div>`;
r+=`<div class="row dim"><span>${h(L.runs)} ${g.runs} · ${h(L.wins)} ${g.wins}</span><span>${h(L.bestFloor)} ${g.bestFloor}</span></div>`;
if(g.fastestWin)r+=`<div class="row dim"><span>${h(L.fastest)}</span><span>${h(g.fastestWin)}</span></div>`;o+=card(L.rogue,r)}}
root.innerHTML=o}
async function tick(){try{const r=await fetch('/state.json',{cache:'no-store'});render(await r.json())}catch(e){root.innerHTML=''}setTimeout(tick,100)}
tick();
</script></body></html>)";
}

bool sendAll(Socket s, const char* data, size_t size) {
  while (size > 0) {
    const int n = int(send(s, data, int(std::min<size_t>(size, 1 << 20)), SEND_FLAGS));
    if (n <= 0) {
      return false;
    }
    data += n;
    size -= size_t(n);
  }
  return true;
}

void respond(Socket s, int status, const char* type, const std::string& body) {
  char head[384];
  std::snprintf(head, sizeof(head),
                "HTTP/1.0 %d %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\nCache-Control: no-store\r\n"
                "Connection: close\r\n\r\n",
                status, status == 200 ? "OK" : status == 403 ? "Forbidden" : "Not Found", type, body.size());
  if (sendAll(s, head, std::strlen(head))) {
    sendAll(s, body.data(), body.size());
  }
}

void serveOne(Socket c, bool lan) {
  std::string request;
  char buf[2048];
  while (request.find("\r\n\r\n") == std::string::npos && request.size() < 8192) {
    const int n = int(recv(c, buf, sizeof(buf), 0));
    if (n <= 0) {
      return;
    }
    request.append(buf, size_t(n));
  }
  if (request.rfind("GET ", 0) != 0) {
    respond(c, 404, "text/plain", "");
    return;
  }
  if (!lan) {
    // this computer's only: a page elsewhere that names this address under another host name (DNS
    // rebinding) is refused
    std::string host;
    const size_t at = request.find("\r\nHost:");
    if (at != std::string::npos) {
      size_t v = at + 7;
      while (v < request.size() && request[v] == ' ') {
        v++;
      }
      host = request.substr(v, request.find("\r\n", v) - v);
    }
    if (host.rfind("127.0.0.1", 0) != 0 && host.rfind("localhost", 0) != 0 && host.rfind("[::1]", 0) != 0) {
      respond(c, 403, "text/plain", "");
      return;
    }
  }
  std::string path = request.substr(4, request.find(' ', 4) - 4);
  path = path.substr(0, path.find('?'));
  if (path == "/state.json") {
    std::string state;
    {
      std::lock_guard<std::mutex> hold(sStateLock);
      state = sState;
    }
    respond(c, 200, "application/json; charset=utf-8", state);
    return;
  }
  static const char* const kPanels[] = {"input", "timer", "splits", "run", "rogue"};
  std::string page;
  {
    std::lock_guard<std::mutex> hold(sStateLock);
    page = sPage;
  }
  if (path == "/" || path == "/index.html") {
    respond(c, 200, "text/html; charset=utf-8", page);
    return;
  }
  for (const char* panel : kPanels) {
    if (path == std::string("/") + panel) {
      const std::string one = "<script>window.PANELS=\"" + std::string(panel) + "\"</script>";
      respond(c, 200, "text/html; charset=utf-8", one + page);
      return;
    }
  }
  respond(c, 404, "text/plain", "");
}

void serve(std::shared_ptr<Server> server) {
  portCrashThreadInit();
  while (!server->stop) {
    if (!onlineReadable(server->listener, 200)) {
      continue;
    }
    Socket c = accept(server->listener, nullptr, nullptr);
    if (c == BAD_SOCKET) {
      continue;
    }
    onlineNonBlocking(c, 0);
#ifdef _WIN32
    DWORD ms = 2000;
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&ms), sizeof(ms));
    setsockopt(c, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&ms), sizeof(ms));
#else
    timeval tv{2, 0};
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(c, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
#endif
    serveOne(c, server->lan);
#ifdef _WIN32
    shutdown(c, SD_SEND);
#else
    shutdown(c, SHUT_WR);
#endif
    closeSocket(c);
  }
  closeSocket(server->listener);
}

void stopServer() {
  if (sServer != nullptr) {
    sServer->stop = true; // (its thread closes the socket and ends by itself)
    sServer.reset();
    std::printf("[obs] overlay stopped\n");
    std::fflush(stdout);
  }
  sRunningLan = -1;
}

void startServer(int port, bool lan) {
  const bool wasRunning = sServer != nullptr;
  stopServer();
  sRunningPort = port;
  sRunningLan = lan ? 1 : 0;
#ifdef __EMSCRIPTEN__
  sStatus = "The OBS overlay isn't in the browser.";
  return;
#else
  Socket listener = onlineNetStart() ? socket(AF_INET, SOCK_STREAM, IPPROTO_TCP) : BAD_SOCKET;
  sockaddr_in at{};
  at.sin_family = AF_INET;
  at.sin_port = htons(static_cast<uint16_t>(port));
  at.sin_addr.s_addr = htonl(lan ? INADDR_ANY : INADDR_LOOPBACK);
  if (listener != BAD_SOCKET) {
#ifndef _WIN32
    int one = 1; // (a restart takes the port again at once)
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
#endif
  }
  bool bound = listener != BAD_SOCKET && bind(listener, reinterpret_cast<sockaddr*>(&at), sizeof(at)) == 0;
  for (int tries = 0; !bound && wasRunning && listener != BAD_SOCKET && tries < 8; tries++) {
    SDL_Delay(50); // (the server just stopped lets its socket go within its 200 ms wait)
    bound = bind(listener, reinterpret_cast<sockaddr*>(&at), sizeof(at)) == 0;
  }
  if (!bound || listen(listener, 8) != 0) {
    if (listener != BAD_SOCKET) {
      closeSocket(listener);
    }
    sStatus = "That port is taken (or there is no network): pick another.";
    std::printf("[obs] overlay: port %d can't be used\n", port);
    std::fflush(stdout);
    return;
  }
  auto server = std::make_shared<Server>();
  server->listener = listener;
  server->lan = lan;
  sServer = server;
  sStatus.clear();
  std::thread(serve, server).detach();
  std::printf("[obs] overlay at http://127.0.0.1:%d/%s\n", port, lan ? " (and the network)" : "");
  std::fflush(stdout);
#endif
}

// $TTYD_OBS_TEST=<frames> (tests: obs_overlay_page): that many state updates after the server started, the
// game asks its own server for the page, a panel's page and /state.json, as OBS would, and logs what came back
void selfTest() {
  static int sCountdown = -2;
  if (sCountdown == -2) {
    const char* v = SDL_getenv("TTYD_OBS_TEST");
    sCountdown = v != nullptr ? std::max(1, std::atoi(v) / 3) : -1;
  }
  if (sCountdown < 0 || --sCountdown != 0) {
    return;
  }
  sCountdown = -1;
  const int port = *sPort;
  std::thread([port] {
    const std::string base = "http://127.0.0.1:" + std::to_string(port);
    for (const char* path : {"/", "/splits", "/state.json"}) {
      std::vector<uint8_t> body;
      std::string error;
      const bool ok = port_lan::fetch(base + path, body, 1u << 20, error);
      const std::string text(body.begin(), body.end());
      if (std::strcmp(path, "/state.json") == 0) {
        std::printf("[obs] test: %s %s, %zu bytes: timer %s, input %s, splits %s, run %s, rogue %s\n", path,
                    ok ? "ok" : error.c_str(), text.size(), text.find("\"timer\":{") != std::string::npos ? "yes" : "no",
                    text.find("\"input\":[{") != std::string::npos ? "yes" : "no",
                    text.find("\"splits\":{") != std::string::npos ? "yes" : "no",
                    text.find("\"run\":{") != std::string::npos ? "yes" : "no",
                    text.find("\"rogue\":{") != std::string::npos ? "yes" : "no");
      } else {
        std::printf("[obs] test: %s %s, %zu bytes, %s\n", path, ok ? "ok" : error.c_str(), text.size(),
                    text.find("Paper Cut overlay") != std::string::npos ? "the overlay page" : "NOT the page");
      }
      std::fflush(stdout);
    }
  }).detach();
}

// each presented frame: the server as the settings say, and the state for it
void frame(int pageOpen) {
  (void)pageOpen;
  const bool on = *sOn != 0 && portLabOn("obs_overlay"); // (a Lab: port/include/port/labs.h)
  if (!on) {
    if (sServer != nullptr || sRunningLan != -1) {
      stopServer();
    }
    return;
  }
  if (sRunningLan != (*sLan != 0 ? 1 : 0) || sRunningPort != *sPort) {
    {
      std::lock_guard<std::mutex> hold(sStateLock);
      sPage = makePage();
    }
    startServer(*sPort, *sLan != 0);
  }
  if (sServer == nullptr) {
    return;
  }
  static int sEvery;
  if (sEvery++ % 3 != 0) {
    return; // (20 times a second at 60: the page asks 10)
  }
  std::string state = makeState();
  {
    std::lock_guard<std::mutex> hold(sStateLock);
    sState.swap(state);
  }
  selfTest();
}

void section(int) {
  if (*sOn == 0) {
    portui::hint("Turn the OBS overlay on above, then add its address as a Browser source.");
    return;
  }
  if (!sStatus.empty()) {
    ImGui::TextColored(ImVec4(1.f, 0.55f, 0.45f, 1.f), "%s", portTr(sStatus.c_str()));
    if (ImGui::Button(portTrLabel("Try again##obs"))) {
      sRunningLan = -1; // (started again at the next frame)
    }
    return;
  }
  char url[128];
  std::snprintf(url, sizeof(url), "http://127.0.0.1:%d/", *sPort);
  ImGui::TextWrapped("%s", portTr("In OBS: Sources, +, Browser, and this address (width 640, height 480):"));
  ImGui::TextUnformatted(url);
  portui::sameLineOrButton(portTrLabel("Copy##obs_url"));
  if (ImGui::Button(portTrLabel("Copy##obs_url"))) {
    SDL_SetClipboardText(url);
  }
  portui::hint("One panel alone: add input, timer, splits, run or rogue after the slash (/splits). "
               "?scale=1.5 makes it bigger.");
  if (*sLan != 0) {
    char address[64] = "";
    if (portOnlineLocalAddress(address, sizeof(address))) {
      char other[160];
      std::snprintf(other, sizeof(other), portTr("From another device on this network: http://%s:%d/"), address, *sPort);
      ImGui::TextWrapped("%s", other);
    }
  }
}

const bool kRegistered = [] {
  sOn = portSettingsDeclare("obs_overlay", 0, 0, 1);
  sPort = portSettingsDeclare("obs_overlay_port", 18934, 1024, 65535);
  sLan = portSettingsDeclare("obs_overlay_lan", 0, 0, 1);
  portSettingsAddToggle("Practice", "OBS overlay",
                        "Serves a page on this computer for a streaming program's browser source: "
                        "your inputs, timer, splits and run, kept up to date.",
                        0, "obs_overlay", "obs overlay stream streaming browser source input splits timer roguelike");
  portSettingsAddSlider("Practice", "OBS overlay port", "The port its address uses (18934 unless it's taken).", 0,
                        "obs_overlay_port", 1024, 65535, "%d", "obs overlay port");
  portSettingsAddToggle("Practice", "OBS overlay for other devices",
                        "Lets other devices on your network open the overlay too, such as a "
                        "second computer that streams. Off: this computer only.",
                        0, "obs_overlay_lan", "obs overlay lan network second pc stream");
  portSettingsAddSection("Practice", "OBS overlay's address", nullptr, 0, section, "obs overlay address url browser source");
  portSettingsAddOverlay(frame, nullptr);
  return true;
}();

} // namespace
