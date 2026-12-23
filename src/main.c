#include <pebble.h>
#include <stddef.h>   // offsetof, for the stored-settings size check

// ============================================================
// Bar Graph 2 — main.c  (internal v2.28)
//
// The whole watchface: settings, layout, drawing and the phone message
// handler. Time is drawn as two vertical bar graphs that fill bottom-up:
// hours on the left (12 slots, or 24 half-slots in 24h mode) and minutes on
// the right (12 slots of 5 minutes). Each bar has 13 graduation lines
// (00 at the bottom, 12/60 at the top) labelled with zero-padded digits, and
// the date sits below the bars.
//
// Key ideas:
// - Draw order makes the look. Unfilled track, then graduation lines, then the
//   filled part of each bar, then background-colored 1 px "separator cuts"
//   through the fill, then digits, then the date. The cuts make every
//   graduation visible inside the fill as a gap, and outside it as a line.
// - One layout per screen shape. Rectangular screens use draw_rect(); round
//   screens use draw_round(), which moves the digits into a centre column
//   between the bars and runs each graduation line out to the circle edge.
// - Horizontal layout is a unit system (design notes, 2026-10-14). u is a
//   layout unit (UNIT_PX) and n is the measured width of the digits "00"
//   (NUM_PX). Rect screens space the bars with a smaller unit x (SPACE_PX):
//     Rect:  margin u | number n | space x | nub 2x | BAR | centre 2x | BAR
//            | nub 2x | space x | number n | margin u
//            so bar = (w - 2u - 2n - 8x) / 2; an odd leftover pixel goes to the
//            centre gap. Sterling, 2026-12-22: "if the space from the digits is
//            1x, maybe the empty line space before the bars is 2x… and the space
//            between the bars is 2x". Until then the space and the nub were u/2
//            each and the centre gap u, which made the bars a little wide and the
//            lines before them short next to the 2013 original.
//     Round: centre column = BAR | nub x | x | number n | 2x | number n | x | nub x | BAR.
//            Round 2's bars are 44 px (ROUND_BAR), the Time 2's width; on the
//            Time Round the top line's outer tick sets the bar's outer edge.
//     Rect with "Digits in the center": edge | line u+x | BAR | nub x | x |
//            number n | 2x | number n | x | nub x | BAR | line u+x | edge,
//            the round layout with the normal bar width (2026-12-23).
// - Vertical layout is per platform: 144x168 screens scale from the V1_*
//   reference values, emery has hand-set values, round screens are computed.
// - Colors: twelve color settings resolve into a Pal (palette) each frame.
//   Black-and-white watches ignore them and use Invert plus an optional gray
//   unfilled track instead.
// - Two looks share one face. The classic look (the default, as in 2013): the
//   unfilled part of each bar is background and every filled slot is one color.
//   (The default colors are the Fire & Ice preset since 2026-12-09; the all-white
//   Classic preset is one tap away.)
//   Two switches add to it, each on its own (one "Track and tip" switch until
//   2026-12-09): "Show unfilled bars" (ShowTrack) draws the unfilled part in a
//   dim color, and "Show tips" (ShowTips, color watches) gives the top of each
//   fill (the latest hour, the latest minute) a tip color, so "now" stands out.
// - Lines inside a filled bar are cut in the background color by default
//   (the classic look, and always on two-color screens). "Cut lines into
//   filled bars" off (CutLines, color watches) keeps every line in its own
//   line color across the fill instead.
// - The face builds itself when it opens (see "LAUNCH ANIMATION"): the
//   graduations climb from the bottom, then the fills rise to the time.
// ============================================================

// Persistent-storage key for BarSettings. Bumped from 1 to 2 at v2.23 when
// the settings struct changed (the old ring/step-goal struct is abandoned, so
// an upgraded watch starts from the defaults). Never reuse or renumber it.
#define SETTINGS_KEY 2

// Vertical geometry for the 144x168 screens (aplite, basalt, diorite, flint),
// in pixels on a 168 px tall screen. draw_rect() scales them by h/168, which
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

