/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx = 5; /* border pixel of windows */
static const unsigned int gappx    = 5; /* gaps between windows */
static const unsigned int snap     = 8; /* snap pixel */
static const int swallowfloating   = 0; /* 1 means swallow floating windows by default */
static const int showbar           = 1; /* 0 means no bar */
static const int topbar            = 1;  /* 0 means bottom bar */
static const int vertpad           = 0; /* vertical margin of bar */
static const int sidepad           = 0; /* horizontal margin of bar */
static const int horizpadbar       = 12; /* horizontal padding for statusbar */
static const int vertpadbar        = 13;  /* vertical padding for statusbar */
static const int monoclemode       = 2; /* automatically switch to tiled mode after opening 2 windows */
//"Comic Mono:pixelsize=18:antialias=true:autohint=true",
static const char *fonts[]    = { "Aa斯哈斯哈手写体,:pixelsize=25:antialias=true:autohint=true","NotoColorEmoji:pixelsize=21:antialias=true:autohint=true"};
static const char dmenufont[] = "Comic Mono:size=15";
static const char col_gray1[] = "#222222";
static const char col_gray2[] = "#444444";
static const char col_gray3[] = "#bbbbbb";
static const char col_gray4[] = "#eeeeee";
static const char col_cyan[] = "#16453e";

static const char col_dark[] = "#32302f";
static const char col_light[] = "#ebdbb2";
static const char col_accent_active[] = "#d3869b";
static const char col_accent_norm[] = "#a89984";




static const char *colors[][3] = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_light, col_dark, col_accent_norm },
	[SchemeSel]  = { col_dark, col_accent_norm,  col_accent_active },
};

/* tagging */
static const char *tags[] = {"一", "二", "三", "四", "五", "六", "七", "八"};


static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance  title            tags mask  isfloating  isterminal noswallow  monitor  scratch key */
	{ "Gimp",     NULL,     NULL,            0,         1,          0,         0,         -1,      0   },
	{ "firefox",  NULL,     NULL,            1 << 8,    0,          0,         -1,        -1,      0   },
	{ "St",       NULL,     NULL,            0,         0,          1,         0,         -1,      0   },
	{ NULL,       NULL,    "Event Tester",   0,         0,          0,         1,         -1,      0   }, /* xev */
	/* scratchpads: keep these after the "St" rule, a later matching rule overrides isfloating */
	{ NULL,       NULL,    "scratchpad",     0,         1,          1,         0,         -1,     's'  },
};

/* layout(s) */
static const float mfact        = 0.65; /* factor of master area size [0.05..0.95] */
static const int nmaster        = 1;    /* number of clients in master area */
static const int resizehints    = 0; /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

#include "fibonacci.c"
#include "tcl.c"
static const Layout layouts[] = {
	/* symbol     arrange function🐒 */
	{ "🐵",   monocle }, /* first entry is default */
	{ "🍌",      tile }, 
	{ "><>",      NULL }, /* no layout function means floating behavior */
	{ "[柱]",     tcl },
	{ "[@]",      spiral },
	{ "[\\]",     dwindle },
};

/* key definitions */
#define MODKEY Mod1Mask //alt
#define WINDOWSKEY Mod4Mask //windows key

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },


/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb",  col_dark, "-nf",  col_light, "-sb", col_accent_active, "-sf", col_dark, NULL };
static const char *termcmd[]  = { "st", NULL };
/* first arg only serves to match against the scratch key in rules */
static const char *scratchpadcmd[] = { "s", "st", "-t", "scratchpad", NULL };
static const char *scrotcmd[] = { "scrot", "-s", NULL };
static const char *obsidian[] = { "obsidian", NULL };
static const char *anki[]     = { "anki", NULL };
static const char *librewolf[]     = { "qutebrowser", NULL };
static const char *overskride[]     = { "overskride", NULL };
static const char *signalapp[]      = { "signal-desktop", NULL };
static const char *discord[]     = { "discord", NULL };


