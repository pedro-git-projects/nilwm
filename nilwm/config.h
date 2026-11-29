#include <X11/X.h>

/* appearance */
static const unsigned int borderpx  = 1;
static const unsigned int gappx     = 15;
static const int          showbar   = 1;
static const unsigned int snap      = 32;   /* px */
static const int          topbar    = 1;    /* 0 = bottom bar */
static const Bool         viewontag = True; /* follow a window to the tag it's sent to */

/* systray */
static const int          showsystray             = 1;
static const unsigned int systrayspacing          = 2; /* px */
static const unsigned int systraypinning          = 0; /* 0 = follow selected monitor */
static const int          systraypinningfailfirst = 1; /* pin fails: 1 = first monitor, 0 = last */

/* fonts */
static const char *fonts[]     = { "Noto Sans Mono:size=12" };
static const char  dmenufont[] = "Noto Sans Mono:size=12";

/* colors (gruvbox) */
static const char norm_fg[] = "#ebdbb2";
static const char norm_bg[] = "#282828";
static const char sel_fg[]  = "#1d2021";
static const char sel_bg[]  = "#BB7548";

static const unsigned int baralpha    = OPAQUE;
static const unsigned int borderalpha = OPAQUE;

static const char *colors[][3] = {
    /*               fg       bg       border */
    [SchemeNorm] = { norm_fg, norm_bg, norm_bg },
    [SchemeSel]  = { sel_fg,  sel_bg,  sel_bg  },
};

static const unsigned int alphas[][3] = {
    /*               fg      bg        border */
    [SchemeNorm] = { OPAQUE, baralpha, borderalpha },
    [SchemeSel]  = { OPAQUE, baralpha, borderalpha },
};

/* tagging */
static const char *tags[] = { "一", "二", "三", "四", "五", "六", "七", "八", "九" };

/* window rules (find the class with: xprop WM_CLASS) */
// clang-format off
static const Rule rules[] = {
    /* class            instance  title  tags  float  monitor */
    { "Gimp",           NULL,     NULL,  0,    0,     -1 },
    { "Xfce4-terminal", NULL,     NULL,  0,    1,     -1 },
    { "librewolf",      NULL,     NULL,  0,    0,     -1 },
    { "guvcview",       NULL,     NULL,  0,    1,     -1 },
};
// clang-format on

/* layouts */
static const float mfact       = 0.50; /* master area size [0.05..0.95] */
static const int   nmaster     = 1;
static const int   resizehints = 1;

#include "layouts.c"

static const Layout layouts[] = {
    { "[]=", tile    },
    { "[M]", monocle },
    { "><>", NULL    }, /* floating */
    { NULL,  NULL    }, /* end marker for cyclelayout, keep last */
};

/* key definitions */
#define MODKEY Mod4Mask

// clang-format off
#define TAGKEYS(KEY, TAG)                                                      \
    { MODKEY,                           KEY, view,       { .ui = 1 << TAG } }, \
    { MODKEY | ControlMask,             KEY, toggleview, { .ui = 1 << TAG } }, \
    { MODKEY | ShiftMask,               KEY, tag,        { .ui = 1 << TAG } }, \
    { MODKEY | ControlMask | ShiftMask, KEY, toggletag,  { .ui = 1 << TAG } },

#define SHCMD(cmd) { .v = (const char *[]){ "/bin/sh", "-c", cmd, NULL } }

#define SCRIPT_DIR "/home/sazabi/.scripts/"
#define SHOT_FILE  "/home/sazabi/Pictures/screenshots/%Y-%m-%d-%s_$wx$h.jpg"

/* commands */
static char dmenumon[2] = "0"; /* set by spawn() */
static const char *dmenucmd[] = {
    "dmenu_run",
    "-m",  dmenumon,
    "-fn", dmenufont,
    "-nb", norm_bg,
    "-nf", norm_fg,
    "-sb", sel_bg,
    "-sf", sel_fg,
    NULL,
};

static const char *term[]        = { "alacritty",         NULL };
static const char *files[]       = { "thunar",            NULL };
static const char *browser[]     = { "firefox-bin",       NULL };
static const char *browser_alt[] = { "qutebrowser",       NULL };
static const char *notes[]       = { "obsidian",          NULL };
static const char *webcam[]      = { "guvcview",          NULL };
static const char *calendar[]    = { "gsimplecal",        NULL };
static const char *taskmgr[]     = { "xfce4-taskmanager", NULL };
static const char *logout[]      = { "simplexit",         NULL };

static const char *shot[]     = { "scrot", "-d3",       SHOT_FILE, NULL };
static const char *shot_win[] = { "scrot", "--focused", SHOT_FILE, NULL };

