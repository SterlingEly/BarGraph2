#include <pebble.h>

// ============================================================
// Bar Graph 2 — main.c
//
// The whole watchface: settings, layout, drawing and the phone message
// handler. Time is drawn as two vertical bar graphs that fill from the bottom:
// hours on the left (12 slots, or 24 half-slots when the watch is set to 24h)
// and minutes on the right (12 slots of five minutes). Each bar has 13
// graduation lines (00 at the bottom, 12/60 at the top), each labelled with
// zero-padded digits, and the date sits below the bars.
//
// Key ideas:
// - Draw order makes the look: unfilled track, graduation lines, fills and
//   tips, then the lines inside each fill are redrawn (cut in the background
//   color by default), then digits and date. So every graduation shows inside
//   the fill as a gap and outside it as a line.
// - Layout is worked out per screen shape (prv_geo_rect(), prv_geo_round()) and
//   drawn by one routine for every watch (prv_draw_face()). Round screens put
//   the digits in a centre column and run each line out to the circle edge.
// - Horizontal spacing is a unit system: u is a layout unit (UNIT_PX), n the
//   width of the digits "00" (NUM_PX) and x a smaller spacing unit (SPACE_PX,
//   ROUND_X). Sterling's rule (2026-12-22): the space by the digits is x, and
//   the nub before each bar and the gap between the bars are 2x.
//     Rect:   margin u | number n | x | nub 2x | BAR | 2x | BAR | nub 2x | x
//             | number n | margin u; the bars take what is left.
//     Round:  BAR | nub x | x | number n | 2x | number n | x | nub x | BAR in
//             the middle; the lines run on to the circle.
//     Rect with "Digits in the center": the round arrangement with the rect
//             bar width; the lines run on to the screen edges.
// - Vertical layout is hand-set per screen (V1_* for 144x168, EMERY_*,
//   ROUND_*). The gap from the 00 labels to the date is x on rect screens and
//   2x on round ones (Sterling, 2026-12-23).
// - Colors: twelve color settings resolve into a Pal (palette) each frame.
//   Black-and-white watches ignore them and use Invert, plus an optional dotted
//   gray unfilled track.
// - Optional looks: "Show unfilled bars" (ShowTrack) draws the empty part of
//   each bar in a dim color, and "Show tips" (ShowTips, color watches) marks the
//   latest hour and minute at the top of each fill. They go together, and are
//   on by default on the Time 2 and Round 2 only. "Cut lines into filled bars"
//   (CutLines, color watches, on by default) is the classic look; off keeps
//   each line in its own color across the fill.
// - The face builds itself when it opens (see "LAUNCH ANIMATION"): the
//   graduations climb from the bottom, then the fills rise to the time.
// - Design history and measurements: PROJECT_CONTEXT.md and CHANGELOG.md.
// ============================================================

// Persistent-storage key for BarSettings: 3 since the struct was tidied before
// the first store release (2026-12-23). Key 2 held the development layout and
// is deleted on load. Never reuse a retired key.
#define SETTINGS_KEY 3
#define SETTINGS_KEY_OLD 2

// Vertical geometry for the 144x168 screens (aplite, basalt, diorite, flint),
// in pixels on a 168 px tall screen. prv_geo_rect() scales them by h/168, which
// is 1:1 on every 144x168 watch. Tuned by eye in the simulator on 2026-10-11
// (v2.13-v2.18): taller slots than the original Bar Graph (11 px, not 10).
// The 12/60 line lands at y 8 (V1_BAR_BOT - 12 * V1_SLOT_H).
// Spacing rule (Sterling, 2026-12-17): the margin above the graph equals the
// margin below the date, and the gap between the graph and the date is about
// the same. Measured on the ink (the glyphs, not their text boxes) with the
// widest date: 4 px above the 12/60 labels, 5 px from the bottom of the 00
// labels to the date, 4 px below the date (it was 4 / 4 / 5 before that).
#define V1_BAR_BOT  140   // y of the 00 line (bottom border of both bars)
#define V1_DATE_Y   144   // top of the date text box, before DATE_Y_ADJ
#define V1_SLOT_H    11   // px per hour slot (and per 5-minute slot)

// Test hook: 1 replaces the date with the widest one for the screen's date font ("MON MAY 01" in Gothic 18 Bold on
// chalk; "WED MAR 28" elsewhere, 158 px in Leco 26), to check that the date fits. Keep it 0 in anything committed.
#define DEBUG_FIXED_DATE 0

// Test hook: 1 steps the launch animation one frame (LAUNCH_FRAME_MS) per wrist tap instead of in real time, so
// an emulator can capture every frame. Keep it 0 in anything committed.
#define DEBUG_LAUNCH_TAP 0

// Fonts: built-in Pebble system fonts only, so no font resources are needed
// (the original Arial resources were dropped on 2026-10-11; see
// PROJECT_CONTEXT.md, Rejected approaches).
// Leco only has real letters on newer firmware (flint, emery, gabbro). On
// aplite, basalt, chalk and diorite it draws the letters as empty boxes, so
// those use a Gothic date instead (24 Bold on 144x168, 18 Bold on chalk).
// DATE_Y_ADJ moves the date box per platform (negative = up), because each
// font places its glyphs differently inside its text box; values were set by
// eye from simulator screenshots.
#if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  // emery (200x228) and gabbro (260x260 round): one font size up from the
  // small screens. emery's layout was locked on 2026-10-11.
  #define LABEL_FONT_KEY  FONT_KEY_GOTHIC_18_BOLD
  #define UNIT_PX         14   // layout unit u, px
  #define NUM_PX          14   // width of "00" in Gothic 18 Bold, px (measured in the simulator, 2026-10-14)
  #define SPACE_PX         7   // spacing unit x (header): emery bars 44, lines and gap 14 (Sterling's pick of 5, 6, 7 on 2026-12-23); gabbro uses the same x 7 and 44 px bars (ROUND_X, ROUND_BAR)
  #define DATE_FONT_KEY   FONT_KEY_LECO_26_BOLD_NUMBERS_AM_PM
  #define DATE_Y_ADJ       0
  #define LABEL_LH        22   // digit text box height, px (Gothic 18 line height plus room)
  #define LABEL_DY         1   // lift the digit box so the digits' centre sits on the line, px
  #define LABEL_INK_L      1   // Gothic 18 Bold digits: blank columns left of the ink, px (measured 2026-12-23)
  #define LABEL_INK_R      1   // ... and right of it; the digit boxes are moved by these so every space counts ink
  #define LABEL_INK_B      5   // ... and how far the 00 label's ink reaches below its line, px (measured 2026-12-23)
  #define ROUND_DATE_BOX  34   // gabbro: height reserved for the date under the bars, px
  // gabbro vertical layout (see "Round layout" below): 23 / 7 / 33 px before 2026-12-17.
  #define ROUND_SLOT_H    13   // gabbro: px per slot (bars 156 tall; 14 before 2026-12-17)
  #define ROUND_BAR_TOP   33   // gabbro: y of the 12/60 line
  #define ROUND_DATE_DY   12   // gabbro: date text box top, px below the 00 line; puts the date ink 2x (14 px)
                               // below the 00 labels (17 before 2026-12-23: 19 px)
  // emery: 6 px above the 12/60 labels, 7 px from the 00 labels to the date,
  // 6 px below the date (7 / 6 / 6 before 2026-12-17, when the bars moved up 1 px).
  #define EMERY_BAR_BOT  191   // emery: y of the 00 line
  #define EMERY_SLOT_H    15   // emery: px per slot (bars 180 px tall)
  #define EMERY_DATE_Y   196   // emery: top of the date text box