// Test hook: 1 replaces the date with "WED MAR 28", one of the widest dates
// (158 px in Leco 26, 91 px in Gothic 24 Bold), to check that the date fits. Keep it 0 in anything committed.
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
// Vertical: hand-set per watch (ROUND_SLOT_H, ROUND_BAR_TOP, ROUND_DATE_DY above).
// Date gap rule (Sterling, 2026-12-23): the ink gap from the 00 labels to the
// date is 1x on rect screens (5 px on 144 px, 7 on the Time 2, which they
// already were) and 2x on round screens, where the circle already gives the
// top and bottom extra room: chalk 10 px, gabbro 14 px. Measured at the
// screen's centre line: chalk 13 above the labels / 10 gap / 17 below the
// date; gabbro 28 / 14 / 33. The widest dates ("MON MAY 01" in Gothic 18 Bold
// on chalk, "WED MAR 02" and "WED MAR 28" in Leco 26 on gabbro) clear the
// curved edge by about 6 px at their bottom corners (3 and 2 px before).
// History: from 2026-12-17 the margins above and below were equal (chalk
// 13 / 14 / 13, gabbro 28 / 19 / 28), which put the widest gabbro date 2 px
// from the edge; the gabbro slots shrank from 14 to 13 px for that layout.
// Round spacing, in a unit x like the rect screens' (ROUND_X: 5 px on chalk, the same as the 144 px rect screens; 7 on gabbro, the same as the Time 2), following Sterling's
// rule of 2026-12-22 ("if the space from the digits is 1x... the space between the bars is 2x"):
//   ROUND_NUB   x   a nub on each line from the bar toward its digits (see below)
//   ROUND_IN    x   between that nub and the digits
//   ROUND_MID   2x  between the hour and minute digit columns
//   ROUND_STUB      chalk: the top graduation line's outer tick (rim to bar), which sets the bar's outer edge;
//                   0, so the bar's top outer corner meets the rim inset (bars 24 px with the inner nub)
//   ROUND_BAR       gabbro: a fixed bar width of 44 px, the same as the Time 2's, so Round 2 and the Time 2 with
//                   "Digits in the center" line up span for span (Sterling, 2026-12-23: "For round 2, let's do 1x
//                   nub and 44px bars"). The bar grows outward, leaving the top line an outer tick of 8 px.
// History: compared 2026-12-22/23 in the emulator with unlit bars and 12-hour time, top ticks of 0, x and 2x on
// each (chalk 29 / 24 / 19, gabbro 58 / 52 / 46 before the inner nub); Sterling picked tick 0 on chalk and 2x on
// gabbro (gabbro bars 40 px with the nub) until the 44 px bars later that day. Before, the spaces were u/2 and u
// with tick 0 (chalk 27, gabbro 56).
#if defined(PBL_PLATFORM_GABBRO)
#define ROUND_X     7   // the Time 2's x, so Round 2 matches it span for span (Sterling, 2026-12-23; was 6)
#define ROUND_BAR   44
#else
#define ROUND_X     5
#define ROUND_STUB  0
#endif
#define ROUND_IN    ROUND_X
// Inner nub: each line runs x from the bar toward the digits, then the x space (Sterling's pick, 2026-12-23,
// "2 for both please!", from variants with no nub, a nub of x, a nub of 2x and a 2x space). It takes its width
// from the bars on chalk (24 px); gabbro's bars are a fixed 44 px (ROUND_BAR), so there it pushes them outward.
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
// Saved with persist_write_data() under SETTINGS_KEY and filled from the
// phone's AppMessage (see inbox_received). Field order and size are part of
// the saved data: reordering or removing fields means bumping SETTINGS_KEY.
// Adding fields at the END is safe without a bump: persist_read_data() copies
// only the bytes that were saved, so a watch upgrading from an older version
// keeps its saved fields and the new ones keep their defaults (that is how
// HourTip and MinuteTip were added on 2026-12-04).
typedef struct {
  GColor Background;
  GColor Date;
  GColor HourDigit,  MinuteDigit;
  GColor HourLine,   MinuteLine;    // graduation lines, borders and nubs
  GColor HourLit,    MinuteLit;     // filled part of each bar
  GColor HourDim,    MinuteDim;     // unfilled track (same as Background = no track)
  bool   InvertBW;                  // B&W watches only
  bool   ShowTrack;                 // "Show unfilled bars": draw the unfilled track (dim colors, or
                                    // gray on B&W). Until 2026-12-09 it also drew the tips.
  bool   Unused24h;                 // was the "24-hour bar" toggle; unused since 2026-12-09, when the hour bar
                                    // began following the watch's own 12/24h setting. Kept so saved settings
                                    // keep their layout.
  GColor HourTip,    MinuteTip;     // top slot of each fill, when ShowTips is on (added 2026-12-04)
  bool   CutLines;                  // color watches: lines inside a filled bar are cut in the background
                                    // color (true, the classic look) or keep their line color (false).
                                    // Two-color screens always cut. Added 2026-12-09.
  bool   ShowTips;                  // "Show tips", color watches: draw the tip of each fill in its tip
                                    // color. Split from ShowTrack on 2026-12-09.
  bool   BtBuzz;                    // "Buzz on Bluetooth loss": double-buzz when the phone disconnects, as
                                    // Radium and TallBoy do (Sterling, 2026-12-10: "Let's give them all the same
                                    // double buzz on BT loss. (Maybe that should be an option?)"). Added 2026-12-10.
  bool   DigitsCenter;              // "Digits in the center", rect watches: the round layout's arrangement, digits
                                    // between the bars, by the same spacing read from the center out (see
                                    // draw_rect). Off by default. Added 2026-12-23 (Sterling).
} BarSettings;

static BarSettings s_settings;

// First-run settings. The colors are the Fire & Ice preset (red-orange hours against cyan minutes, digits and
// tips a shade lighter than their bars), Bar Graph's color default since 2026-12-09 at Sterling's word; before,
// it was Classic (all white on black, the 2013 look), still offered as a preset. "Show unfilled bars" and "Show
// tips" stay off, so the
// dims and tips aren't drawn until someone turns it on, and a first install shows plain filled bars like the
// original. Black and white watches ignore all twelve colors (see prv_pal()). These must match DEFAULTS in
// src/pkjs/config.js.
// Default for "Show unfilled bars" and "Show tips". The two go together: the tip reads as the top of the bar
// only against the unfilled part, and the unfilled part reads as a bar best with the tip marking where the fill
// ends. Sterling (2026-12-23): both on for Time 2 (emery) and Round 2 (gabbro), whose big screens have room for
// them; both off on every other watch, the plain 2013 look. Previews and store images show both on everywhere.
// src/pkjs/config.js trackTipsDefault() gives the settings page the same answer.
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
  s_settings.HourDim     = GColorBulgarianRose;  // #550000, shown only with "Show unfilled bars" on (ShowTrack)
  s_settings.MinuteDim   = GColorMidnightGreen;  // #005555
  s_settings.InvertBW    = false;
  s_settings.ShowTrack   = TRACK_TIPS_DEFAULT;   // on for Time 2 and Round 2 only (see above)
  s_settings.Unused24h   = false;
  s_settings.HourTip     = GColorRajah;    // only with "Show tips" on (ShowTips); the digits' shade of each bar
  s_settings.MinuteTip   = GColorCeleste;
  s_settings.CutLines    = true;   // classic: lines inside a filled bar are cut in the background color
  s_settings.ShowTips    = TRACK_TIPS_DEFAULT;   // paired with ShowTrack
  s_settings.BtBuzz      = true;   // buzz when the phone disconnects
  s_settings.DigitsCenter = false; // digits at the sides, as in 2013
}