static const char *kew_window[]  = { "kew-tray", "--cmd",  "togglewindow", NULL };
static const char *kew_menu[]    = { "kew-tray", "--menu", NULL                 };
static const char *kew_toggle[]  = { "kew-tray", "--cmd",  "toggle",       NULL };
static const char *kew_next[]    = { "kew-tray", "--cmd",  "next",         NULL };
static const char *kew_prev[]    = { "kew-tray", "--cmd",  "prev",         NULL };
static const char *kew_shuffle[] = { "kew-tray", "--cmd",  "shuffle",      NULL };

static const char *vol_mute[]   = { SCRIPT_DIR "voctl.sh", "mute", NULL };
static const char *vol_unmute[] = { SCRIPT_DIR "voctl.sh", "mute", NULL };
static const char *vol_up[]     = { SCRIPT_DIR "voctl.sh", "up",   NULL };
static const char *vol_down[]   = { SCRIPT_DIR "voctl.sh", "down", NULL };
static const char *kbd_layout[] = { SCRIPT_DIR "kbd.sh",   NULL         };
// clang-format on

#include "selfrestart.c"
#include "shiftview.c"
#include "confine.c"

static Key keys[] = {
    /* modifier             key                   function        argument */

    /* ── Latin ── */

    /* launchers */
    { 0,                    XK_Home,              spawn,          { .v = shot }        },
    { ShiftMask,            XK_Home,              spawn,          { .v = shot_win }    },
    { MODKEY,               XK_p,                 spawn,          { .v = dmenucmd }    },
    { MODKEY,               XK_Return,            spawn,          { .v = term }        },
    { MODKEY | ShiftMask,   XK_Return,            spawn,          { .v = files }       },
    { MODKEY,               XK_o,                 spawn,          { .v = browser }     },
    { MODKEY | ShiftMask,   XK_o,                 spawn,          { .v = browser_alt } },
    { MODKEY,               XK_g,                 spawn,          { .v = webcam }      },
    { MODKEY,               XK_x,                 spawn,          { .v = logout }      },
    { MODKEY | ShiftMask,   XK_k,                 spawn,          { .v = kbd_layout }  },

    /* kew */
    { MODKEY,               XK_s,                 spawn,          { .v = kew_window }  },
    { MODKEY,               XK_m,                 spawn,          { .v = kew_menu }    },
    { MODKEY | ShiftMask,   XK_p,                 spawn,          { .v = kew_toggle }  },
    { MODKEY,               XK_Right,             spawn,          { .v = kew_next }    },
    { MODKEY,               XK_Left,              spawn,          { .v = kew_prev }    },
    { MODKEY | ShiftMask,   XK_s,                 spawn,          { .v = kew_shuffle } },

    /* audio */
    { MODKEY | ShiftMask,   XK_m,                 spawn,          { .v = vol_mute }    },
    { MODKEY | ShiftMask,   XK_u,                 spawn,          { .v = vol_unmute }  },
    { MODKEY,               XK_Up,                spawn,          { .v = vol_up }      },
    { MODKEY,               XK_Down,              spawn,          { .v = vol_down }    },

    /* windows and layout */
    { MODKEY,               XK_b,                 togglebar,      { 0 }                },
    { MODKEY,               XK_j,                 focusstack,     { .i = +1 }          },
    { MODKEY,               XK_k,                 focusstack,     { .i = -1 }          },
    { MODKEY,               XK_i,                 incnmaster,     { .i = +1 }          },
    { MODKEY,               XK_d,                 incnmaster,     { .i = -1 }          },
    { MODKEY,               XK_h,                 setmfact,       { .f = -0.05 }       },
    { MODKEY,               XK_l,                 setmfact,       { .f = +0.05 }       },
    { MODKEY,               XK_minus,             setgaps,        { .i = -1 }          },
    { MODKEY,               XK_equal,             setgaps,        { .i = +1 }          },
    { MODKEY | ShiftMask,   XK_equal,             setgaps,        { .i = 0 }           },
    { MODKEY,               XK_q,                 killclient,     { 0 }                },
    { MODKEY,               XK_space,             cyclelayout,    { .i = +1 }          },
    { MODKEY | ControlMask, XK_comma,             cyclelayout,    { .i = -1 }          },
    { MODKEY | ControlMask, XK_period,            cyclelayout,    { .i = +1 }          },
    { MODKEY | ShiftMask,   XK_space,             togglefloating, { 0 }                },
    { MODKEY | ShiftMask,   XK_b,                 toggleconfine,  { 0 }                },

    /* monitors */
    { MODKEY,               XK_comma,             focusmon,       { .i = -1 }          },
    { MODKEY,               XK_period,            focusmon,       { .i = +1 }          },
    { MODKEY | ShiftMask,   XK_comma,             tagmon,         { .i = -1 }          },
    { MODKEY | ShiftMask,   XK_period,            tagmon,         { .i = +1 }          },

    /* ── Cyrillic (same physical keys) ── */

    /* launchers */
    { MODKEY,               XK_Cyrillic_ze,       spawn,          { .v = dmenucmd }    },
    { MODKEY,               XK_Cyrillic_shcha,    spawn,          { .v = browser }     },
    { MODKEY | ShiftMask,   XK_Cyrillic_shcha,    spawn,          { .v = browser_alt } },
    { MODKEY,               XK_Cyrillic_pe,       spawn,          { .v = webcam }      },
    { MODKEY,               XK_Cyrillic_te,       spawn,          { .v = notes }       },
    { MODKEY,               XK_Cyrillic_che,      spawn,          { .v = logout }      },
    { MODKEY | ShiftMask,   XK_Cyrillic_el,       spawn,          { .v = kbd_layout }  },

    /* kew */
    { MODKEY,               XK_Cyrillic_yeru,     spawn,          { .v = kew_window }  },

    /* audio */
    { MODKEY | ShiftMask,   XK_Cyrillic_softsign, spawn,          { .v = vol_mute }    },
    { MODKEY | ShiftMask,   XK_Cyrillic_ghe,      spawn,          { .v = vol_unmute }  },

    /* windows and layout */
    { MODKEY,               XK_Cyrillic_i,        togglebar,      { 0 }                },
    { MODKEY,               XK_Cyrillic_o,        focusstack,     { .i = +1 }          },
    { MODKEY,               XK_Cyrillic_el,       focusstack,     { .i = -1 }          },
    { MODKEY,               XK_Cyrillic_sha,      incnmaster,     { .i = +1 }          },
    { MODKEY,               XK_Cyrillic_ve,       incnmaster,     { .i = -1 }          },
    { MODKEY,               XK_Cyrillic_er,       setmfact,       { .f = -0.05 }       },
    { MODKEY,               XK_Cyrillic_de,       setmfact,       { .f = +0.05 }       },
    { MODKEY,               XK_Cyrillic_shorti,   killclient,     { 0 }                },
    { MODKEY | ControlMask, XK_Cyrillic_be,       cyclelayout,    { .i = -1 }          },
    { MODKEY | ControlMask, XK_Cyrillic_yu,       cyclelayout,    { .i = +1 }          },

    /* monitors */
    { MODKEY,               XK_Cyrillic_be,       focusmon,       { .i = -1 }          },
    { MODKEY,               XK_Cyrillic_yu,       focusmon,       { .i = +1 }          },
    { MODKEY | ShiftMask,   XK_Cyrillic_be,       tagmon,         { .i = -1 }          },
    { MODKEY | ShiftMask,   XK_Cyrillic_yu,       tagmon,         { .i = +1 }          },

    /* ── tags ── */

    // clang-format off
    TAGKEYS(XK_1, 0)
    TAGKEYS(XK_2, 1)
    TAGKEYS(XK_3, 2)
    TAGKEYS(XK_4, 3)
    TAGKEYS(XK_5, 4)
    TAGKEYS(XK_6, 5)
    TAGKEYS(XK_7, 6)
    TAGKEYS(XK_8, 7)
    TAGKEYS(XK_9, 8)
    // clang-format on
};

/* mouse buttons */
static Button buttons[] = {
    /* click         mask    button   function        argument */
    { ClkLtSymbol,   0,      Button1, setlayout,      { 0 }                },
    { ClkLtSymbol,   0,      Button3, setlayout,      { .v = &layouts[2] } },
    { ClkWinTitle,   0,      Button2, zoom,           { 0 }                },
    { ClkStatusText, 0,      Button1, spawn,          { .v = taskmgr }     },
    { ClkStatusText, 0,      Button2, spawn,          { .v = files }       },
    { ClkStatusText, 0,      Button3, spawn,          { .v = calendar }    },
    { ClkClientWin,  MODKEY, Button1, movemouse,      { 0 }                },
    { ClkClientWin,  MODKEY, Button2, togglefloating, { 0 }                },
    { ClkClientWin,  MODKEY, Button3, resizemouse,    { 0 }                },
    { ClkTagBar,     0,      Button1, view,           { 0 }                },
    { ClkTagBar,     0,      Button3, toggleview,     { 0 }                },
    { ClkTagBar,     MODKEY, Button1, tag,            { 0 }                },
    { ClkTagBar,     MODKEY, Button3, toggletag,      { 0 }                },
};
