OBS overlay
===========

Paper Cut can show what you're doing on stream without screen-capturing its own window: a small page for a
streaming program's **browser source** (OBS Studio, Streamlabs, XSplit...), kept up to date as you play.

It shows:

- **Input display**: the controller as the game reads it (sticks, buttons, D-pad, L and R pressed in), and the
  second player's with Second player on. The keyboard and touch controls show too, as the buttons they press.
- **Timer**: the speedrun timer's game time (load-free with Load removal) and real time.
- **Splits**: the category's splits, the next one lit, and the personal best.
- **Run**: the area, HP, FP, level, coins, Star Points and the story's progress.
- **Roguelike**: the floor of the run under way, its kind and time; the last run's end; runs, wins, the best
  floor and the fastest win.

## Turning it on

Settings (F1) > Tools > Streaming > **OBS overlay**. The section under it, **OBS overlay's address**, shows the address
with a **Copy** button. By default it is:

```
http://127.0.0.1:18934/
```

In OBS: **Sources**, **+**, **Browser**, paste the address in **URL**, width **640** and height **480** (the panels
sit in the top-left corner; crop or move the source as you like). The page's background is transparent.

## One panel per source

Each panel has its own address, to place them apart:

| Address | Panel |
|---|---|
| `http://127.0.0.1:18934/input` | the input display |
| `http://127.0.0.1:18934/timer` | the timer |
| `http://127.0.0.1:18934/splits` | the splits |
| `http://127.0.0.1:18934/run` | the run's stats |
| `http://127.0.0.1:18934/rogue` | the roguelike |

`?show=` picks several in order (`/?show=timer,splits`), and `?scale=` sizes them (`/splits?scale=1.5`).

## Settings

- **OBS overlay port**: the port in the address (18934 unless another program has it; the section says when it
  can't be used).
- **OBS overlay for other devices**: off, only this computer can open the page (the server listens on 127.0.0.1
  and turns away pages that reach it under another name). On, other devices on your network can too, for a second
  computer that streams: the section shows the address to use there. Nothing on the page is private (no names,
  no accounts), but leave it off unless you need it.

## For your own page

`/state.json` is the data the page polls (ten times a second): `input` (a controller each: `buttons`, `stick`,
`cstick`, `triggers`), `timer` (`state`, `game`, `real`, `text`), `splits` (`category`, `next`, `best`, `list`),
`run` (null outside a game), `rogue` (`active`, `floor`, `floors`, `kind`, `elapsed`, `last`, `runs`, `wins`,
`bestFloor`, `fastestWin`). A page served from anywhere else can't read it (no cross-origin access), so
a web page you visit can't either: a tool of your own reads it as a program (curl, a script), not from a page.

The overlay only reads: it never changes the game, and it is the same online and off.