static void prv_save_settings(void) {
  persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// Defaults first, then whatever was saved; a missing key leaves the defaults.
//
// Only six stored sizes are read, one per layout this face has written: the current struct; the one
// from before DigitsCenter was appended on 2026-12-23 (everything up to DigitsCenter); the one
// from before BtBuzz was appended on 2026-12-10 (everything up to BtBuzz); the one
// from before ShowTips was appended on 2026-12-09 (everything up to ShowTips); the one from before
// CutLines was appended earlier that day (everything up to CutLines); and the one from before the two
// tip colors were appended on 2026-12-04 (everything up to HourTip). Each older record is a
// prefix of the newer ones, so reading it fills the old fields and leaves the later defaults in place.
// Any other size is not a layout this face ever wrote (a corrupt or foreign record), so it is ignored
// and the defaults stay, rather than being read as colors that might draw the face black on black.
static void prv_load_settings(void) {
  prv_default_settings();
  if (!persist_exists(SETTINGS_KEY)) return;
  int size = persist_get_size(SETTINGS_KEY);
  if (size == (int)sizeof(s_settings) || size == (int)offsetof(BarSettings, DigitsCenter)
      || size == (int)offsetof(BarSettings, BtBuzz)
      || size == (int)offsetof(BarSettings, ShowTips)
      || size == (int)offsetof(BarSettings, CutLines) || size == (int)offsetof(BarSettings, HourTip)) {
    persist_read_data(SETTINGS_KEY, &s_settings, size);
    // Saved before the split (no ShowTips byte): one switch drew the track and the tips, so the tips follow it.
    if (size <= (int)offsetof(BarSettings, ShowTips)) s_settings.ShowTips = s_settings.ShowTrack;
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
// 2026-12-08: "build from the bottom"). The first frame shows only the date. Then the graduations climb
// from the 00 line to the top, each line and its label appearing as the climb passes it, with the unfilled
// track ("Show unfilled bars") rising behind them. Partway up, the fills start rising from the bottom to the
// time; each tip ("Show tips") rides the top of its fill all the way up. The top border closes the frame
// when the climb reaches it.
//
// Both motions ease out (fast start, gentle landing). The fill starts before the climb ends, so the two
// read as one movement. Everything has landed LAUNCH_T_FILL_AT + LAUNCH_T_FILL ms after the face opens.
//
// Like Radium's launch, it runs on a timer that redraws every LAUNCH_FRAME_MS, and each frame is placed by
// the real time since launch, not by a frame count, so a slow draw drops a frame instead of stretching it.
#define LAUNCH_FRAME_MS    33     // ~30 frames a second
#define LAUNCH_T_SCALE     500    // the graduations climb to the top
#define LAUNCH_T_FILL_AT   300    // the fills start rising (overlapping the climb)
#define LAUNCH_T_FILL      800    // the fills rise to the time
#define LAUNCH_T_TOTAL     (LAUNCH_T_FILL_AT + LAUNCH_T_FILL)

// What one frame of the launch shows, each as progress in 0..1000. Both are 1000 when no launch is running.
typedef struct {
  int scale;   // how far up the bars the graduations, labels and unfilled track have climbed
  int fill;    // how much of its height each fill has risen
} LaunchFrame;

static bool      s_launch_on    = false;   // a launch is running
static int       s_launch_ms    = 0;       // ms since launch, as of the last frame
static time_t    s_launch_sec0  = 0;       // when the launch started (seconds and ms)
static uint16_t  s_launch_ms0   = 0;
static AppTimer *s_launch_timer = NULL;

// Cubic ease-out, 1 - (1 - x)^3: fast at first, landing gently. x and result in 0..1000; every product stays
// under 2^31 (1000^2 at most), so it's safe on the watch's 32-bit math.
static int prv_ease_out(int x) {
  if (x <= 0) return 0;
  if (x >= 1000) return 1000;
  int u = 1000 - x;
  return 1000 - (u * u / 1000) * u / 1000;
}

// Progress of a motion that starts at t0 ms and lasts len ms, eased, at the current launch time.
static int prv_launch_progress(int t0, int len) {
  return prv_ease_out((s_launch_ms - t0) * 1000 / len);
}

static void prv_launch_frame(LaunchFrame *lf) {
  lf->scale = lf->fill = 1000;               // the finished face
  if (!s_launch_on) return;
  lf->scale = prv_launch_progress(0, LAUNCH_T_SCALE);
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
// RECT DRAW — aplite, basalt, diorite, flint (144x168) and emery (200x228)
// ============================================================
// Digits sit outside the bars: hours right-aligned on the far left, minutes
// left-aligned on the far right. Each graduation line crosses its bar and
// continues outward as a nub.
#if !defined(PBL_ROUND)
// Draw the top (12/60) and bottom (00) border lines of one bar, plus their
// nubs: short lines outside the bar on the side away from the other bar.
// Rect only (round draws its borders in prv_round_line), so it sits inside the
// guard and round builds do not warn about an unused function.
// show_bot and show_top say which of the two to draw: during the launch the 00 line appears as the climb
// starts and the top line only once the climb reaches it.
static void draw_bar_borders(GContext *ctx,
                             int bx, int bw, int bar_top, int bar_bot,
                             bool left_nub, bool right_nub, int nub,
                             GColor col, bool show_bot, bool show_top) {
  graphics_context_set_stroke_color(ctx, col);
  graphics_context_set_stroke_width(ctx, 1);
  // Bottom border (00 line)
  if (show_bot) {
    graphics_draw_line(ctx, GPoint(bx, bar_bot), GPoint(bx + bw - 1, bar_bot));
    if (left_nub)  graphics_draw_line(ctx, GPoint(bx - nub, bar_bot), GPoint(bx - 1, bar_bot));
    if (right_nub) graphics_draw_line(ctx, GPoint(bx + bw, bar_bot), GPoint(bx + bw + nub - 1, bar_bot));
  }
  if (!show_top) return;
  // Top border (12 line)
  graphics_draw_line(ctx, GPoint(bx, bar_top), GPoint(bx + bw - 1, bar_top));
  if (left_nub)  graphics_draw_line(ctx, GPoint(bx - nub, bar_top), GPoint(bx - 1, bar_top));
  if (right_nub) graphics_draw_line(ctx, GPoint(bx + bw, bar_top), GPoint(bx + bw + nub - 1, bar_top));
}

// One graduation line in the "Digits in the center" layout: from the screen edge across the bar to the end of the
// nub by the digits, on each side. Rect only.
static void prv_center_line(GContext *ctx, int ty, int w, int hx, int mx, int bw, int nub,
                            GColor hcol, GColor mcol) {
  graphics_context_set_stroke_color(ctx, hcol);
  graphics_draw_line(ctx, GPoint(0, ty), GPoint(hx + bw + nub - 1, ty));
  graphics_context_set_stroke_color(ctx, mcol);
  graphics_draw_line(ctx, GPoint(mx - nub, ty), GPoint(w - 1, ty));
}

// ub_h is the unobstructed height: h at full screen, less while Quick View (the timeline peek)
// covers the bottom of the screen.
static void draw_rect(GContext *ctx, int w, int h, int ub_h) {
  bool show24 = clock_is_24h_style();   // the watch's own 12/24h setting, like every face (Sterling, 2026-12-09)
  Pal pal = prv_pal();

  // Horizontal system (see header): everything is a multiple of u; bars take the remainder.
  // 144 px, u 12, n 11, x 5: bars 29 px, nubs and centre gap 10. emery 200 px, u 14, n 14, x 6: bars 48, 12.
  // (Before 2026-12-22: bars 31 and 51, nubs 6 and 7, centre gaps 12 and 14.)
  int u       = UNIT_PX;
  int n       = NUM_PX;
  int x       = SPACE_PX;
  int nub     = 2 * x;                       // the line running out from the bar to the space before the numbers
  int fixed   = 2 * u + 2 * n + 8 * x;       // margins, numbers, spaces (x), nubs (2x) and the centre gap (2x)
  int bw      = (w - fixed) / 2;
  int center  = 2 * x + (w - fixed - 2 * bw);   // odd leftover pixel goes to the center gap
  int hx      = u + n + 3 * x;               // margin + number + space + nub
  int mx      = hx + bw + center;
  // "Digits in the center" (Sterling, 2026-12-23): the spacing read from the center out, as on round watches. The
  // centre gap 2x between the bars becomes the gap between the two digit columns; then digits n, space x, an inner
  // nub of x, and the bar, the same width as in the normal layout; the lines run on to the screen edge. The inner
  // nub is x, not the normal layout's 2x, to match Round 2 (Sterling: "2x nub on standard becomes 1x nub on
  // centered, and the extra space is added to the outer margin"), so the outer line is u + x:
  //   edge | line u+x | BAR | nub x | space x | number n | gap 2x | number n | space x | nub x | BAR | line u+x | edge
  // It was an exact mirror (inner nub 2x, outer line u) for a few hours on 2026-12-23 (build 11).
  bool center_digits = s_settings.DigitsCenter;
  if (center_digits) {
    nub = x;
    hx  = u + x;
    mx  = w - u - x - bw;
  }
#if defined(PBL_PLATFORM_EMERY)
  // emery: hand-set vertical layout for the bigger fonts (locked 2026-10-11).
  int bar_bot = EMERY_BAR_BOT;
  int slot_h  = EMERY_SLOT_H;
  int date_y  = EMERY_DATE_Y;
#else
  // 144x168: the reference values (scale factor is 1 on these screens).
  int bar_bot = (V1_BAR_BOT * h) / 168;
  int slot_h  = (V1_SLOT_H  * h) / 168;
  int date_y  = (V1_DATE_Y  * h) / 168;
#endif

  // Quick View: rather than let the peek cover the bottom of the bars, squish them into the space
  // above it. The bar tops stay where they are and the 12 slots shrink to the largest whole size that
  // leaves at least x between the 00 labels' ink and the peek, as TallBoy leaves one unit under its
  // digits (Sterling, 2026-12-23: "ideally the top stays still and the bottom moves to compress to meet
  // it", with "Yes, 1x" for the gap). Whole-pixel slots put the leftover in that gap: 10 px on 144 px
  // screens and on the Time 2. Until then the bottom margin matched the top one, which gave the same
  // result on these screens. The date sits where the peek is, so it
  // is not drawn. Shorter slots no longer leave room for a label on every line, so the labels
  // thin to every other line (see label_step below); the bar fills still move a slot per hour and
  // per five minutes, so the time reads the same.
  bool quick_view = ub_h < h - 6;   // a few pixels of slack so a 1 px change never triggers it
  if (quick_view) {
    int top = bar_bot - slot_h * 12;
    slot_h  = (ub_h - x - LABEL_INK_B - top) / 12;   // at least x from the 00 labels' ink to the peek
    bar_bot = top + slot_h * 12;
    date_y  = h + 100;                 // below the screen, so the date is clipped away
  }
  int label_step = quick_view ? 2 : 1;

  date_y += DATE_Y_ADJ;
  if (slot_h < 2) slot_h = 2;

  int bar_h   = slot_h * 12;
  int bar_top = bar_bot - bar_h;

  // Fill heights. 12h mode: one slot per hour, and 12 o'clock (noon and
  // midnight) is a full bar, not an empty one (fixed in v2.24). 24h mode: the
  // bar spans 24 hours, so midnight is empty. Minutes: one slot per 5 minutes,
  // growing a pixel or two each minute.
  int max_h = show24 ? 24 : 12;
  int dh    = show24 ? s_hour : (s_hour % 12 == 0 ? 12 : s_hour % 12);  // 12 o'clock = full bar
  int hfill = show24 ? (bar_h * dh / 24) : (slot_h * dh);
  int mfill = (slot_h * s_minute) / 5;

  // Launch (see "LAUNCH ANIMATION"): the graduations show from grad_top down, and the fills rise to the time.
  // Both are the finished face once the launch is over.
  LaunchFrame lf;
  prv_launch_frame(&lf);
  int grad_top = bar_bot - bar_h * lf.scale / 1000;   // lines, labels and track show from here down
  bool grads   = lf.scale > 0;                         // nothing at all on the first frame but the date
  int h_tip_bot = prv_launch_tip_bottom(bar_bot - hfill * lf.fill / 1000, bar_bot - hfill,
                                        prv_hour_prev_top(bar_bot, bar_h, slot_h, dh, show24), bar_bot);
  int m_tip_bot = prv_launch_tip_bottom(bar_bot - mfill * lf.fill / 1000, bar_bot - mfill,
                                        prv_minute_prev_top(bar_bot, slot_h, s_minute), bar_bot);
  hfill = hfill * lf.fill / 1000;
  mfill = mfill * lf.fill / 1000;

  int h_fill_top = bar_bot - hfill;  // top of hour fill (bar_bot when hfill=0)
  int m_fill_top = bar_bot - mfill;  // top of minute fill

  int h_label_w = u + n;          // right edge of hour numbers = margin u + number n
  int m_label_x = mx + bw + 3 * x;   // left edge of minute numbers: past the nub and the space
  int m_label_w = w - m_label_x;
  if (center_digits) {            // inside the bars, past each nub and space
    h_label_w = hx + bw + 2 * x + n;   // bar, nub x, space x, number
    m_label_x = mx - 2 * x - n;
    m_label_w = n + 8;
  }
  int lh = LABEL_LH;

  // ---- 0. Unfilled track (only when it differs from the background) ----
  // (During the launch it rises with the graduations: grad_top is bar_top once they've climbed.)
  if (grads && !gcolor_equal(pal.hdim, pal.bg)) {
    prv_fill_track(ctx, GRect(hx, grad_top, bw, bar_bot - grad_top), pal.hdim);
  }
  if (grads && !gcolor_equal(pal.mdim, pal.bg)) {
    prv_fill_track(ctx, GRect(mx, grad_top, bw, bar_bot - grad_top), pal.mdim);
  }

  // ---- 1. Tick lines + nubs (before fills) ----
  // Lines 01..11 across each bar, plus the outward nub. No line in the gap
  // between the bars.
  graphics_context_set_stroke_width(ctx, 1);
  for (int i = 1; i < 12; i++) {
    int ty = bar_bot - slot_h * i;
    if (!grads || ty < grad_top) continue;   // launch: not reached by the climb yet
    if (center_digits) {                     // edge to bar to the nub by the digits, as one line each side
      prv_center_line(ctx, ty, w, hx, mx, bw, nub, pal.hline, pal.mline);
      continue;
    }
    graphics_context_set_stroke_color(ctx, pal.hline);
    graphics_draw_line(ctx, GPoint(hx,           ty), GPoint(hx + bw - 1,           ty));
    graphics_draw_line(ctx, GPoint(hx - nub,     ty), GPoint(hx - 1,                ty));
    graphics_context_set_stroke_color(ctx, pal.mline);
    graphics_draw_line(ctx, GPoint(mx,           ty), GPoint(mx + bw - 1,           ty));
    graphics_draw_line(ctx, GPoint(mx + bw,      ty), GPoint(mx + bw + nub - 1,    ty));
  }

  // ---- 2. Top/bottom border lines ----
  // (Launch: the 00 line comes with the first step of the climb, the top line when the climb reaches it.)
  if (center_digits) {
    if (grads)                prv_center_line(ctx, bar_bot, w, hx, mx, bw, nub, pal.hline, pal.mline);
    if (grad_top <= bar_top)  prv_center_line(ctx, bar_top, w, hx, mx, bw, nub, pal.hline, pal.mline);
  } else {
    draw_bar_borders(ctx, hx, bw, bar_top, bar_bot, true,  false, nub, pal.hline, grads, grad_top <= bar_top);
    draw_bar_borders(ctx, mx, bw, bar_top, bar_bot, false, true,  nub, pal.mline, grads, grad_top <= bar_top);
  }

  // ---- 3. Bar fills (cover the tick lines below the fill top; the line at the top stays, see prv_fill_bar) ----
  prv_fill_bar(ctx, pal.hlit, hx, bw, h_fill_top, bar_bot);
  prv_fill_bar(ctx, pal.mlit, mx, bw, m_fill_top, bar_bot);
  // Tips ("Show tips" only), drawn before the cuts so the graduation
  // under each tip still shows as a gap.
  // (During the launch each tip rides the top of its rising fill: see prv_launch_tip_bottom.)
  prv_draw_tip(ctx, pal.htip, pal.hlit, hx, bw, h_fill_top, h_tip_bot);
  prv_draw_tip(ctx, pal.mtip, pal.mlit, mx, bw, m_fill_top, m_tip_bot);

  // ---- 4. Lines inside the fill (cut, or kept in line color; see CutLines) — strictly inside only ----
  // "strictly inside" = ty > fill_top (fill has gone above the line)
  // ty == fill_top means the fill just reached the line from below — no cut yet
  // (using >= makes the separator appear one slot early; a known trap).
  // The lines are redrawn in pal.hcut / pal.mcut: the background color (cut, the classic look) or the
  // line color itself (CutLines off), so the fill never hides them either way.
  for (int i = 1; i < 12; i++) {
    int ty = bar_bot - slot_h * i;
    if (hfill > 0 && ty > h_fill_top && ty < bar_bot) {
      graphics_context_set_fill_color(ctx, pal.hcut);
      graphics_fill_rect(ctx, GRect(hx, ty, bw, 1), 0, GCornerNone);
    }
    if (mfill > 0 && ty > m_fill_top && ty < bar_bot) {
      graphics_context_set_fill_color(ctx, pal.mcut);
      graphics_fill_rect(ctx, GRect(mx, ty, bw, 1), 0, GCornerNone);
    }
  }

  // 24h: half-slot cuts on hour bar (strictly inside fill), so each hour of
  // the 24 still shows as its own block.
  if (show24 && hfill > 0) {
    graphics_context_set_fill_color(ctx, pal.hcut);
    for (int i = 0; i < 12; i++) {
      int ty = bar_bot - slot_h * i - slot_h / 2;
      if (ty > bar_top && ty < bar_bot && ty > h_fill_top)
        graphics_fill_rect(ctx, GRect(hx, ty, bw, 1), 0, GCornerNone);
    }
  }

  // ---- 5. Labels ----
  // Zero-padded digits centred on their line: the text box is centred on the
  // line and lifted LABEL_DY px. 24h mode labels every second hour (00..24).
  graphics_context_set_text_color(ctx, pal.hdig);
  {
    char buf[12];  // two digits; sized for any int so the compiler can't flag a truncation
    int step = show24 ? 2 * label_step : label_step;
    for (int i = 0; i <= max_h; i += step) {
      int ty = bar_bot - (show24 ? (bar_h * i / 24) : (slot_h * i));
      int ly = ty - lh / 2 - LABEL_DY;
      if (ly + lh < bar_top - lh || ly > bar_bot + lh) continue;
      if (!grads || ty < grad_top - 1) continue;   // launch: shown once the climb reaches its line
      snprintf(buf, sizeof(buf), "%02d", i);
      graphics_draw_text(ctx, buf, s_font_label,
        GRect(0, ly, h_label_w + LABEL_INK_R, lh),   // ink ends exactly at h_label_w
        GTextOverflowModeWordWrap, GTextAlignmentRight, NULL);
    }
  }
  graphics_context_set_text_color(ctx, pal.mdig);
  {
    char buf[12];  // two digits; sized for any int so the compiler can't flag a truncation
    for (int i = 0; i <= 12; i += label_step) {
      int ty = bar_bot - slot_h * i;
      int ly = ty - lh / 2 - LABEL_DY;
      if (ly + lh < bar_top - lh || ly > bar_bot + lh) continue;
      if (!grads || ty < grad_top - 1) continue;   // launch: shown once the climb reaches its line
      snprintf(buf, sizeof(buf), "%02d", i * 5);
      graphics_draw_text(ctx, buf, s_font_label,
        GRect(m_label_x - LABEL_INK_L, ly, m_label_w + LABEL_INK_L, lh),   // ink starts exactly at m_label_x
        GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
    }
  }

  // ---- 6. Date ----
  graphics_context_set_text_color(ctx, pal.date);
  graphics_draw_text(ctx, s_date_buf, s_font_date,
    GRect(0, date_y, w, 40),   // taller than the remaining screen on purpose: Gothic 24 needs ~28px line height
    GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}
#endif

// ============================================================
// ROUND DRAW — chalk (180x180) and gabbro (260x260)
// Labels live in a center column between the bars (chosen 2026-10-11 over a
// ring of labels at the rim), and each graduation line runs out to the rim.
// ============================================================
#if defined(PBL_ROUND)
// One graduation line: bar spans + outer tick out to the circle edge (inset 2px from the rim).
// The hour half (left) and minute half (right) take their own line colors.
// No line is drawn in the centre column, where the digits are.
static void prv_round_line(GContext *ctx, int ty, int cx, int cy, int r, int hx, int mx, int bw, int nub,
                           GColor hcol, GColor mcol) {
  int dy = ty - cy;
  int chord = (dy*dy < r*r) ? prv_isqrt(r*r - dy*dy) : 0;   // half-width of the circle at this y
  int lx = cx - chord + 2;
  int rx = cx + chord - 2;
  graphics_context_set_stroke_color(ctx, hcol);
  graphics_draw_line(ctx, GPoint(hx, ty), GPoint(hx + bw - 1, ty));
  if (lx < hx - 1)       graphics_draw_line(ctx, GPoint(lx, ty), GPoint(hx - 1, ty));
  if (nub > 0)           graphics_draw_line(ctx, GPoint(hx + bw, ty), GPoint(hx + bw + nub - 1, ty));   // toward the digits
  graphics_context_set_stroke_color(ctx, mcol);
  graphics_draw_line(ctx, GPoint(mx, ty), GPoint(mx + bw - 1, ty));
  if (rx > mx + bw)      graphics_draw_line(ctx, GPoint(mx + bw, ty), GPoint(rx, ty));
  if (nub > 0)           graphics_draw_line(ctx, GPoint(mx - nub, ty), GPoint(mx - 1, ty));             // toward the digits
}

// ub_h is the unobstructed height, as in draw_rect(): h at full screen, less while Quick View is up.
static void draw_round(GContext *ctx, int w, int h, int ub_h) {
  bool show24 = clock_is_24h_style();   // as in draw_rect()
  int cx = w / 2, cy = h / 2, r = w / 2;
  Pal pal = prv_pal();

  int lh = LABEL_LH;
  int n = NUM_PX;   // round spacing uses ROUND_X, not the unit u (2026-12-22)

  // Vertical: hand-set per watch, see "Round layout" at the top.
  // chalk: slot 10, bars 120 tall from y 17. gabbro: slot 13, bars 156 from y 33.
  int slot_h  = ROUND_SLOT_H;
  int bar_h   = slot_h * 12;
  int bar_top = ROUND_BAR_TOP;
  int bar_bot = bar_top + bar_h;
  int date_y  = bar_bot + ROUND_DATE_DY + DATE_Y_ADJ;

  // Quick View: the same squish as draw_rect(). The bar top stays where it is at full screen and the
  // 12 slots shrink to the largest whole size that leaves at least ROUND_X between the 00 labels' ink
  // and the peek (Sterling, 2026-12-23, as on TallBoy); the date is hidden and the labels thin to every
  // other line. Whole-pixel slots put the leftover in that gap (15 px on Round 2). The bar widths come
  // from the full-screen top (width_top), so they do not change either. Until 2026-12-23 the bars sat
  // on the peek and the leftover went above them, so the top dropped 4 px on Round 2; before
  // 2026-12-04 the peek covered the round face.
  int width_top = bar_top;
  bool quick_view = ub_h < h - 6;   // a few pixels of slack so a 1 px change never triggers it
  if (quick_view) {
    slot_h  = (ub_h - ROUND_X - LABEL_INK_B - bar_top) / 12;   // at least x from the 00 labels to the peek
    if (slot_h < 2) slot_h = 2;
    bar_h   = slot_h * 12;
    bar_bot = bar_top + bar_h;
    date_y  = h + 100;                 // below the screen, so the date is clipped away
  }
  int label_step = quick_view ? 2 : 1;

  // Horizontal system: the centre column (bar | nub x | x | n | 2x | n | x | nub x | bar, see ROUND_NUB, ROUND_IN
  // and ROUND_MID) fixes the bars' inner edges. The outer edge: gabbro's bars are a fixed ROUND_BAR wide; on chalk
  // the top line's outer tick (rim -> bar) is ROUND_STUB long.
  int half_mid = ROUND_MID / 2;
  int inner    = cx - half_mid - n - ROUND_IN - ROUND_NUB;   // inner edge of the hour bar
#if defined(ROUND_BAR)
  int bw       = ROUND_BAR;                        // gabbro: fixed width, growing outward toward the rim
  int hx       = inner - bw;
  (void)width_top;
#else
  int dy_top   = width_top - cy;
  int chord_top = (dy_top*dy_top < r*r) ? prv_isqrt(r*r - dy_top*dy_top) : 0;
  int rim_l    = cx - chord_top + 2;               // same 2px rim inset as prv_round_line
  int hx       = rim_l + ROUND_STUB;               // chalk: the outer edge set by the top line's tick
  int bw       = inner - hx;
  if (bw < 4) bw = 4;                              // safety floor if the unit settings ever get too large
#endif
  int mx       = cx + half_mid + n + ROUND_IN + ROUND_NUB;

  // Fill heights: same rules as draw_rect().
  int max_h  = show24 ? 24 : 12;
  int dh     = show24 ? s_hour : (s_hour % 12 == 0 ? 12 : s_hour % 12);  // 12 o'clock = full bar
  int hfill  = show24 ? (bar_h * dh / 24) : (slot_h * dh);
  int mfill  = (slot_h * s_minute) / 5;

  // Launch: same as draw_rect().
  LaunchFrame lf;
  prv_launch_frame(&lf);
  int grad_top = bar_bot - bar_h * lf.scale / 1000;
  bool grads   = lf.scale > 0;
  int h_tip_bot = prv_launch_tip_bottom(bar_bot - hfill * lf.fill / 1000, bar_bot - hfill,
                                        prv_hour_prev_top(bar_bot, bar_h, slot_h, dh, show24), bar_bot);
  int m_tip_bot = prv_launch_tip_bottom(bar_bot - mfill * lf.fill / 1000, bar_bot - mfill,
                                        prv_minute_prev_top(bar_bot, slot_h, s_minute), bar_bot);
  hfill = hfill * lf.fill / 1000;
  mfill = mfill * lf.fill / 1000;
  int h_fill_top = bar_bot - hfill;
  int m_fill_top = bar_bot - mfill;

  // 0. Unfilled track
  // (During the launch it rises with the graduations: grad_top is bar_top once they've climbed.)
  if (grads && !gcolor_equal(pal.hdim, pal.bg)) {
    prv_fill_track(ctx, GRect(hx, grad_top, bw, bar_bot - grad_top), pal.hdim);
  }
  if (grads && !gcolor_equal(pal.mdim, pal.bg)) {
    prv_fill_track(ctx, GRect(mx, grad_top, bw, bar_bot - grad_top), pal.mdim);
  }

  // 1. Graduation lines (12 slots + both borders), before fills
  graphics_context_set_stroke_width(ctx, 1);
  for (int i = 0; i <= 12; i++) {
    int ty = bar_bot - slot_h * i;
    if (!grads || ty < grad_top) continue;   // launch: not reached by the climb yet
    prv_round_line(ctx, ty, cx, cy, r, hx, mx, bw, ROUND_NUB, pal.hline, pal.mline);
  }

  // 2. Fills (the line at each fill top stays, see prv_fill_bar)
  prv_fill_bar(ctx, pal.hlit, hx, bw, h_fill_top, bar_bot);
  prv_fill_bar(ctx, pal.mlit, mx, bw, m_fill_top, bar_bot);
  // Tips, before the cuts (same rule as draw_rect)
  // (During the launch each tip rides the top of its rising fill: see prv_launch_tip_bottom.)
  prv_draw_tip(ctx, pal.htip, pal.hlit, hx, bw, h_fill_top, h_tip_bot);
  prv_draw_tip(ctx, pal.mtip, pal.mlit, mx, bw, m_fill_top, m_tip_bot);

  // 3. Lines inside the fill, cut or kept (same rule as draw_rect)
  // The lines are redrawn in pal.hcut / pal.mcut: the background color (cut, the classic look) or the
  // line color itself (CutLines off), so the fill never hides them either way.
  for (int i = 1; i < 12; i++) {
    int ty = bar_bot - slot_h * i;
    if (hfill > 0 && ty > h_fill_top && ty < bar_bot) {
      graphics_context_set_fill_color(ctx, pal.hcut);
      graphics_fill_rect(ctx, GRect(hx, ty, bw, 1), 0, GCornerNone);
    }
    if (mfill > 0 && ty > m_fill_top && ty < bar_bot) {
      graphics_context_set_fill_color(ctx, pal.mcut);
      graphics_fill_rect(ctx, GRect(mx, ty, bw, 1), 0, GCornerNone);
    }
  }
  if (show24 && hfill > 0) {
    graphics_context_set_fill_color(ctx, pal.hcut);
    for (int i = 0; i < 12; i++) {
      int ty = bar_bot - slot_h * i - slot_h / 2;
      if (ty > bar_top && ty < bar_bot && ty > h_fill_top)
        graphics_fill_rect(ctx, GRect(hx, ty, bw, 1), 0, GCornerNone);
    }
  }

  // 4. Center-column labels: hour right-aligned on the left of center, minute left-aligned on the right
  // (the +4 px of box width is slack so a slightly wider glyph is not clipped).
  {
    char buf[12];  // two digits; sized for any int so the compiler can't flag a truncation
    int step = (show24 ? 2 : 1) * label_step;
    graphics_context_set_text_color(ctx, pal.hdig);
    for (int i = 0; i <= max_h; i += step) {
      int ty = bar_bot - (show24 ? (bar_h * i / 24) : (slot_h * i));
      int ly = ty - lh / 2 - LABEL_DY;
      if (!grads || ty < grad_top - 1) continue;   // launch: shown once the climb reaches its line
      snprintf(buf, sizeof(buf), "%02d", i);
      graphics_draw_text(ctx, buf, s_font_label,
        GRect(cx - half_mid - n - 4 + LABEL_INK_R, ly, n + 4, lh),   // ink ends exactly at cx - half_mid
        GTextOverflowModeWordWrap, GTextAlignmentRight, NULL);
    }
    graphics_context_set_text_color(ctx, pal.mdig);
    for (int i = 0; i <= 12; i += label_step) {
      int ty = bar_bot - slot_h * i;
      int ly = ty - lh / 2 - LABEL_DY;
      if (!grads || ty < grad_top - 1) continue;
      snprintf(buf, sizeof(buf), "%02d", i * 5);
      graphics_draw_text(ctx, buf, s_font_label,
        GRect(cx + half_mid - LABEL_INK_L, ly, n + 4, lh),          // ink starts exactly at cx + half_mid
        GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
    }
  }

  // 5. Date
  graphics_context_set_text_color(ctx, pal.date);
  graphics_draw_text(ctx, s_date_buf, s_font_date,
    GRect(0, date_y, w, ROUND_DATE_BOX),
    GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}
#endif

// ============================================================
// MAIN DRAW CALLBACK
// ============================================================
// Clears to the background color, then hands off to the layout for this
// screen shape.
static void draw_layer(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  int w = bounds.size.w, h = bounds.size.h;
  Pal pal = prv_pal();
  graphics_context_set_fill_color(ctx, pal.bg);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);
#if defined(PBL_ROUND)
  draw_round(ctx, w, h, layer_get_unobstructed_bounds(layer).size.h);
#else
  draw_rect(ctx, w, h, layer_get_unobstructed_bounds(layer).size.h);
#endif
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
#if DEBUG_FIXED_DATE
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

// Settings from the phone. The config page sends all 17 keys on Save, and
// index.js resends the saved set each time the face starts with the phone
// connected. A key that is missing leaves its current value. The message keys
// are generated from appKeys in appinfo.json; never renumber them.
//
// The resend on every start usually carries exactly what is already saved, so
// the settings are written to flash only when something actually changed
// (2026-12-09). Flash has a limited number of writes; there is no reason to
// spend one per launch.
// True if two settings blocks hold the same bytes. A plain loop because the
// Pebble SDK doesn't export memcmp (it links, then fails at the last step).
static bool prv_settings_equal(const BarSettings *a, const BarSettings *b) {
  const uint8_t *pa = (const uint8_t *)a, *pb = (const uint8_t *)b;
  for (size_t i = 0; i < sizeof(BarSettings); i++) if (pa[i] != pb[i]) return false;
  return true;
}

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

static void prv_launch_start(void) {
  s_launch_ms = 0;
  s_launch_on = true;
#if DEBUG_LAUNCH_TAP
  accel_tap_service_subscribe(prv_launch_tap);
#else
  time_ms(&s_launch_sec0, &s_launch_ms0);
  s_launch_timer = app_timer_register(LAUNCH_FRAME_MS, prv_launch_step, NULL);
  if (!s_launch_timer) s_launch_on = false;   // no timer: show the finished face rather than the first frame
#endif
}

static void prv_launch_stop(void) {
  if (s_launch_timer) { app_timer_cancel(s_launch_timer); s_launch_timer = NULL; }
  s_launch_on = false;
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
  // Inbox: the 17 small integer tuples of a full Save need about 190 bytes; 256 leaves room.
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