#else
  // 144x168 (aplite, basalt, diorite, flint) and chalk (180x180 round).
  #define LABEL_FONT_KEY  FONT_KEY_GOTHIC_14_BOLD   // or FONT_KEY_GOTHIC_14 (regular was tried on 2026-10-12 and rejected)
  #define UNIT_PX         12   // layout unit u, px (Sterling's choice, 2026-10-14)
  #define NUM_PX          11   // width of "00" in Gothic 14 Bold, px (measured in the simulator, 2026-10-14)
  #define SPACE_PX         5   // spacing unit x (header): 144 px bars 29, lines and gap 10 (Sterling's pick of 4, 5, 6 on 2026-12-23); chalk bars 24
  #define LABEL_LH        16   // digit text box height, px; 12 would clip Gothic 14
  #define LABEL_DY         1   // measured in the simulator: digit centres land exactly on the lines
  #define LABEL_INK_L      1   // Gothic 14 Bold digits: one blank column left of the ink (measured 2026-12-23)
  #define LABEL_INK_R      0   // ... and none right of it (see the note in the other branch)
  #define LABEL_INK_B      4   // ... and how far the 00 label's ink reaches below its line, px
  #define ROUND_DATE_BOX  25   // chalk: height reserved for the date under the bars, px
  // chalk vertical layout (see "Round layout" below): 13 / 9 / 18 px before 2026-12-17.
  #define ROUND_SLOT_H    10   // chalk: px per slot (bars 120 tall)
  #define ROUND_BAR_TOP   17   // chalk: y of the 12/60 line
  #define ROUND_DATE_DY    5   // chalk: date text box top, px below the 00 line (before DATE_Y_ADJ); puts the date
                               // ink 2x (10 px) below the 00 labels (9 before 2026-12-23: 14 px)
  #if defined(PBL_PLATFORM_FLINT)
    // flint: Leco 20 date. Layout locked on 2026-10-11.
    #define DATE_FONT_KEY FONT_KEY_LECO_20_BOLD_NUMBERS
    #define DATE_Y_ADJ     0
  #elif defined(PBL_ROUND)
    // chalk: Gothic 18 Bold date. The +3 is an estimate (Gothic glyphs sit
    // about 3 px higher in their box than Leco's); Sterling found chalk
    // "about right" on 2026-10-11.
    #define DATE_FONT_KEY FONT_KEY_GOTHIC_18_BOLD
    #define DATE_Y_ADJ     3
  #else
    // aplite / basalt / diorite: Gothic 24 Bold date, moved up 4 px in steps
    // Sterling asked for (v2.21 -1, v2.22 -3, v2.23 -4).
    #define DATE_FONT_KEY FONT_KEY_GOTHIC_24_BOLD
    #define DATE_Y_ADJ    -4
  #endif
#endif

// Round layout (chalk, gabbro)
// Vertical: hand-set per watch (ROUND_SLOT_H, ROUND_BAR_TOP, ROUND_DATE_DY above). Measured on the ink at the
// screen's centre line, above the 12/60 labels / from the 00 labels to the date / below the date: chalk 13 / 10 / 17,
// gabbro 28 / 14 / 33. The date gap is 2x on round screens and x on rect ones (Sterling, 2026-12-23), since the
// circle already gives round screens room above and below. The widest dates ("MON MAY 01" on chalk, "WED MAR 02"
// and "WED MAR 28" on gabbro) clear the curved edge by about 6 px at their bottom corners.
// Horizontal, in a spacing unit x (ROUND_X): 5 px on chalk, as on the 144 px rect screens; 7 on gabbro, as on the
// Time 2, so Round 2 and the Time 2 with "Digits in the center" match span for span (Sterling, 2026-12-23).
//   ROUND_NUB   x   each line's nub from the bar toward its digits
//   ROUND_IN    x   between that nub and the digits
//   ROUND_MID   2x  between the hour and minute digit columns
//   ROUND_STUB      chalk: the top line's outer tick (rim to bar), which sets the bar's outer edge; 0, so the bar's
//                   top outer corner meets the rim inset (bars 24 px)
//   ROUND_BAR       gabbro: a fixed 44 px bar, the Time 2's width; it leaves the top line an outer tick of 5 px
#if defined(PBL_PLATFORM_GABBRO)
#define ROUND_X     7
#define ROUND_BAR   44
#else
#define ROUND_X     5
#define ROUND_STUB  0
#endif
#define ROUND_IN    ROUND_X
#define ROUND_NUB   ROUND_X
#define ROUND_MID   (2 * ROUND_X)

#if defined(PBL_ROUND)
// Integer square root (Newton's method), for the circle chord at a given y.
// Only round screens need it; guarded so rect builds do not warn about an
// unused function.
static int prv_isqrt(int n) {
  if (n <= 0) return 0;
  int x = n, y = (x + 1) / 2;
  while (y < x) { x = y; y = (x + n / x) / 2; }
  return x;
}
#endif

// ------------------------------------------------------------
// Settings
// ------------------------------------------------------------
// Saved with persist_write_data() under SETTINGS_KEY and filled from the phone's AppMessage (see
// inbox_received). Field order and size are part of the saved data: reordering or removing a field means a new
// SETTINGS_KEY. A field may be added at the END without one: persist_read_data() copies only the bytes that were
// saved, so an older record fills the fields it has and the new one keeps its default (prv_load_settings() must
// then also accept the older size).
typedef struct {
  GColor Background;
  GColor Date;
  GColor HourDigit,  MinuteDigit;
  GColor HourLine,   MinuteLine;    // graduation lines and their nubs
  GColor HourLit,    MinuteLit;     // filled part of each bar
  GColor HourDim,    MinuteDim;     // unfilled part, with "Show unfilled bars" on
  GColor HourTip,    MinuteTip;     // top of each fill, with "Show tips" on
  bool   InvertBW;                  // black and white watches: black on white instead of white on black
  bool   ShowTrack;                 // "Show unfilled bars" (dim colors, or a dotted gray on black and white)
  bool   ShowTips;                  // "Show tips", color watches: the latest hour and minute in the tip colors
  bool   CutLines;                  // "Cut lines into filled bars", color watches: lines inside a fill take the
                                    // background color (the classic look) or keep their own; black and white
                                    // watches always cut
  bool   BtBuzz;                    // "Buzz on Bluetooth loss": a double buzz when the phone disconnects
  bool   DigitsCenter;              // "Digits in the center", rect watches (see prv_geo_rect)
} BarSettings;

static BarSettings s_settings;

// First-run settings; they must match DEFAULTS and trackTipsDefault() in src/pkjs/config.js. The colors are the
// Fire & Ice preset (red-orange hours against cyan minutes, digits, lines and tips a shade lighter than their bars),
// the default since 2026-12-09; Classic (all white on black, the 2013 look) is still a preset. Black and white
// watches ignore all twelve colors (see prv_pal()).
// "Show unfilled bars" and "Show tips" go together: the tip reads as the top of the bar only against the unfilled
// part, and the unfilled part reads best with the tip marking the fill. Both start on for the Time 2 (emery) and
// Round 2 (gabbro), whose big screens have room for them, and off elsewhere, the plain 2013 look (Sterling,
// 2026-12-23). Store images and previews show both on everywhere.
#if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  #define TRACK_TIPS_DEFAULT true
#else
  #define TRACK_TIPS_DEFAULT false
#endif

