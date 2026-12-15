# Reviewing Paper Cut's translations

Paper Cut 0.6.0 adds draft translations of its menus in **Russian, Polish, Dutch, Simplified Chinese and Korean**.
Every line in these drafts is machine-assisted and marked `review: pending`. They need native speakers to read
them, fix them and say they're fine. If you speak one of these languages, this page is for you.

## What is translated, and what isn't

**Only Paper Cut's own menus and messages are translated.** That means the settings page, the launcher, the
Start menu's Settings tab, Paper Cut's modes, online play, help lines and achievements.

**The game's story, dialogue, items and original menus are not translated.** They come from your own disc and
stay in your disc's language. Paper Mario: The Thousand-Year Door was never released in these languages. To play
the story in your language, use a fan translation patch ([TRANSLATIONS.md](TRANSLATIONS.md)).

## The files

The text lives in `port/assets/lang/` in the source:

| Language | Main file | Feature files | Glossary |
|---|---|---|---|
| Russian | `ru.txt` | `ru/*.txt` | `ru/GLOSSARY.md` |
| Polish | `pl.txt` | `pl/*.txt` | `pl/GLOSSARY.md` |
| Dutch | `nl.txt` | `nl/*.txt` | `nl/GLOSSARY.md` |
| Simplified Chinese | `zh-hans.txt` | `zh-hans/*.txt` | `zh-hans/GLOSSARY.md` |
| Korean | `ko.txt` | `ko/*.txt` | `ko/GLOSSARY.md` |

Each file is plain UTF-8 text in pairs: an English line, then its translation on the next line, then a blank
line. Lines starting with `#` are comments.

```
Search settings
Einstellungen suchen
```

**Start with the glossary.** It lists the words every file should use for the same thing, such as Settings,
badge, partner, online, seed and the version names. In Russian, Polish, Dutch, Simplified Chinese and Korean the
game's own names (places, partners, items, badges, moves, enemies, chapter titles) stay in English. Paper Cut ships
nothing from the Switch remake, so its translated names are not used, even where it was released in the language.
A name of your own is welcome: add it to the glossary first. The glossary also lists the choices that are still open
("pick one"). Settling those first fixes many lines at once.

## How to review

1. Pick a few files: `<code>.txt` first (the settings page), then whichever features you use.
2. Read each translation against the English above it. Does it say the same thing? Does it sound natural? Would
   it fit in a menu row about as wide as the English?
3. Don't change the English line. It is the key Paper Cut looks the text up by.
4. Keep these exactly as they are: `%d`, `%s`, `%.1f` and other `%` codes (same ones, same order), anything in
   braces (`{A}`, `{L}`, `{SETTINGS}`), tags in angle brackets (`<k>`, `<p>`, `<col ...>`, `<name>`), and `\n`
   (a line break; keep the same number of them). A translation is always one line in the file.
5. A translation must not start with `#`, or it is read as a comment.

## Trying your fixes in the game

You don't need to build anything. Make a **language pack** that overrides the built-in texts
([LANGUAGE_PACKS.md](LANGUAGE_PACKS.md)):

1. In the mods folder, make `mods/my-fixes/lang/`.
2. In it, put a `pack.txt` that says `name=My fixes` and `code=ru` (your language's code from the table above),
   and a `strings.txt` holding only the pairs you changed, in the same English/translation format.
3. In Paper Cut, go to General > Language > Language packs > **Reload language packs**. Your lines show at once.

## Sending your fixes

Any of these works:

- **Discord:** post your `strings.txt` (or the changed pairs pasted as text) in the Paper Cut server. Say which
  language it is and whether you reviewed whole files.
- **GitHub:** open an issue with the changed pairs, or a pull request that edits the files in
  `port/assets/lang/<code>/`.

When you've read a whole file and you're happy with it, tell us. We'll change its header from `review: pending`
to `review: done` and credit you, if you want credit. Glossary changes are welcome too: a better word for a menu
term, or a name you know Nintendo has used in your language.
