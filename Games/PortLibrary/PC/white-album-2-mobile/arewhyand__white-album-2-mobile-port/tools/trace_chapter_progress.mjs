// SPDX-License-Identifier: Apache-2.0
// Enumerate chapter walks with the existing offline reference graph VM.
// This program neither runs the original executable nor drives gameplay.
import { createHash } from "node:crypto";
import { readFileSync, writeFileSync } from "node:fs";
import { pathToFileURL } from "node:url";

const [source, referenceEngine, output] = process.argv.slice(2);
const { cfg, ids, aliases } = JSON.parse(readFileSync(source, "utf8"));
const { seekCfg, stepCfg, choiceOptionsAt, pickCfg } = await import(pathToFileURL(referenceEngine));
const keys = Object.fromEntries(Object.entries(ids).map(([script, messages]) => {
    const [canonical, offset] = aliases[script] ?? [script, 0];
    return [script, messages.map(id => id ? `${canonical}:${id + offset}` : null)];
}));
const entryProfiles = {
    "1001": [{}, { 0: 1 }, { 0: 1, 1: 1 }],
    "2001": [{ 0: 1 }, { 0: 1, 1: 1 }, { 0: 1, 1: 1, 5: 1 }],
    "3001": [{ 0: 1, 1: 1 }, { 0: 1, 1: 1, 2: 1 },
             { 0: 1, 1: 1, 4: 1 }, { 0: 1, 1: 1, 2: 1, 4: 1 }],
};
const report = {};
for (const [entry, profiles] of Object.entries(entryProfiles)) {
    const chapter = entry[0];
    const unseen = profiles.map(gflags => {
        const flags = { aff: {}, gflags: { ...gflags }, choices: {}, endings: [], seen: [] };
        return { pos: seekCfg(cfg, { script: entry, event: 0 }, flags, {}), flags, ids: [], steps: 0 };
    });
    const positions = new Map();
    const predecessors = new Map();
    const routes = new Set();
    let steps = 0, paths = 0;
    while (unseen.length) {
        const state = unseen.pop();
        let { pos, flags, ids: sequence } = state;
        while (pos?.script?.[0] === chapter) {
            if (++steps > 150_000_000 || ++state.steps > 160_000)
                throw new Error(`Chapter ${chapter} exceeded the traversal bound.`);
            const key = keys[pos.script]?.[pos.event];
            if (key && sequence.at(-1) !== key) sequence.push(key);
            const next = stepCfg(cfg, pos, flags, {});
            if (next.ended || next.pos.script[0] !== chapter) {
                paths++;
                const unique = [...new Set(sequence)];
                if (!unique.length) throw new Error(`Chapter ${chapter} reached an empty terminal path.`);
                const digest = createHash("sha256").update(unique.join(",")).digest("hex");
                if (routes.has(digest)) break;
                routes.add(digest);
                for (const [i, address] of unique.entries()) {
                    const fraction = (i + 1) / unique.length;
                    const prior = positions.get(address) ?? [fraction, fraction];
                    positions.set(address, [Math.min(prior[0], fraction), Math.max(prior[1], fraction)]);
                    if (i > 0) {
                        if (!predecessors.has(address)) predecessors.set(address, new Set());
                        predecessors.get(address).add(unique[i - 1]);
                    }
                }
                break;
            }
            if (next.pos.script !== pos.script || next.pos.event !== pos.event) {
                pos = next.pos;
                continue;
            }
            const enabled = choiceOptionsAt(cfg, pos, flags, {}).filter(option => option.unlocked);
            if (!enabled.length) throw new Error(`Chapter ${chapter} stalled before a verified ending.`);
            for (const option of enabled) {
                const fork = structuredClone(flags);
                const successor = pickCfg(cfg, pos, option.n, fork, {});
                unseen.push({ pos: successor.next, flags: fork, ids: [...sequence], steps: state.steps + 1 });
            }
            break;
        }
    }
    if (!paths) throw new Error(`Chapter ${chapter} has no verified ending.`);
    // A common passage after paths reconverge cannot use a lower bound than an
    // earlier passage on one of those paths. Propagate the conservative bound
    // backwards through the traced narrative links.
    const todo = [...positions.keys()];
    for (let i = 0; i < todo.length; i++) {
        const address = todo[i];
        for (const previous of predecessors.get(address) ?? []) {
            const rank = positions.get(previous);
            const lower = positions.get(address)[0];
            if (rank[0] <= lower) continue;
            rank[0] = lower;
            todo.push(previous);
        }
    }
    report[chapter] = { paths, positions: Object.fromEntries(positions) };
}
writeFileSync(output, JSON.stringify(report));
