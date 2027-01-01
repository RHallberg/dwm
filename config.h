/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 2;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const unsigned int gappih    = 20;       /* horiz inner gap between windows */
static const unsigned int gappiv    = 10;       /* vert inner gap between windows */
static const unsigned int gappoh    = 10;       /* horiz outer gap between windows and screen edge */
static const unsigned int gappov    = 30;       /* vert outer gap between windows and screen edge */
static const int swallowfloating    = 0;        /* 1 means swallow floating windows by default */
static       int smartgaps          = 0;        /* 1 means no outer gap when there is only one window */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int horizpadbar        = 2;        /* horizontal padding for statusbar */
static const int vertpadbar         = 2;        /* vertical padding for statusbar */
static const char *fonts[]          = {"Iosevka Fixed Medium:size=13", "Iosevka Nerd Font Mono:size=26" };
static const char dmenufont[]       = "Iosevka Nerd Font Mono:size=14";
static const char *colors[][3][3]   = {
	/* light */
	{
		/*               fg         bg         border   */
		[SchemeNorm] = { "#4c4f69", "#e6e9ef", "#6C6F85" },
		[SchemeSel]  = { "#1E66F5", "#e6e9ef", "#1E66F5" },
		[SchemeBarLine] = { "#4c4f69", "#e6e9ef", "#4c4f69" },
	},
	/* dark */
	{
		[SchemeNorm] = { "#cdd6f4", "#1e1e2e", "#6c7086" },
		[SchemeSel]  = { "#89b4fa", "#1e1e2e", "#89b4fa" },
		[SchemeBarLine] = { "#45475a", "#1e1e2e", "#45475a" },
	},
};

static const char *const autostart[] = {
	"ghostty", NULL,
	"mpd", NULL,
	"dwmblocks", NULL,
	"picom", NULL,
	"dunst", NULL,
	"keepassxc", NULL,
	NULL /* terminate */
};

/* tagging */
static const char *tags[] = { "", "󰖟", "", "", "", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
/* class          instance    title        tags mask  isfloating  isterminal  noswallow  noborder  monoclenogaps  monitor */
{ "Gimp",         NULL,       NULL,        0,         1,           0,           0,         0,       0,            -1 },
{ "KeePassXC",    NULL,       NULL,        0,         0,           0,           0,         0,       0,             2 },
{ "Brave",        NULL,       NULL,        1 << 1,    0,           0,           0,         0,       0,            -1 },
{ "zen",          NULL,       NULL,        1 << 1,    0,           0,           0,         1,       1,            -1 },
{ "qutebrowser",  NULL,       NULL,        1 << 1,    0,           0,           0,         1,       1,             0 },
{ NULL,           NULL,       "ncmpcpp",   1 << 3,    0,           0,           0,         0,       0,            -1 },
{ NULL,           NULL,       "Nicotine",  1 << 3,    0,           0,           0,         0,       0,            -1 },
{ "Spotify",      NULL,       NULL,        1 << 3,    0,           0,           0,         0,       0,            -1 },
{ "steam",        NULL,       NULL,        1 << 4,    0,           0,           0,         0,       0,            -1 },
{ NULL,           "ghostty",  NULL,        0,         0,           1,           0,         0,       0,            -1 },
{ "St",           NULL,       NULL,        0,         0,           1,           0,         0,       0,            -1 },
{ "mpd_nowplaying",  NULL,       NULL,     0,         1,           0,           1,         0,       0,            -1 },


};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 144;  /* refresh rate (per second) for client move/resize */

#define FORCE_VSPLIT 1  /* nrowgrid layout: force two clients to always split vertically */
#include "vanitygaps.c"

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "Tile",      tile },    /* first entry is default */
	{ "Monocle",      monocle },
	{ "Floating",      NULL },    /* no layout function means floating behavior */
	{ "Spiral",      spiral },
	{ "Dwindle",     dwindle },
	{ "Deck",      deck },
	{ "Bstack",      bstack },
	{ "HBstack",      bstackhoriz },
	{ "Grid",      grid },
	{ "Nrowgrid",      nrowgrid },
	{ "Hgrid",      horizgrid },
	{ "Nogapgrid",      gaplessgrid },
	{ "Cmaster",      centeredmaster },
	{ "Cfmaster",      centeredfloatingmaster },
	{ NULL,       NULL },
};

/* signal definitions */
/* signum must be greater than 0 */
/* trigger signals using `xsetroot -name "fsignal:<signum>"` */
static Signal signals[] = {
	/* signum       function        argument  */
	{ 1,            setlayout,      {.v = &layouts[0]} },
	{ 2,            setlayout,      {.v = &layouts[1]} },
	{ 3,            setlayout,      {.v = &layouts[2]} },
	{ 4,            setlayout,      {.v = &layouts[3]} },
	{ 5,            setlayout,      {.v = &layouts[4]} },
	{ 6,            setlayout,      {.v = &layouts[5]} },
	{ 7,            setlayout,      {.v = &layouts[6]} },
	{ 8,            setlayout,      {.v = &layouts[7]} },
	{ 9,            setlayout,      {.v = &layouts[8]} },
	{ 10,            setlayout,      {.v = &layouts[9]} },
	{ 11,            setlayout,      {.v = &layouts[10]} },
	{ 12,            setlayout,      {.v = &layouts[11]} },
	{ 13,            setlayout,      {.v = &layouts[12]} },
	{ 14,            setlayout,      {.v = &layouts[13]} },
	{ 15,            quit,           {1} },
	{ 16,            settheme,       {.ui = 0} }, /* light */
	{ 17,            settheme,       {.ui = 1} }, /* dark */
};
/* key definitions */
#define MODKEY Mod1Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, NULL };
static const char *dmenushortcutcmd[] = { "dmenu_aliases", "-i", "-m", dmenumon, "-fn", dmenufont, NULL };
static const char *termcmd[]  = { "ghostty", NULL };
static const char *browsercmd[]  = { "zen-browser", NULL };
static const char *emojipickercmd[] = { "emoji_picker", NULL};
static const char *bookmarkcmd[] = { "bookmarks", NULL};
static const char *otherbookmarkcmd[] = { "bookmarks-qute", NULL};
static const char *albumpickercmd[] = { "albumpicker", NULL};
static const char *layoutmenucmd[] = { "layout-menu", NULL};
static const char *calccmd[] = { "dmenu", "-C", "-p", "calculate", NULL};
static const char *screenrecordcmd[] = { "screenrecord", NULL};
static const char *wiremixcmd[] = { "ghostty", "--initial-command=wiremix", NULL};
static const char *shutdownmenucmd[] = { "shutdown-menu", NULL};
static const char *notescmd[] = { "notes", NULL};
static const char *mpvwebcmd[] = { "mpv-web", NULL};


