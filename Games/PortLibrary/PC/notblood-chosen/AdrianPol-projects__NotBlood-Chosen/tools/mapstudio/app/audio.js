// Blood Map Studio: Blood's sounds in the browser (WebAudio), from the player's own SOUNDS.RFF (gamefiles.js).
// Samples are 8-bit unsigned at 11025/22050/44100 Hz; a sound with a loop point repeats from there.
(function (root) {
  'use strict';
  let ctx = null;
  const cache = new Map();
  const GF = () => root.GameFiles;
  function ac() {
    if (!ctx) { const A = root.AudioContext || root.webkitAudioContext; if (!A) return null; ctx = new A(); }
    if (ctx.state === 'suspended') ctx.resume();
    return ctx;
  }
  function buffer(id) {
    if (cache.has(id)) return cache.get(id);
    const s = GF() && GF().sound && GF().sound(id), c = s && ac();
    let out = null;
    if (s && c && s.samples.length) {
      const b = c.createBuffer(1, s.samples.length, s.rate), d = b.getChannelData(0);
      for (let i = 0; i < s.samples.length; i++) d[i] = (s.samples[i] - 128) / 128;
      out = { b, loopStart: s.loopStart >= 0 && s.loopStart < s.samples.length ? s.loopStart / s.rate : -1 };
    }
    cache.set(id, out);
    return out;
  }
  // play a sound; loop: 'whole' (ambience: all of it, like the game's ambient channels), true (from its loop
  // point, if it has one), false. Returns { stop(), set(volume, pan) } or null without the sound.
  function play(id, o) {
    o = o || {};
    const B = buffer(+id), c = B && ac();
    if (!B || !c) return null;
    const src = c.createBufferSource();
    src.buffer = B.b;
    if (o.loop === 'whole') src.loop = true;
    else if (o.loop && B.loopStart >= 0) { src.loop = true; src.loopStart = B.loopStart; src.loopEnd = B.b.duration; }
    const g = c.createGain(); g.gain.value = o.volume == null ? 1 : o.volume;
    const p = c.createStereoPanner ? c.createStereoPanner() : null;
    if (p) { p.pan.value = o.pan || 0; src.connect(g).connect(p).connect(c.destination); } else src.connect(g).connect(c.destination);
    src.start();
    let done = false;
    src.onended = () => { done = true; };
    return {
      stop() { if (!done) { done = true; try { src.stop(); } catch (e) { /* stopped */ } } },
      set(v, pan) { g.gain.value = v; if (p && pan != null) p.pan.value = Math.max(-1, Math.min(1, pan)); },
      get done() { return done; },
    };
  }
  root.MSAudio = { play, ready: () => !!(GF() && GF().hasSounds && GF().hasSounds()), has: (id) => !!(GF() && GF().sound && GF().sound(+id)) };
})(typeof window !== 'undefined' ? window : this);
