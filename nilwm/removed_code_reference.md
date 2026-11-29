# dwm config.h — removed code reference

Nov 29, 2026 · @Pedro

## Summary

The 2026-11-29 cleanup removed 15 pieces of commented-out or dead code from `config.h`; nothing you use day to day changed. Each removed piece is below, exactly as it was, with where it lived and what restoring it involves.

Two things changed behavior, both fixes:

- **Mod+ы** (`XK_Cyrillic_yeru`) pointed at `music`, which was already commented out, so the file didn't compile. It now runs `kewwindow`, like Mod+s.
- **Mod+Ctrl+Shift+o** and **Mod+Ctrl+Shift+щ** ran `browser3`, an empty command, so pressing them did nothing. Both bindings are gone.

To restore something: paste the definition back above `static Key keys[]`, add its row to `keys[]`, then `sudo make clean install` and restart dwm. Check the key in the restore notes isn't taken first.

## Appearance

**JoyPixels emoji font.** A second entry in `fonts[]`, after Noto Sans Mono. Restore it if emoji in window titles or slstatus render as boxes; it needs the JoyPixels font installed and, on some setups, dwm's color-emoji patch.

```c
static const char *fonts[] = {
    "Noto Sans Mono:size=12",
    // "JoyPixels:size=16:antialias=true:autohint=true"
};
```

**Roman numeral tags.** The alternative to the current 一…九 tags. To switch, replace the `tags[]` line.

```c
static const char *tags[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX" };
```

**`col_gray5`, the green border color.** Defined but not used anywhere in `colors[]`, so it was dead. To use it as the focused-window border, put it back and swap it into the third column of `SchemeSel` (now `col_accent`, after the color rename).

```c
static const char col_gray5[] = "#a9b665"; // border
```

**Grid layout.** Commented out of `layouts[]`. It goes *before* the `{ NULL, NULL }` row, which must stay last for `cyclelayout`; `grid` has to exist in `layouts.c`.

```c
{ "HHH", grid },
```

## Music

kew-tray replaced all of these. Every key they used is now taken by a `kew*` binding, so restoring one means picking a new key or dropping the kew one.

| Removed setup | Keys it used | Taken now by |
| --- | --- | --- |
| spotty-tray (Spotify) | Mod+s, Mod+l | `kewwindow`, `setmfact` |
| kitty + kew | Mod+s, Mod+ы | `kewwindow` |
| playerctl for kew | Mod+Right, Mod+Left, Mod+Shift+s, Mod+Shift+p | `kewnext`, `kewprev`, `kewshuffle`, `kewtoggle` |
| spotify\_player in alacritty | none (never bound) | — |

**spotty-tray (Spotify).** Note that Mod+l was bound to both `spotifymenu` and `setmfact`, so it fired both; give the menu another key if you bring it back.

```c
static const char *music[] = {
    "spotty-tray",
    "-i",
    "/home/sazabi/Pictures/icons/ocarina.png",
    NULL
};

// spotty-tray definitions
static const char *spotifymenu[]   = {"spotty-tray", "--menu", NULL};
static const char *spotifytoggle[] = {"spotty-tray", "--cmd", "toggle", NULL};
static const char *spotifynext[]   = {"spotty-tray", "--cmd", "next", NULL};
static const char *spotifyprev[]   = {"spotty-tray", "--cmd", "prev", NULL};

/* keys[] */
{ MODKEY, XK_s, spawn, { .v = music } },
{ MODKEY, XK_l, spawn, { .v = spotifymenu } },
```

`spotifytoggle`, `spotifynext` and `spotifyprev` were defined but never bound.

**spotify\_player in a terminal.** A TUI Spotify client; defined, never bound.

```c
static const char *spotifyterm[] = {"alacritty", "-e", "spotify_player", NULL};
```

**kew in kitty.** The launcher before kew-tray. Don't bring it back alongside kew-tray: it starts a second kew. `kewwindow` launches kew when it isn't running.

```c
static const char *music[] = { "kitty", "kew", NULL };
```

**playerctl controls for kew.** Same actions as the `kew*` commands, through playerctl instead of kew-tray. Useful if you ever drop kew-tray but keep kew.

```c
static const char *playernext[]    = {"playerctl", "-p", "kew", "next", NULL};
static const char *playerprev[]    = {"playerctl", "-p", "kew", "previous", NULL};
static const char *playershuffle[] = {"playerctl", "-p", "kew", "shuffle", "Toggle", NULL};
static const char *playertoggle[]  = {"playerctl", "-p", "kew", "play-pause", NULL};

/* keys[] */
{ MODKEY,             XK_Right, spawn, { .v = playernext } },
{ MODKEY,             XK_Left,  spawn, { .v = playerprev } },
{ MODKEY | ShiftMask, XK_s,     spawn, { .v = playershuffle } },
{ MODKEY | ShiftMask, XK_p,     spawn, { .v = playertoggle } },
```