#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY|ShiftMask,             XK_p,      spawn,          {.v = dmenushortcutcmd } },
	{ Mod4Mask,                     XK_space,  spawn,          {.v = dmenucmd } },
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY|ShiftMask,             XK_b,      spawn,          {.v = browsercmd } },
	{ MODKEY|ShiftMask,             XK_e,      spawn,          {.v = emojipickercmd } },
	{ MODKEY|Mod4Mask,              XK_b,      spawn,          {.v = bookmarkcmd } },
	{ Mod4Mask,                     XK_b,      spawn,          {.v = otherbookmarkcmd } },
	{ MODKEY|Mod4Mask,              XK_s,      spawn,          SHCMD("searcher ~/.local/share/search_engines/engines.csv")},
	{ Mod4Mask,                     XK_s,      spawn,          SHCMD("searcher ~/.local/share/search_engines/main_engines.csv") },
	{ MODKEY|Mod4Mask,              XK_v,      spawn,          {.v = mpvwebcmd } },
	{ MODKEY|ShiftMask,             XK_m,      spawn,          {.v = albumpickercmd } },
	{ MODKEY|ShiftMask|Mod4Mask,    XK_r,      spawn,          {.v = screenrecordcmd } },
	{ Mod4Mask,                     XK_m,      spawn,          {.v = wiremixcmd } },
	{ Mod4Mask,                     XK_c,      spawn,          {.v = calccmd } },
	{ Mod4Mask,                     XK_n,      spawn,          {.v = notescmd } },
	{ MODKEY|ShiftMask,             XK_l,      spawn,          {.v = layoutmenucmd } },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_Return, zoom,           {0} },
	{ Mod4Mask,                     XK_F10,    spawn,          SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle; kill -44 $(pidof dwmblocks)") },
	{ Mod4Mask,                     XK_F12,    spawn,          SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0%- && wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%+; kill -44 $(pidof dwmblocks)") },
	{ Mod4Mask,                     XK_F11,    spawn,          SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0%+ && wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%-; kill -44 $(pidof dwmblocks)") },
	{ Mod4Mask,                     XK_F9,     spawn,          SHCMD("playerctl next -p 'spotify' || mpc next; kill -43 $(pidof dwmblocks)")},
	{ Mod4Mask,                     XK_F7,     spawn,          SHCMD("playerctl previous -p 'spotify' || mpc prev; kill -43 $(pidof dwmblocks)")},
	{ Mod4Mask,                     XK_F8,     spawn,          SHCMD("playerctl play-pause -p 'spotify' || (mpc pause-if-playing || mpc play); kill -43 $(pidof dwmblocks)")},
	{ Mod4Mask,                     XK_t,      spawn,          SHCMD("dwm-tabs attach")},
	{ Mod4Mask|ShiftMask,           XK_t,      spawn,          SHCMD("dwm-tabs detach")},
	{ Mod4Mask|ShiftMask,           XK_y,      spawn,          SHCMD("ghostty -e yazi")},
	{ MODKEY|Mod4Mask,              XK_u,      incrgaps,       {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_u,      incrgaps,       {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_i,      incrigaps,      {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_i,      incrigaps,      {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_o,      incrogaps,      {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_o,      incrogaps,      {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_6,      incrihgaps,     {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_6,      incrihgaps,     {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_7,      incrivgaps,     {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_7,      incrivgaps,     {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_8,      incrohgaps,     {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_8,      incrohgaps,     {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_9,      incrovgaps,     {.i = +1 } },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_9,      incrovgaps,     {.i = -1 } },
	{ MODKEY|Mod4Mask,              XK_0,      togglegaps,     {0} },
	{ MODKEY|Mod4Mask|ShiftMask,    XK_0,      defaultgaps,    {0} },
	{ MODKEY|ControlMask,           XK_comma,  cyclelayout,    {.i = -1 } },
	{ MODKEY|ControlMask,           XK_period, cyclelayout,    {.i = +1 } },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY|ShiftMask,             XK_c,      killclient,     {0} },
	{ Mod4Mask|ShiftMask,           XK_d,      spawn,          SHCMD("darkmode") },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY|ShiftMask,             XK_f,      togglefullscr,  {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_q,      spawn,          {.v = shutdownmenucmd} },
	{ MODKEY|ControlMask|ShiftMask, XK_q,      quit,           {1} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