static const Key keys[] = {
	/* modifier                      key        function        argument */
	{ WINDOWSKEY,                    XK_l,      spawn,          SHCMD("slock") },
	{ MODKEY,                        XK_Print,  spawn,          {.v = scrotcmd } },
	{ MODKEY | ControlMask,          XK_o,      spawn,          {.v = obsidian } },
	{ MODKEY,                        XK_o,      spawn,          {.v = anki } },
	{ MODKEY,                        XK_w,      spawn,          {.v = librewolf } },
	{ MODKEY,                        XK_e,      spawn,          {.v = overskride } },
	{ MODKEY | ShiftMask,            XK_a,      spawn,          {.v = signalapp } },
	{ MODKEY | ControlMask,          XK_a,      spawn,          {.v = discord } },
	{ MODKEY | ControlMask,          XK_s,      spawn,          SHCMD("cmus-remote --pause") },
	{ MODKEY | ControlMask,          XK_Up,     spawn,          SHCMD("amixer -D pipewire sset Master 4%+") },
	{ MODKEY | ControlMask,          XK_Down,   spawn,          SHCMD("amixer -D pipewire sset Master 4%-") },
	{ MODKEY | ControlMask,          XK_Right,  spawn,          SHCMD("cmus-remote --next") },
	{ MODKEY | ControlMask,          XK_Left,   spawn,          SHCMD("cmus-remote --prev") },
	{ MODKEY,                        XK_g,      spawn,          SHCMD("~/dev/pinyin.sh") },
	{ MODKEY | ShiftMask,            XK_g,      spawn,          SHCMD("~/dev/ask_chatgpt.sh") },
	{ MODKEY | ControlMask,          XK_p,      spawn,          SHCMD("~/dev/mpvp.sh")},
	{ MODKEY,                        XK_y,      togglesticky,   {0} },
	{ MODKEY,                        XK_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY | ShiftMask,            XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                        XK_grave,  togglescratch,  {.v = scratchpadcmd } },
	{ MODKEY,                        XK_b,      togglebar,      {0} },
	{ MODKEY,                        XK_j,      focusstack,     {.i = +1} },
	{ MODKEY,                        XK_k,      focusstack,     {.i = -1} },
	{ MODKEY,                        XK_i,      incnmaster,     {.i = +1} },
	{ MODKEY,                        XK_d,      incnmaster,     {.i = -1} },
	{ MODKEY,                        XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                        XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                        XK_Return, zoom,           {0} },
	{ MODKEY,                        XK_Tab,    view,           {0} },
	{ MODKEY | ShiftMask,            XK_c,      killclient,     {0} },
	{ MODKEY,                        XK_m,      setlayout,      {.v = &layouts[0] } },
	{ MODKEY,                        XK_t,      setlayout,      {.v = &layouts[1] } },
	{ MODKEY,                        XK_f,      setlayout,      {.v = &layouts[2] } },
	{ MODKEY | ShiftMask,            XK_t,      setlayout,      {.v = &layouts[3] } },
	{ MODKEY,                        XK_r,      setlayout,      {.v = &layouts[4] } },
	{ MODKEY | ShiftMask,            XK_r,      setlayout,      {.v = &layouts[5] } },
	{ MODKEY,                        XK_space,  setlayout,      {0} },
	{ MODKEY | ShiftMask,            XK_space,  togglefloating, {0} },
	{ MODKEY | ShiftMask,            XK_f,      togglefullscr,  {0} },
	{ MODKEY,                        XK_0,      view,           {.ui = ~0} },
	{ MODKEY | ShiftMask,            XK_0,      tag,            {.ui = ~0} },
	{ MODKEY,                        XK_comma,  focusmon,       {.i = -1} },
	{ MODKEY,                        XK_period, focusmon,       {.i = +1} },
	{ MODKEY | ShiftMask,            XK_comma,  tagmon,         {.i = -1} },
	{ MODKEY | ShiftMask,            XK_period, tagmon,         {.i = +1} },
	TAGKEYS(                         XK_1,                      0) 
	TAGKEYS(                         XK_2,                      1)
	TAGKEYS(                         XK_3,                      2)
	TAGKEYS(                         XK_4,                      3)
	TAGKEYS(                         XK_5,                      4)
	TAGKEYS(                         XK_6,                      5)
	TAGKEYS(                         XK_7,                      6)
	TAGKEYS(                         XK_8,                      7)
	TAGKEYS(                         XK_9,                      8)
	{ MODKEY | ShiftMask,            XK_q,      quit,           {0} },  
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle,
 * ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                 event mask      button          function            argument */
	{ ClkLtSymbol,           0,              Button1,        setlayout,          {0} },
	{ ClkLtSymbol,           0,              Button3,        setlayout,          {.v = &layouts[2]} },
	{ ClkWinTitle,           0,              Button2,        zoom,               {0} },
	{ ClkStatusText,         0,              Button2,        spawn,              {.v = termcmd} },
	{ ClkClientWin,          MODKEY,         Button1,        movemouse,          {0} },
	{ ClkClientWin,          MODKEY,         Button2,        togglefloating,     {0} },
	{ ClkClientWin,          MODKEY,         Button3,        resizemouse,        {0} },
	{ ClkTagBar,             0,              Button1,        view,               {0} },
	{ ClkTagBar,             0,              Button3,        toggleview,         {0} },
	{ ClkTagBar,             MODKEY,         Button1,        tag,                {0} },
	{ ClkTagBar,             MODKEY,         Button3,        toggletag,          {0} },
};