static void prv_default_settings(void) {
  s_settings.Background  = GColorBlack;
  s_settings.Date        = GColorWhite;
  s_settings.HourDigit   = GColorRajah;          // #ffaa55, a shade lighter than the hour bar
  s_settings.MinuteDigit = GColorCeleste;        // #aaffff, a shade lighter than the minute bar
  s_settings.HourLine    = GColorRajah;          // #ffaa55, lines match the digits, not the bars
  s_settings.MinuteLine  = GColorCeleste;        // #aaffff
  s_settings.HourLit     = GColorOrange;
  s_settings.MinuteLit   = GColorCyan;
  s_settings.HourDim     = GColorBulgarianRose;  // #550000
  s_settings.MinuteDim   = GColorMidnightGreen;  // #005555
  s_settings.HourTip     = GColorRajah;          // tips take the digits' shade of each bar
  s_settings.MinuteTip   = GColorCeleste;
  s_settings.InvertBW    = false;
  s_settings.ShowTrack   = TRACK_TIPS_DEFAULT;   // on for the Time 2 and Round 2 only (see above)
  s_settings.ShowTips    = TRACK_TIPS_DEFAULT;   // paired with ShowTrack
  s_settings.CutLines    = true;                 // the classic look
  s_settings.BtBuzz      = true;
  s_settings.DigitsCenter = false;               // digits at the sides, as in 2013
}

