# Art and references

Source material for the game's graphics. Nothing here is built into the ROM; the game reads only `graphics/`.

| Folder | What goes in it |
|---|---|
| `refs/<character>/` | Photos and other references for one character, plus a `NOTES.txt` saying who is who in each photo. |
| `style-refs/` | Pokémon Emerald sprites enlarged 8x. `gen_sprite.py` sends them to Gemini as the style to match. |
| `gen/raw/` | What Gemini drew, at full size. |
| `gen/gba/` | Those images converted to 4-bit GBA sprites. Copy one into `graphics/` to put it in the game. |
| `gen/preview/` | The GBA sprites enlarged 6x: what the game will show. |

## Adding files

- Name folders and files in lowercase with underscores: `refs/sid/sid_crop_night.png`.
- Strip location data from phone photos before committing: `exiftool -all= -overwrite_original photo.jpg`.
- No ROMs, saves or API keys. `.gitignore` already blocks `*.gba`.
- Without git, use GitHub's web page: open the folder, then Add file → Upload files.

## Making a sprite

```bash
python3 tools/lns/gen_sprite.py front sid_v4 "Sid, an ornithologist ..." --ref art/refs/sid/sid_crop_night.png
```

The script adds the pixel-grid rules and the style reference, calls Gemini, and writes the raw, GBA and preview files under `gen/`. Run it with `--help` for options and `--spend` for the spend so far. It needs a Gemini API key in the macOS Keychain item `gemini-api-key`.