## Audio

**PulseAudio / ALSA volume commands.** The pre-PipeWire versions of `mutecmd`, `volupcmd` and `voldowncmd`, using `amixer`. To go back, replace the matching `voctl.sh` definitions with these; the key bindings (Mod+Shift+m, Mod+Up, Mod+Down) stay as they are.

```c
static const char *mutecmd[] = {
  "amixer", "-q", "set", "Master", "toggle", NULL,
};
static const char *volupcmd[] = {
  "amixer", "-q", "set", "Master", "5%+", "unmute", NULL,
};
static const char *voldowncmd[] = {
  "amixer", "-q", "set", "Master", "5%-", "unmute", NULL,
};
```

There was never an amixer `unmutecmd`; with these, `mutecmd` already toggles.

## Other

**`browser3`, an empty placeholder.** A third browser slot with no program in it, bound on both layouts. Pressing the keys spawned nothing. To use the slot, fill in a program name and add the bindings back.

```c
static const char *browser3[] = { NULL, NULL };

/* keys[], Latin and Cyrillic */
{ MODKEY | ControlMask | ShiftMask, XK_o,               spawn, { .v = browser3 } },
{ MODKEY | ControlMask | ShiftMask, XK_Cyrillic_shcha,  spawn, { .v = browser3 } },
```

**Mod+n for notes (Obsidian), Latin layout.** Commented out, while the Cyrillic Mod+т binding for `notes` is still active, so `notes` itself stayed. Mod+n is free if you want it back.

```c
{ MODKEY, XK_n, spawn, { .v = notes } },
```

**`toggleconfine` condition (simplified, not removed).** Mod+Shift+b used `togglefloating == NULL ? NULL : toggleconfine`. A function's address is never NULL, so this always meant `toggleconfine`; it now says so directly. The long expression was also what made the function column of `keys[]` so wide.

```c
/* before */
{ MODKEY | ShiftMask, XK_b, togglefloating == NULL ? NULL : toggleconfine, { 0 } },
/* after */
{ MODKEY | ShiftMask, XK_b, toggleconfine, { 0 } },
```

**Mod+ы fix.** It pointed at `music` after `music` had been commented out, which broke the build. It now uses `kewwindow`.

```c
/* before */
{ MODKEY, XK_Cyrillic_yeru, spawn, { .v = music } },
/* after */
{ MODKEY, XK_Cyrillic_yeru, spawn, { .v = kewwindow } },
```

## Kept on purpose

These look unused or odd but stayed in `config.h`.

| Item | Why it stays |
| --- | --- |
| `{ NULL, NULL }` in `layouts[]` | The end marker `cyclelayout` looks for; removing it breaks Mod+Space. |
| `SHCMD` macro | Unused today, but it's dwm's standard way to bind a shell pipeline. |
| `notes` (Obsidian) | Still bound on the Cyrillic layout (Mod+т). |
| `viewontag` | Read by a patch in `dwm.c`, not by `config.h`. |
| `unmutecmd` | Bound to Mod+Shift+u, but it runs `voctl.sh mute`, the same as `mutecmd`. Probably meant to be a separate unmute; worth fixing. |

## Renamed

After the cleanup, names you own were renamed to say what they are, so most comments could go. Snippets above use the old names; translate with this table when restoring. Names dwm or a patch reads (`dmenucmd`, `borderpx`, `colors`, …) were not touched.

| Old name | New name |
| --- | --- |
| `col_gray3` | `norm_fg` |
| `col_gray1`, `col_gray2` | `norm_bg` |
| `col_gray4` | `sel_fg` |
| `col_cyan` | `sel_bg` |
| `termcmd` | `term` |
| `filecmd` | `files` |
| `browser2` | `browser_alt` |
| `taskmanager` | `taskmgr` |
| `scrotcmd`, `scrotfocusedcmd` | `shot`, `shot_win` |
| `kewwindow`, `kewmenu`, `kewtoggle` | `kew_window`, `kew_menu`, `kew_toggle` |
| `kewnext`, `kewprev`, `kewshuffle` | `kew_next`, `kew_prev`, `kew_shuffle` |
| `mutecmd`, `unmutecmd` | `vol_mute`, `vol_unmute` |
| `volupcmd`, `voldowncmd` | `vol_up`, `vol_down` |
| `kbdlayout` | `kbd_layout` |
| `/home/sazabi/.scripts/` (repeated) | `SCRIPT_DIR` |
| screenshot path (repeated) | `SHOT_FILE` |
