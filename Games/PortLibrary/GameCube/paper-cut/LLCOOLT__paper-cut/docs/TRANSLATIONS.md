# Play in your own translation

Fans have translated The Thousand-Year Door into languages Nintendo never released it in. These translations
come as a **patch**: a small file that turns your own disc image into the translated game. Paper Cut can use
such a patch directly, so you can play the translation with everything Paper Cut adds.

Nothing from a translation comes with Paper Cut. You get the patch from its authors, and Paper Cut applies it on
your device to your own disc image. Your disc image itself is never changed.

## What you need

- **Your disc image** of the release the translation is made for, as a plain image (`.iso` or `.gcm`), in the
  launcher's **Your discs**. A patch is made for one exact disc: compressed images (`.rvz`, `.ciso`, `.gcz`...)
  don't have the same bytes, so convert yours to a plain image first if the patch doesn't match it. Once the
  translation is added you can go back to playing from your compressed image: Paper Cut only needs the plain one
  while it adds the translation.
- **The translation's patch file**, as its authors give it. Paper Cut reads the common formats: `.xdelta` (also
  `.vcdiff`), `.bps`, `.ips` and `.ppf`. If the authors give patches for more than one release (say, the
  European and the US disc), use the one for the disc you have.
- **Free space** for a moment: about the size of your disc image (1.4 GB). Once it's added, only the files the
  translation changes are kept (usually much less).

## Adding a translation

1. In the launcher's Play tab, under your discs, choose **Add a translation patch...** (or drop the patch file on
   the launcher's window, or pick it with **Add another...**).
2. Paper Cut reads the patch and checks your disc images for the one it's for. It tells you what it found, for
   example *"Found: Português (BR), for the European disc"*. For a translation it doesn't know by name, give it
   a name.
3. Choose **Add it**. A bar shows how far it is; **Cancel** stops it and nothing is kept.
4. When it's done, the translation is chosen in the **Translation** list. Play as usual.

On phones and tablets the same steps use the system's file picker. Adding a translation reads your whole disc
image, so it takes a minute or two (longer on a phone).

To stop using it, choose **None** in the Translation list. **Delete** removes it from your device (you can
add it again from the patch at any time).

## Choosing a translation

The **Translation** list is in the launcher under your discs and in Settings > General > Language > Translation (also in
the game's Start menu, under Settings). A change takes effect the next time the game starts.

A translation belongs to one release: a translation for the European disc is used when you play the European
disc, and the list says which disc each one is for.

### The game's language

Some translations take the place of one of the game's own languages. For example, the European disc has
English, German, French, Spanish and Italian text, and a translation may be written over the Spanish text.
Paper Cut handles this for you: choosing that translation sets the game's text language, and Settings >
General > Language > Text language shows the translation's name in that language's place.

### Paper Cut's own menus

With **Menu language** set to **Auto**, Paper Cut's own menus follow the translation's language when Paper Cut
has its menus in that language (Brazilian Portuguese, for example). Otherwise they stay in English. You can
always choose the menu language yourself.

## Credits

Translations are the work of their authors. Paper Cut shows a known translation's credits as its authors ask:
under the Translation list and on the launcher's About tab.

| Translation | For the disc | Credits |
| --- | --- | --- |
| Português (BR), "A Porta Milenar" | European (CRC-32 `A624277B`) | Tradução: SBraz Gamer |
| Português (BR), "A Porta Milenar" | US (CRC-32 `5A682160`) | Tradução: SBraz Gamer; adaptação americana: angel333119 |

A translation Paper Cut doesn't know works the same way; it simply has no credits line unless its authors' are
added here. Translators who want theirs listed can open an issue with the translation's name, the CRC-32 of the
disc image it's for and the credits they'd like shown (no files).

## What a translation changes, and what it doesn't

Paper Cut runs the game's own code, rebuilt for your computer, and reads the disc only for the game's files:
its text, fonts, pictures, maps and sounds. So:

- **Text, fonts and pictures** from the translation are used, including new letters a translation adds to the
  game's font.
- **The game's code** (`main.dol` and the room code) on the disc isn't run by Paper Cut, so anything a patch
  changes there doesn't appear. Paper Cut says so when it adds such a patch. Translations normally change only
  the files above.
- **Saves** are the same as without the translation: you can switch it on and off, and your saves keep working.
- **Paper Cut's own additions** (its menus, notices and new characters' names) are in Paper Cut's own languages.
  When you play as another character, their name replaces Mario's in the translated text too.

### Online and replays

- **Online:** a translation that changes only text, fonts and pictures is your own: you can play online with
  friends who use another language or no translation. A translation that changes other game data (a map, say)
  needs everyone in the session to have the same one; Paper Cut checks this when you join, as it does for mods.
- **Replays** remember the translation they were recorded with, since the length of the text decides when a
  window closes. A replay plays back the same only with the same translation.

## If something goes wrong

- *"None of your disc images is the one this patch is for"*: the patch is for another release or another dump
  of the disc. Check the CRC-32 the translation's page gives against your image, and add the right one to
  Your discs.
- *"This patch was made with a compression Paper Cut doesn't read"*: some patches are made with an unusual
  setting. Ask the translation's authors for a patch made with the standard settings.
- *"The translation is incomplete"*: its folder was changed. Delete it and add it again.
- Not enough space: free some space on the device and try again.

Translations are kept in Paper Cut's user folder, in `translations/` (one folder each, with the files the
translation changes and a `translation.txt` describing it).
