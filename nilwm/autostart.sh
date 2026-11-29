#!/bin/bash
# Run by dwm at startup (dwm.c: localshare is patched to ".config", so the
# path dwm looks at is ~/.config/dwm/autostart.sh).
#
# NOTE: monitor layout lives in ~/.xprofile, not here -- see the comment there.

# Launch "$@" unless it is already running.
# $1 may be a bare name or a full path; never a whole command in one string.
run() {
    local name=${1##*/}
    if [ ${#name} -gt 15 ]; then
        pgrep -f "$1" >/dev/null && return   # pgrep -x can't match names >15 chars
    else
        pgrep -x "$name" >/dev/null && return
    fi
    "$@" &
}

# --- audio ---
run /usr/bin/pipewire
run /usr/bin/pipewire-pulse
run /usr/bin/wireplumber

# --- applets ---
run dunst
run /usr/libexec/polkit-gnome-authentication-agent-1
run numlockx on
run pasystray
run slstatus
run unclutter
run keepassxc

# --- compositor ---
run picom --config "$HOME/.config/dwm/picom.conf"

# --- wallpaper ---
"$HOME/Downloads/bin/simplewall/simple-wallpaper" --restore &

# --- set primary monitor ---
run xrandr --output DisplayPort-1 --primary