static void prv_save_settings(void) {
  persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// Defaults first, then whatever was saved. A record of any other size is not one this face wrote (a damaged or
// foreign record), so it is ignored and the defaults stay, rather than being read as colors that might draw the
// face black on black. Records under the retired key are deleted (the phone resends its saved settings at start).
static void prv_load_settings(void) {
  prv_default_settings();
  if (persist_exists(SETTINGS_KEY_OLD)) persist_delete(SETTINGS_KEY_OLD);
  if (persist_exists(SETTINGS_KEY) && persist_get_size(SETTINGS_KEY) == (int)sizeof(s_settings)) {
    persist_read_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
  }
}

// Colors resolved for one frame, so the draw code never needs to know whether
// it is on a color or a black-and-white watch.
typedef struct {
  GColor bg, date, hdig, mdig, hline, mline, hlit, mlit, hdim, mdim, htip, mtip;
  GColor hcut, mcut;   // color of the lines inside each filled bar (see CutLines)
} Pal;

// Fills an unfilled track. On color screens it is a plain fill. On black-and-white screens the firmware draws any
// gray as a checkerboard (every other pixel), which read too bright on the wrist for an empty bar (Sterling,
// 2026-12-22: "can unfilled bar be a bit darker?"). So there the gray goes on every other row only, starting on an
// even row so every row drawn has the same phase: a grid of single dots, one pixel in four, with the background
// between them. On black that is a quarter white, on white a quarter black.
static void prv_fill_track(GContext *ctx, GRect r, GColor dim) {
  graphics_context_set_fill_color(ctx, dim);
#if defined(PBL_BW)
  for (int y = r.origin.y + (r.origin.y & 1); y < r.origin.y + r.size.h; y += 2) {
    graphics_fill_rect(ctx, GRect(r.origin.x, y, r.size.w, 1), 0, GCornerNone);
  }
#else
  graphics_fill_rect(ctx, r, 0, GCornerNone);
#endif
}

static Pal prv_pal(void) {
  Pal p;
#if defined(PBL_BW)
  // aplite, diorite, flint: two colors only. Invert swaps them; the optional
  // track uses a gray, drawn as a sparse dot grid (see prv_fill_track).
  GColor bg  = s_settings.InvertBW ? GColorWhite : GColorBlack;
  GColor fg  = s_settings.InvertBW ? GColorBlack : GColorWhite;
  GColor dim = s_settings.ShowTrack ? (s_settings.InvertBW ? GColorLightGray : GColorDarkGray) : bg;
  p.bg = bg;
  p.date = p.hdig = p.mdig = p.hline = p.mline = p.hlit = p.mlit = fg;
  p.hdim = p.mdim = dim;
  p.htip = p.hlit;  p.mtip = p.mlit;  // no tip on two-color screens: it would match the fill
  // Lines always cut into the fill here: lines and fill share the one foreground color, so uncut
  // lines would vanish into the fill. (The page hides the CutLines toggle on these watches.)
  p.hcut = p.mcut = bg;
#else
  // basalt, chalk, emery, gabbro: every element takes its own setting.
  p.bg    = s_settings.Background;
  p.date  = s_settings.Date;
  p.hdig  = s_settings.HourDigit;   p.mdig  = s_settings.MinuteDigit;
  p.hline = s_settings.HourLine;    p.mline = s_settings.MinuteLine;
  p.hlit  = s_settings.HourLit;     p.mlit  = s_settings.MinuteLit;
  // "Show unfilled bars": the unfilled track in its dim colors; off, unfilled = background (classic).
  if (s_settings.ShowTrack) { p.hdim = s_settings.HourDim;  p.mdim = s_settings.MinuteDim; }
  else                      { p.hdim = p.mdim = p.bg; }
  // "Show tips": the top slot of each fill in its tip colors; off, tip = fill, so none is drawn (classic).
  if (s_settings.ShowTips)  { p.htip = s_settings.HourTip;  p.mtip = s_settings.MinuteTip; }
  else                      { p.htip = p.hlit;  p.mtip = p.mlit; }
  // Cut lines (the classic look) take the background color inside the fill; uncut ones keep their
  // own line color, so each line reads as one color from end to end. A line color that matches its
  // fill then simply disappears inside the fill, which is what that combination asks for.
  p.hcut = s_settings.CutLines ? p.bg : p.hline;
  p.mcut = s_settings.CutLines ? p.bg : p.mline;
#endif
  return p;
}

// Draws the tip: the top of a fill, from the fill's top edge down to where the
// fill stood one step ago (one hour ago on the hour bar, one minute ago on the
// minute bar). x and w are the bar's column, fill_top the top of the fill,
// prev_top where it stood one step ago. Nothing to draw when the tip matches
// the fill (classic look) or the fill is empty.
static void prv_draw_tip(GContext *ctx, GColor tip, GColor lit, int x, int w,
                         int fill_top, int prev_top) {
  if (gcolor_equal(tip, lit) || prev_top - fill_top <= 1) return;
  graphics_context_set_fill_color(ctx, tip);
  // Rows strictly below fill_top, for the same reason as prv_fill_bar() below.
  graphics_fill_rect(ctx, GRect(x, fill_top + 1, w, prev_top - fill_top - 1), 0, GCornerNone);
}

// Fills one bar from its fill's top edge down to the 00 line, covering neither of those two rows.
// Whenever the fill has just reached a graduation (on the hour for the hour bar, every five minutes
// for the minute bar), fill_top is that graduation's own row, and the line should still run across
// the bar in its line color, just as the 00 line still shows below the fill. So the fill takes only
// the rows between them: fill_top + 1 to bar_bot - 1. Until 2026-12-09 the fill started on fill_top
// itself and hid the line it had reached, so a finished hour looked a pixel taller than its slot,
// spilling past its line at the top (Sterling, from his emery and gabbro screenshots).
static void prv_fill_bar(GContext *ctx, GColor col, int x, int w, int fill_top, int bar_bot) {
  if (bar_bot - fill_top <= 1) return;   // nothing between the two rows yet
  graphics_context_set_fill_color(ctx, col);
  graphics_fill_rect(ctx, GRect(x, fill_top + 1, w, bar_bot - fill_top - 1), 0, GCornerNone);
}

// Where the fill stood one step ago, as a y. Hours: the previous hour's fill
// (exact in 24h mode too, where an hour is half a slot). Minutes: the previous
// minute's fill, computed the same way as the fill itself, so the tip is just
// the latest minute's sliver. (Until 2026-12-09 the minute tip ran down to the
// last 5-minute line, so at :28 it covered three minutes; Sterling caught it.)
static int prv_hour_prev_top(int bar_bot, int bar_h, int slot_h, int dh, bool show24) {
  if (dh <= 0) return bar_bot;
  return bar_bot - (show24 ? (bar_h * (dh - 1) / 24) : (slot_h * (dh - 1)));
}
static int prv_minute_prev_top(int bar_bot, int slot_h, int minute) {
  if (minute <= 0) return bar_bot;
  return bar_bot - (slot_h * (minute - 1)) / 5;
}

static Window  *s_window;
static Layer   *s_canvas_layer;   // one full-screen layer; everything is drawn in draw_layer()
static GFont    s_font_label;     // graduation digits
static GFont    s_font_date;
static int      s_hour   = 0;     // 0-23, from the last minute tick
static int      s_minute = 0;     // 0-59
static char     s_date_buf[16];   // "WED DEC 16" is 10 characters plus the terminator

// ============================================================
// LAUNCH ANIMATION
// ============================================================
// When the face opens it builds itself instead of popping in (designed with Sterling on 2026-12-07 and
// 2026-12-08: "build from the bottom"). The fresh intro's first frame is empty (it showed only the date until
// 2026-12-29); then the date slides up and the graduations climb
// from the 00 line to the top, each line and its label appearing as the climb passes it, with the unfilled
// track ("Show unfilled bars") rising behind them. Partway up, the fills start rising from the bottom to the
// time; each tip ("Show tips") rides the top of its fill all the way up. The top border closes the frame
// when the climb reaches it.
//
// The motions eased out until 2026-12-31 and move at a flat speed now. The fill starts before the climb ends, so the two
// read as one movement. Everything has landed LAUNCH_T_FILL_AT + LAUNCH_T_FILL ms after the face opens.
// Sterling, 2026-12-28, after mockups of Bar Graph and Radium each way: "Both staggered", then "make each even
// longer and overlap less… maybe something like .75 sec each with .25 sec overlap": the climb 0-0.75 s and the
// fills 0.5-1.25 s (until then 0-0.5 s and 0.3-1.1 s). Radium's launch uses the same timing after its hold.
//
// Sterling, 2026-12-29, after slow-motion video on the watch: the time seemed to slide in from the left at the start,
// and if that was ours, "probably better to slide from the bottom before growing the bars". The slide was the
// watch's own: when a watchface opens, the system moves the face's first frames in sideways (a shutter on rect
// watches, a port hole on round ones), about 0.2 s. So the launch then opened on an empty screen for 0.2 s (LAUNCH_T_HOLD, until 2026-12-31),
// while that plays, then the date slides up from below the bottom edge, and the climb starts just before it lands.
// Everything else keeps its timing, moved later by the hold and the date's slide.
//
// Sterling, 2026-12-31, with Radium (see its notes): no guessed hold, a flat speed, and two intros by how the face was
// opened. The watch holds the face's first frame while its opening animation plays and tells the app when the face
// has landed (did_focus); the launch's clock starts there (prv_launch_go). The launch reason, known before the first
// frame, picks the intro: picked in the watchface list or opened from the phone (no opening animation), the fresh
// intro from black: the date slides up (0-0.3 s), the graduations climb (0.2-0.8 s), the fills rise (0.6-1.2 s),
// 1.2 s in all. Every other way in (back from the menu, Timeline or an app, a timeout; also start-up), the date,
// graduations and unfilled track are drawn in the first frame so they ride in with the watch's animation, then only
// the fills rise (0-0.6 s). Each motion moves at a flat speed. His words: "Full two cycle animation for fresh
// launches, lit only for menu resumes", "Flat", then "can we try .6 sec for each lap, keeping the .2 sec overlap",
// and "bar graph gets the same split treatment".
//
// Like Radium's launch, it runs on a timer that redraws every LAUNCH_FRAME_MS, and each frame is placed by
// the real time since launch, not by a frame count, so a slow draw drops a frame instead of stretching it.
#define LAUNCH_FRAME_MS    33     // ~30 frames a second
// Times in ms from when the face has landed. Fresh intro: date, climb, fills; coming back: the fills alone.
#define LAUNCH_T_DATE      300    // fresh: the date slides up into place
#define LAUNCH_T_SCALE_AT  200    // fresh: the graduations start to climb (overlapping the date's last 0.1 s)
#define LAUNCH_T_SCALE     600    // fresh: the graduations climb to the top
#define LAUNCH_T_FILL_AT_FRESH (LAUNCH_T_SCALE_AT + 400)   // fresh: the fills start rising (0.2 s overlap)
#define LAUNCH_T_FILL      600    // the fills rise to the time (on every launch)
#define LAUNCH_T_FILL_AT   (s_launch_preload ? 0 : LAUNCH_T_FILL_AT_FRESH)
#define LAUNCH_T_TOTAL     (LAUNCH_T_FILL_AT + LAUNCH_T_FILL)   // 1.2 s fresh, 0.6 s coming back
#define LAUNCH_LAND_SAFETY_MS 1500   // start anyway if the "landed" signal hasn't come by then

// What one frame of the launch shows, each as progress in 0..1000. All are 1000 when no launch is running.
typedef struct {
  int date;    // how far the date has slid up from below the screen into its place (0: not on screen yet)
  int scale;   // how far up the bars the graduations, labels and unfilled track have climbed
  int fill;    // how much of its height each fill has risen
} LaunchFrame;

static bool      s_launch_on    = false;   // a launch is running
static int       s_launch_ms    = 0;       // ms since launch, as of the last frame
static time_t    s_launch_sec0  = 0;       // when the launch started (seconds and ms)
static uint16_t  s_launch_ms0   = 0;
static AppTimer *s_launch_timer = NULL;
static bool      s_launch_preload = false;   // this launch starts with the date, scale and track drawn
static bool      s_launch_wait  = false;   // first frame shown, waiting for the face to land
static AppTimer *s_land_safety  = NULL;    // starts the launch anyway if the landed signal never comes

// Flat speed: progress is simply the share of the time gone, clamped to 0..1000 (Sterling, 2026-12-31: "Flat").
// Until then the launch eased out (quadratic since 2026-12-28, cubic before), which moved fastest at the very start.
static int prv_launch_linear(int x) {
  if (x <= 0) return 0;
  if (x >= 1000) return 1000;
  return x;
}

// Progress of a motion that starts at t0 ms and lasts len ms, at a flat speed, at the current launch time.
static int prv_launch_progress(int t0, int len) {
  return prv_launch_linear((s_launch_ms - t0) * 1000 / len);
}

static void prv_launch_frame(LaunchFrame *lf) {
  lf->date = lf->scale = lf->fill = 1000;    // the finished face
  if (!s_launch_on) return;
  if (!s_launch_preload) {                   // fresh: the date and the graduations come in first
    lf->date  = prv_launch_progress(0, LAUNCH_T_DATE);
    lf->scale = prv_launch_progress(LAUNCH_T_SCALE_AT, LAUNCH_T_SCALE);
  }
  lf->fill  = prv_launch_progress(LAUNCH_T_FILL_AT, LAUNCH_T_FILL);
}

// The tip of a fill that is still rising: the same height as the finished tip (real_prev_top - real_fill_top),
// riding the top of the rising fill, and never below the 00 line. Returns where its bottom edge sits, for
// prv_draw_tip(). With the launch over, it's simply real_prev_top.
static int prv_launch_tip_bottom(int fill_top, int real_fill_top, int real_prev_top, int bar_bot) {
  int b = fill_top + (real_prev_top - real_fill_top);
  return b > bar_bot ? bar_bot : b;
}

// ============================================================
// LAYOUT AND DRAWING
// ============================================================
// Each screen shape works out where everything sits (prv_geo_rect() or prv_geo_round()), and one routine,
// prv_draw_face(), draws the face from that for every watch. The only drawing that differs by shape is the
// graduation line itself (prv_draw_line()): on round screens it runs out to the circle edge.

// Where everything sits on screen, in px.
typedef struct {
  int hx, mx, bw;          // left edges of the hour and minute bars, and their width
  int bar_top, bar_bot;    // y of the 12/60 line and of the 00 line
  int slot_h;              // height of one slot (an hour, or five minutes)
  int label_step;          // 1 labels every line; 2 every other line (Quick View, where the slots are short)
  int hour_ink_r;          // x where the hour digits' ink ends (they are right-aligned to it)
  int min_ink_l;           // x where the minute digits' ink starts (left-aligned)
  GRect date_box;          // the date's text box; off screen while Quick View covers it
  int h;                   // screen height (the launch slides the date up from this bottom edge)
  int nub;                 // each line's nub: rect, away from the bar on the digits' side; round and centered
                           // digits, from the bar toward the digits
#if defined(PBL_ROUND)
  int cx, cy, r;           // the circle the lines run out to
#else
  int w;                   // screen width ("Digits in the center" runs the lines to the screen edges)
  bool center;             // "Digits in the center"
#endif
} Geo;

// While Quick View (the timeline peek) covers the bottom of the screen, the bars squish into the space above it
// rather than be hidden. Their top stays where it is at full screen, and the 12 slots shrink to the largest whole
// size that leaves at least x (the layout's spacing unit) between the 00 labels' ink and the peek, as TallBoy leaves
// one unit under its digits (Sterling, 2026-12-23: "ideally the top stays still and the bottom moves to compress to
// meet it", then "Yes, 1x"). Whole-pixel slots put the leftover in that gap: 10 px on the 144 px screens and the
// Time 2, 15 px on Round 2. The date sits where the peek is, so it is not drawn, and the labels thin to every other
// line. The fills still move a slot per hour and per five minutes, so the time reads the same.
// ub_h is the unobstructed height (the top of the peek); it equals h when there is no peek.
static bool prv_quick_view(Geo *g, int h, int ub_h, int x) {
  if (ub_h >= h - 6) return false;   // a few pixels of slack, so a 1 px change never triggers it
  g->slot_h = (ub_h - x - LABEL_INK_B - g->bar_top) / 12;
  if (g->slot_h < 2) g->slot_h = 2;
  g->bar_bot = g->bar_top + g->slot_h * 12;
  g->date_box.origin.y = h + 100;    // below the screen, so the date is clipped away
  g->label_step = 2;
  return true;
}

#if !defined(PBL_ROUND)
// ------------------------------------------------------------
// Rect: aplite, basalt, diorite, flint (144x168) and emery (200x228)
// ------------------------------------------------------------
// Normal layout (see the header): margin u | number n | space x | nub 2x | BAR | centre 2x | BAR | nub 2x | space x
// | number n | margin u. Bars take what is left: 29 px on 144 px screens, 44 on the Time 2.
// "Digits in the center" (Sterling, 2026-12-23): the round layout's arrangement with the same bar width:
// edge | line u+x | BAR | nub x | space x | number n | gap 2x | number n | space x | nub x | BAR | line u+x | edge.
// The inner nub is x, not the normal 2x, to match Round 2 ("2x nub on standard becomes 1x nub on centered, and the
// extra space is added to the outer margin").
static Geo prv_geo_rect(int w, int h, int ub_h) {
  Geo g;
  g.h = h;
  int u = UNIT_PX, n = NUM_PX, x = SPACE_PX;
  int fixed = 2 * u + 2 * n + 8 * x;      // margins, numbers, spaces (x), nubs (2x) and the centre gap (2x)
  g.bw  = (w - fixed) / 2;
  int center = 2 * x + (w - fixed - 2 * g.bw);   // an odd leftover pixel goes to the centre gap
  g.w = w;
  g.center = s_settings.DigitsCenter;
  if (g.center) {
    g.nub = x;
    g.hx  = u + x;
    g.mx  = w - u - x - g.bw;
    g.hour_ink_r = g.hx + g.bw + 2 * x + n;   // bar, nub x, space x, number
    g.min_ink_l  = g.mx - 2 * x - n;
  } else {
    g.nub = 2 * x;
    g.hx  = u + n + 3 * x;                    // margin, number, space, nub
    g.mx  = g.hx + g.bw + center;
    g.hour_ink_r = u + n;
    g.min_ink_l  = g.mx + g.bw + 3 * x;       // past the nub and the space
  }

#if defined(PBL_PLATFORM_EMERY)
  // emery: hand-set for the bigger fonts.
  g.bar_bot = EMERY_BAR_BOT;
  g.slot_h  = EMERY_SLOT_H;
  int date_y = EMERY_DATE_Y;
#else
  // 144x168: the reference values (the scale factor is 1 on these screens).
  g.bar_bot = (V1_BAR_BOT * h) / 168;
  g.slot_h  = (V1_SLOT_H  * h) / 168;
  int date_y = (V1_DATE_Y  * h) / 168;
#endif
  g.bar_top = g.bar_bot - g.slot_h * 12;
  // The date box is taller than the space left on purpose: Gothic 24 needs about 28 px of line height.
  g.date_box = GRect(0, date_y + DATE_Y_ADJ, w, 40);
  g.label_step = 1;
  prv_quick_view(&g, h, ub_h, x);
  return g;
}

// One graduation line: across each bar and out along its nub. Normal layout: the nub points away from the other
// bar, toward its digits. "Digits in the center": the line runs from the screen edge across the bar and on to the
// nub by the digits in the middle.
static void prv_draw_line(GContext *ctx, const Geo *g, int ty, GColor hcol, GColor mcol) {
  graphics_context_set_stroke_color(ctx, hcol);
  if (g->center) graphics_draw_line(ctx, GPoint(0, ty), GPoint(g->hx + g->bw + g->nub - 1, ty));
  else           graphics_draw_line(ctx, GPoint(g->hx - g->nub, ty), GPoint(g->hx + g->bw - 1, ty));
  graphics_context_set_stroke_color(ctx, mcol);
  if (g->center) graphics_draw_line(ctx, GPoint(g->mx - g->nub, ty), GPoint(g->w - 1, ty));
  else           graphics_draw_line(ctx, GPoint(g->mx, ty), GPoint(g->mx + g->bw + g->nub - 1, ty));
}

#else
// ------------------------------------------------------------
// Round: chalk (180x180) and gabbro (260x260)
// ------------------------------------------------------------
// The digits sit in a centre column between the bars (chosen 2026-10-11 over a ring of labels at the rim), and
// each line runs out to the circle edge. Centre column: BAR | nub x | x | number n | 2x | number n | x | nub x |
// BAR (ROUND_NUB, ROUND_IN, ROUND_MID). Round 2's bars are a fixed 44 px (ROUND_BAR); on the Time Round the top
// line's outer tick (ROUND_STUB) sets the bar's outer edge. Vertical: hand-set (see "Round layout" at the top).
static Geo prv_geo_round(int w, int h, int ub_h) {
  Geo g;
  g.h = h;
  int n = NUM_PX;
  g.cx = w / 2;  g.cy = h / 2;  g.r = w / 2;
  g.slot_h  = ROUND_SLOT_H;
  g.bar_top = ROUND_BAR_TOP;
  g.bar_bot = g.bar_top + g.slot_h * 12;
  g.date_box = GRect(0, g.bar_bot + ROUND_DATE_DY + DATE_Y_ADJ, w, ROUND_DATE_BOX);
  g.label_step = 1;
  g.nub = ROUND_NUB;

  int half_mid = ROUND_MID / 2;
  int inner = g.cx - half_mid - n - ROUND_IN - ROUND_NUB;   // inner edge of the hour bar
#if defined(ROUND_BAR)
  g.bw = ROUND_BAR;                                         // gabbro: a fixed width, growing outward
  g.hx = inner - g.bw;
#else
  // chalk: the bar's outer edge sits ROUND_STUB in from the circle (inset 2 px, as in prv_draw_line) at the top line.
  int dy = g.bar_top - g.cy;
  int rim_l = g.cx - prv_isqrt(g.r * g.r - dy * dy) + 2;
  g.hx = rim_l + ROUND_STUB;
  g.bw = inner - g.hx;
#endif
  g.mx = g.cx + half_mid + n + ROUND_IN + ROUND_NUB;
  g.hour_ink_r = g.cx - half_mid;
  g.min_ink_l  = g.cx + half_mid;
  // Quick View keeps the bar top, so the bar widths (set at the top line) don't change either.
  prv_quick_view(&g, h, ub_h, ROUND_X);
  return g;
}

// One graduation line: across each bar, out to the circle edge (inset 2 px from the rim) and in along the nub toward
// the digits. Nothing is drawn in the centre column, where the digits are.
static void prv_draw_line(GContext *ctx, const Geo *g, int ty, GColor hcol, GColor mcol) {
  int dy = ty - g->cy;
  int chord = (dy * dy < g->r * g->r) ? prv_isqrt(g->r * g->r - dy * dy) : 0;   // half-width of the circle at ty
  int lx = g->cx - chord + 2, rx = g->cx + chord - 2;
  // The outer tick starts only where there is room for at least two pixels of it before the bar.
  int left  = (lx < g->hx - 1) ? lx : g->hx;
  int right = (rx > g->mx + g->bw) ? rx : g->mx + g->bw - 1;
  graphics_context_set_stroke_color(ctx, hcol);
  graphics_draw_line(ctx, GPoint(left, ty), GPoint(g->hx + g->bw + g->nub - 1, ty));
  graphics_context_set_stroke_color(ctx, mcol);
  graphics_draw_line(ctx, GPoint(g->mx - g->nub, ty), GPoint(right, ty));
}
#endif

// ------------------------------------------------------------
// The face, for every watch
// ------------------------------------------------------------
// Draw order makes the look: unfilled track, graduation lines, fills and tips, the lines inside each fill (cut or
// kept, see CutLines), digits, date.
static void prv_draw_face(GContext *ctx, const Pal *pal, const Geo *g) {
  bool show24 = clock_is_24h_style();   // the watch's own 12/24h setting, like every face (Sterling, 2026-12-09)
  int bar_h = g->slot_h * 12, bar_bot = g->bar_bot;

  // Fill heights. 12h: one slot per hour, and 12 o'clock (noon and midnight) is a full bar, not an empty one.
  // 24h: the bar spans 24 hours, so midnight is empty. Minutes: one slot per five minutes, a pixel or two a minute.
  int dh    = show24 ? s_hour : (s_hour % 12 == 0 ? 12 : s_hour % 12);
  int hfill = show24 ? (bar_h * dh / 24) : (g->slot_h * dh);
  int mfill = (g->slot_h * s_minute) / 5;

  // Launch (see "LAUNCH ANIMATION"): the graduations show from grad_top down, and the fills rise to the time. Both
  // are the finished face once the launch is over.
  LaunchFrame lf;
  prv_launch_frame(&lf);
  int grad_top = bar_bot - bar_h * lf.scale / 1000;   // lines, labels and track show from here down
  bool grads   = lf.scale > 0;                         // nothing but the date until the climb starts
  int h_tip_bot = prv_launch_tip_bottom(bar_bot - hfill * lf.fill / 1000, bar_bot - hfill,
                                        prv_hour_prev_top(bar_bot, bar_h, g->slot_h, dh, show24), bar_bot);
  int m_tip_bot = prv_launch_tip_bottom(bar_bot - mfill * lf.fill / 1000, bar_bot - mfill,
                                        prv_minute_prev_top(bar_bot, g->slot_h, s_minute), bar_bot);
  hfill = hfill * lf.fill / 1000;
  mfill = mfill * lf.fill / 1000;
  int h_fill_top = bar_bot - hfill;   // bar_bot when the fill is empty
  int m_fill_top = bar_bot - mfill;

  // 1. Unfilled track, only where it differs from the background. It rises with the graduations in the launch.
  if (grads && !gcolor_equal(pal->hdim, pal->bg)) {
    prv_fill_track(ctx, GRect(g->hx, grad_top, g->bw, bar_bot - grad_top), pal->hdim);
  }
  if (grads && !gcolor_equal(pal->mdim, pal->bg)) {
    prv_fill_track(ctx, GRect(g->mx, grad_top, g->bw, bar_bot - grad_top), pal->mdim);
  }

  // 2. Graduation lines, 00 to 12/60, each once the launch's climb has reached it.
  graphics_context_set_stroke_width(ctx, 1);
  for (int i = 0; i <= 12; i++) {
    int ty = bar_bot - g->slot_h * i;
    if (grads && ty >= grad_top) prv_draw_line(ctx, g, ty, pal->hline, pal->mline);
  }

  // 3. Fills, then tips ("Show tips"), before the cuts so the line under a tip still shows. In the launch each
  // tip rides the top of its rising fill (see prv_launch_tip_bottom).
  prv_fill_bar(ctx, pal->hlit, g->hx, g->bw, h_fill_top, bar_bot);
  prv_fill_bar(ctx, pal->mlit, g->mx, g->bw, m_fill_top, bar_bot);
  prv_draw_tip(ctx, pal->htip, pal->hlit, g->hx, g->bw, h_fill_top, h_tip_bot);
  prv_draw_tip(ctx, pal->mtip, pal->mlit, g->mx, g->bw, m_fill_top, m_tip_bot);

  // 4. The lines strictly inside each fill, redrawn in pal->hcut / pal->mcut: the background color (cut, the
  // classic look) or the line's own color (CutLines off), so the fill never hides them. A line the fill has only
  // just reached (ty == fill_top) is not inside it yet: >= there would cut one slot early.
  for (int i = 1; i < 12; i++) {
    int ty = bar_bot - g->slot_h * i;
    if (ty > h_fill_top) {
      graphics_context_set_fill_color(ctx, pal->hcut);
      graphics_fill_rect(ctx, GRect(g->hx, ty, g->bw, 1), 0, GCornerNone);
    }
    if (ty > m_fill_top) {
      graphics_context_set_fill_color(ctx, pal->mcut);
      graphics_fill_rect(ctx, GRect(g->mx, ty, g->bw, 1), 0, GCornerNone);
    }
  }
  // 24h: a cut halfway up each slot too, so each of the 24 hours shows as its own block.
  if (show24) {
    graphics_context_set_fill_color(ctx, pal->hcut);
    for (int i = 0; i < 12; i++) {
      int ty = bar_bot - g->slot_h * i - g->slot_h / 2;
      if (ty > h_fill_top) graphics_fill_rect(ctx, GRect(g->hx, ty, g->bw, 1), 0, GCornerNone);
    }
  }

  // 5. Digits, zero-padded and centred on their lines (the box is centred on the line and lifted LABEL_DY). The
  // boxes are placed by the digits' ink (LABEL_INK_L, LABEL_INK_R), so every space is measured to the ink. In 24h
  // mode the hour bar is labelled every second hour (00 to 24). Each label shows once the climb reaches its line.
  char buf[12];   // two digits; sized for any int so the compiler can't flag a truncation
  int lh = LABEL_LH, box_w = NUM_PX + 4;   // 4 px of slack so a slightly wider glyph is not clipped
  int hour_max = show24 ? 24 : 12, hour_step = (show24 ? 2 : 1) * g->label_step;
  graphics_context_set_text_color(ctx, pal->hdig);
  for (int i = 0; i <= hour_max; i += hour_step) {
    int ty = bar_bot - (show24 ? (bar_h * i / 24) : (g->slot_h * i));
    if (!grads || ty < grad_top - 1) continue;
    snprintf(buf, sizeof(buf), "%02d", i);
    graphics_draw_text(ctx, buf, s_font_label,
                       GRect(g->hour_ink_r + LABEL_INK_R - box_w, ty - lh / 2 - LABEL_DY, box_w, lh),
                       GTextOverflowModeWordWrap, GTextAlignmentRight, NULL);
  }
  graphics_context_set_text_color(ctx, pal->mdig);
  for (int i = 0; i <= 12; i += g->label_step) {
    int ty = bar_bot - g->slot_h * i;
    if (!grads || ty < grad_top - 1) continue;
    snprintf(buf, sizeof(buf), "%02d", i * 5);
    graphics_draw_text(ctx, buf, s_font_label,
                       GRect(g->min_ink_l - LABEL_INK_L, ty - lh / 2 - LABEL_DY, box_w, lh),
                       GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
  }

  // 6. Date. In the launch it slides up from just below the screen's bottom edge (h) to its place; before its slide
  //    starts (lf.date 0) it's left out, so the screen is empty while the watch's own opening slide plays.
  if (lf.date > 0) {
    GRect db = g->date_box;
    int below = g->h - db.origin.y;                          // distance from the bottom edge to the date's place
    db.origin.y += below * (1000 - lf.date) / 1000;          // under 2^31: a few hundred px times 1000
    graphics_context_set_text_color(ctx, pal->date);
    graphics_draw_text(ctx, s_date_buf, s_font_date, db,
                       GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
  }
}

// ============================================================
// MAIN DRAW CALLBACK
// ============================================================
// Clears to the background color, works out the layout for this screen shape, and draws the face.
static void draw_layer(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  int ub_h = layer_get_unobstructed_bounds(layer).size.h;
  Pal pal = prv_pal();
  graphics_context_set_fill_color(ctx, pal.bg);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);
#if defined(PBL_ROUND)
  Geo g = prv_geo_round(bounds.size.w, bounds.size.h, ub_h);
#else
  Geo g = prv_geo_rect(bounds.size.w, bounds.size.h, ub_h);
#endif
  prv_draw_face(ctx, &pal, &g);
}

// Day and month names for the date. Always all caps, as on TallBoy and Radium 2
// (Leco draws lower-case letters at full height, so mixed case looked odd).
static const char *s_day_abbr[]   = {"SUN","MON","TUE","WED","THU","FRI","SAT"};
static const char *s_month_abbr[] = {"JAN","FEB","MAR","APR","MAY","JUN",
                                     "JUL","AUG","SEP","OCT","NOV","DEC"};

// Once a minute: store the time, rebuild the date string, redraw.
// The date reads "WED DEC 16": all caps, no comma, two-digit day ("FRI MAR 06"),
// the short day & date form shared by all the faces (Sterling, 2026-12-17).
// Built from the tables above rather than strftime, so it never depends on locale.
static void tick_handler(struct tm *t, TimeUnits u) {
  s_hour   = t->tm_hour;
  s_minute = t->tm_min;
  snprintf(s_date_buf, sizeof(s_date_buf), "%s %s %02d",
           s_day_abbr[t->tm_wday], s_month_abbr[t->tm_mon], t->tm_mday);
#if DEBUG_FIXED_DATE && defined(PBL_PLATFORM_CHALK)
  snprintf(s_date_buf, sizeof(s_date_buf), "MON MAY 01");
#elif DEBUG_FIXED_DATE
  snprintf(s_date_buf, sizeof(s_date_buf), "WED MAR 28");
#endif
  layer_mark_dirty(s_canvas_layer);
}

// Colors arrive as 0xRRGGBB integers from the phone.
static void prv_read_color(DictionaryIterator *iter, uint32_t key, GColor *out) {
  Tuple *t = dict_find(iter, key);
  if (t) *out = GColorFromHEX(t->value->int32);
}

// Booleans arrive as 1 or 0 (see src/pkjs/index.js).
static void prv_read_bool(DictionaryIterator *iter, uint32_t key, bool *out) {
  Tuple *t = dict_find(iter, key);
  if (t) *out = (t->value->int32 == 1);
}

// True if two settings blocks hold the same bytes. A plain loop because the
// Pebble SDK doesn't export memcmp (it links, then fails at the last step).
static bool prv_settings_equal(const BarSettings *a, const BarSettings *b) {
  const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
  for (size_t i = 0; i < sizeof(BarSettings); i++) if (pa[i] != pb[i]) return false;
  return true;
}

// Settings from the phone. A Save sends all 18 keys, and index.js resends the
// saved set each time the face starts with the phone connected. A missing key
// leaves its current value. The message keys come from appKeys in
// appinfo.json; never renumber them. The resend at start usually carries what
// is already saved, so flash is written only when something changed (flash has
// a limited number of writes).
static void inbox_received(DictionaryIterator *iter, void *context) {
  BarSettings before;
  memcpy(&before, &s_settings, sizeof(before));   // byte copy, so the compare below sees identical padding
  prv_read_color(iter, MESSAGE_KEY_BackgroundColor,  &s_settings.Background);
  prv_read_color(iter, MESSAGE_KEY_DateColor,        &s_settings.Date);
  prv_read_color(iter, MESSAGE_KEY_HourDigitColor,   &s_settings.HourDigit);
  prv_read_color(iter, MESSAGE_KEY_MinuteDigitColor, &s_settings.MinuteDigit);
  prv_read_color(iter, MESSAGE_KEY_HourLineColor,    &s_settings.HourLine);
  prv_read_color(iter, MESSAGE_KEY_MinuteLineColor,  &s_settings.MinuteLine);
  prv_read_color(iter, MESSAGE_KEY_HourLitColor,     &s_settings.HourLit);
  prv_read_color(iter, MESSAGE_KEY_MinuteLitColor,   &s_settings.MinuteLit);
  prv_read_color(iter, MESSAGE_KEY_HourDimColor,     &s_settings.HourDim);
  prv_read_color(iter, MESSAGE_KEY_MinuteDimColor,   &s_settings.MinuteDim);
  prv_read_color(iter, MESSAGE_KEY_HourTipColor,     &s_settings.HourTip);
  prv_read_color(iter, MESSAGE_KEY_MinuteTipColor,   &s_settings.MinuteTip);
  prv_read_bool(iter,  MESSAGE_KEY_InvertBW,         &s_settings.InvertBW);
  prv_read_bool(iter,  MESSAGE_KEY_ShowTrack,        &s_settings.ShowTrack);
  prv_read_bool(iter,  MESSAGE_KEY_CutLines,         &s_settings.CutLines);
  prv_read_bool(iter,  MESSAGE_KEY_ShowTips,         &s_settings.ShowTips);
  prv_read_bool(iter,  MESSAGE_KEY_BtBuzz,           &s_settings.BtBuzz);
  prv_read_bool(iter,  MESSAGE_KEY_DigitsCenter,     &s_settings.DigitsCenter);
  if (!prv_settings_equal(&before, &s_settings)) {
    prv_save_settings();
    layer_mark_dirty(s_canvas_layer);
  }
}

// A message the watch couldn't take (inbox full, Bluetooth hiccup during the
// resend at start). Nothing to undo: the face keeps its current settings and
// the phone resends them next time the face starts. Logged so a lost settings
// message shows up in the app logs instead of vanishing.
static void inbox_dropped(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_WARNING, "Settings message dropped (reason %d)", (int)reason);
}

#if !defined(PBL_PLATFORM_APLITE)
static void prv_unobstructed_change(AnimationProgress progress, void *context) {
  layer_mark_dirty(s_canvas_layer);
}
#endif

#if !DEBUG_LAUNCH_TAP
// Advances the launch: records the time since launch, redraws, and schedules the next frame until it's over.
static void prv_launch_step(void *unused) {
  s_launch_timer = NULL;
  time_t sec;  uint16_t ms;
  time_ms(&sec, &ms);
  s_launch_ms = (int)(sec - s_launch_sec0) * 1000 + (int)ms - (int)s_launch_ms0;
  // A wall clock set back during the launch (a phone time sync) makes the elapsed time negative; the launch then
  // simply ends rather than waiting out the gap on its fast timer (round 2 review, 2026-12-13: BG2-LUM2-03).
  // So does a frame timer the system can't register.
  if (s_launch_ms < 0 || s_launch_ms >= LAUNCH_T_TOTAL) s_launch_on = false;   // the finished face from here on
  else if (!(s_launch_timer = app_timer_register(LAUNCH_FRAME_MS, prv_launch_step, NULL))) s_launch_on = false;
  layer_mark_dirty(s_canvas_layer);
}
#endif

#if DEBUG_LAUNCH_TAP
// Test hook (see DEBUG_LAUNCH_TAP): each tap moves the launch on by one frame.
static void prv_launch_tap(AccelAxisType axis, int32_t direction) {
  if (!s_launch_on) return;
  s_launch_ms += LAUNCH_FRAME_MS;
  if (s_launch_ms >= LAUNCH_T_TOTAL) s_launch_on = false;
  layer_mark_dirty(s_canvas_layer);
}
#endif

// The face has landed (or the safety timer fired): the launch's clock starts. The first frame (s_launch_ms 0) has
// been on screen since the window loaded; it is the picture the watch's opening animation moved in.
static void prv_launch_go(void *unused) {
  s_land_safety = NULL;
  if (!s_launch_wait) return;
  s_launch_wait = false;
#if !DEBUG_LAUNCH_TAP
  time_ms(&s_launch_sec0, &s_launch_ms0);
  s_launch_timer = app_timer_register(LAUNCH_FRAME_MS, prv_launch_step, NULL);
  if (!s_launch_timer) { s_launch_on = false;  layer_mark_dirty(s_canvas_layer); }   // no timer: the finished face
#endif
}

// Focus has fully changed, after the watch's own animation (or at once, with none). Gaining it at launch is the
// signal that the face has landed.
static void prv_did_focus(bool in_focus) {
  if (!in_focus || !s_launch_wait) return;
  if (s_land_safety) { app_timer_cancel(s_land_safety); s_land_safety = NULL; }
  prv_launch_go(NULL);
}

static void prv_launch_start(void) {
  // Fresh launch (picked in the watchface list, or opened from the phone): the whole intro from black. Every other
  // way in: the date, graduations and track are pre-drawn. See "LAUNCH ANIMATION".
  AppLaunchReason why = launch_reason();
  s_launch_preload = !(why == APP_LAUNCH_USER || why == APP_LAUNCH_PHONE);
  s_launch_ms = 0;
  s_launch_on = true;
  s_launch_wait = true;
#if DEBUG_LAUNCH_TAP
  accel_tap_service_subscribe(prv_launch_tap);
  s_launch_wait = false;                      // the test hook steps the launch itself
#else
  app_focus_service_subscribe_handlers((AppFocusHandlers){ .did_focus = prv_did_focus });
  s_land_safety = app_timer_register(LAUNCH_LAND_SAFETY_MS, prv_launch_go, NULL);
  if (!s_land_safety) { s_launch_wait = true;  prv_launch_go(NULL); }   // no timer: start now
#endif
}

static void prv_launch_stop(void) {
  if (s_launch_timer) { app_timer_cancel(s_launch_timer); s_launch_timer = NULL; }
  if (s_land_safety)  { app_timer_cancel(s_land_safety);  s_land_safety  = NULL; }
  s_launch_wait = false;
  s_launch_on = false;
#if !DEBUG_LAUNCH_TAP
  app_focus_service_unsubscribe();
#endif
#if DEBUG_LAUNCH_TAP
  accel_tap_service_unsubscribe();   // the test hook's tap subscription (round 2 review: AR2-BAR-06)
#endif
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas_layer = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas_layer, draw_layer);
  layer_add_child(root, s_canvas_layer);
  // Redraw on every frame of the Quick View slide, so the bars squish along with the peek.
  // Round screens squish the same way (2026-12-04).
#if !defined(PBL_PLATFORM_APLITE)  // aplite has no Quick View (the SDK compiles the call to nothing)
  unobstructed_area_service_subscribe((UnobstructedAreaHandlers){ .change = prv_unobstructed_change }, NULL);
#endif
  prv_launch_start();   // the face builds itself (see "LAUNCH ANIMATION")
}

