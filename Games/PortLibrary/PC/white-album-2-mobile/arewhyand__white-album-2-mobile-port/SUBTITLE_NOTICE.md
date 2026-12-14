# Optional subtitle data

Supply subtitle data from your own installation or patch. The source distribution includes the caption readers and alignment tools.

The Simplified Chinese importer accepts edition-specific YAML from [nxs7/WA2-CHS-Subtitle-Patch](https://github.com/nxs7/WA2-CHS-Subtitle-Patch), upstream revision `bb3cbc2f459549f8afbcb56cafd4b861d763bd29`. Place the appropriate upstream `script/sub.yaml` or `SpecialContents/script/sub.yaml` at `subtitles/zh-Hans.yaml` under that edition’s game folder. **Game language** must be set to Simplified Chinese.

Copyright (c) 2022 nxs7. The upstream MIT notice is retained in [LICENSES](LICENSES/WA2-CHS-Subtitle-Patch-MIT.txt). The upstream work credits [Todokanai TL](https://github.com/TodokanaiTL/WA2EnglishPatch) for English translations and Moegirlpedia (萌娘百科) in comments for certain lyrics. The main-game and Special Contents datasets have different coverage. Special Contents omits captions for the 2016 New Year’s Eve Talk Comment chapter.

## Optional English Special Contents radio captions

The user’s Special Contents installation can include an `Audio Drama` folder
with English SRT tracks in MKV files. With PyAV available on the computer,
prepare a data folder and align those tracks before copying the folder to the
phone.

```text
python tools/prepare_game_data.py "<Special Contents installation>" "<staged game data>"
python tools/prepare_drama_subtitles.py "<Special Contents installation>" "<staged game data>/subtitles/special.en.json"
```

The helper reads the supplied package and compares audio at several points per
chapter. It rebases matching subtitle timestamps and writes only the optional
caption file. English mode uses it with the original archive audio. The app
checks each chapter’s audio hash before displaying its cues. Both the generated
file and the external MKVs belong with the user’s private game data.

For the installed English edition, use `Wa2SC/subtitles/special.en.json`. For an additional English translation, put the file prepared from that translation's media beside its archive at `Wa2SC/translations/<provider>/special.en.json`. The player can play the archive audio without a caption file.