static void window_unload(Window *window) {
  prv_launch_stop();
#if !defined(PBL_PLATFORM_APLITE)  // same guard as the subscribe in window_load
  unobstructed_area_service_unsubscribe();
#endif
  layer_destroy(s_canvas_layer);
}

// Phone connection changes. On a disconnect the watch double-buzzes, unless "Buzz on Bluetooth loss" is off or
// Quiet Time (the watch's do-not-disturb) is on, as the system's own alerts do: a phone that drops off overnight
// shouldn't wake anyone. Bar Graph draws nothing for the connection; the buzz is the whole alert. The handler
// isn't called when it is subscribed, so opening the face never buzzes.
static void prv_bt_handler(bool connected) {
  if (!connected && s_settings.BtBuzz && !quiet_time_is_active()) vibes_double_pulse();
}

static void init(void) {
  prv_load_settings();
  // System fonts belong to the firmware: nothing to load or unload.
  s_font_label = fonts_get_system_font(LABEL_FONT_KEY);
  s_font_date  = fonts_get_system_font(DATE_FONT_KEY);
  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_window_handlers(s_window, (WindowHandlers){
    .load   = window_load,
    .unload = window_unload,
  });
  // Pushing the window runs window_load, so the canvas exists before the
  // first tick_handler call below marks it dirty.
  window_stack_push(s_window, true);
  time_t now = time(NULL);
  tick_handler(localtime(&now), MINUTE_UNIT);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  connection_service_subscribe((ConnectionHandlers){ .pebble_app_connection_handler = prv_bt_handler });
  app_message_register_inbox_received(inbox_received);
  app_message_register_inbox_dropped(inbox_dropped);
  // Inbox: the 18 integer tuples of a full Save need about 200 bytes; 256 leaves room.
  // Outbox: the watch never sends, so it stays small.
  app_message_open(256, 64);
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  connection_service_unsubscribe();
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
