# Glyph-width probe (diagnostic, never run)

**Date:** 2026-10-14. **Status:** written, never built or run; not in `src/`.

## What it was for

While designing the unit-based horizontal layout (v2.25–v2.27), Sterling asked for the width of the label digits. Nothing in the development workspace could render Pebble's system fonts, so this probe was written to log the widths from the watch itself. Sterling measured the widths from simulator screenshots instead (2026-10-14): "00" is 11 px wide in Gothic 14 Bold (144×168 screens and chalk) and 14 px in Gothic 18 Bold (emery and gabbro). Those values became `NUM_PX`.

Keep this if the digits' font or size ever changes, or to check `NUM_PX` against the watch.

## Caveat

`graphics_text_layout_get_content_size()` returns the text's **advance** width (the box the text occupies), which can be wider than the **ink** Sterling measured. A later measurement for another face gives Gothic 18 Bold digits an advance of 8 px each, so "00" is 16 px of advance against 14 px of ink. `NUM_PX` is deliberately the ink width; the right-aligned hour digits end at the box edge, and their ink sits a pixel or so inside it.

## How it differs from main

Based on internal v2.24 (`main.c` at commit `633db63`). The only change was the block below, added in `init()` right after the fonts are loaded and before the window is created, plus a version label in the header. Output appears in the app log (CloudPebble's log view or `pebble logs`).

```c
  // WIDTH PROBE (diagnostic): log the rendered width of each digit and of every label string.
  {
    char b[4];
    char line[96];
    int n = 0;
    for (int d = 0; d <= 9; d++) {
      snprintf(b, sizeof(b), "%d", d);
      GSize z = graphics_text_layout_get_content_size(b, s_font_label,
                  GRect(0, 0, 100, 40), GTextOverflowModeWordWrap, GTextAlignmentLeft);
      n += snprintf(line + n, sizeof(line) - n, "%d=%d ", d, z.w);
    }
    APP_LOG(APP_LOG_LEVEL_INFO, "digit widths: %s", line);
    n = 0;
    for (int v = 0; v <= 60; v += 5) {
      snprintf(b, sizeof(b), "%02d", v);
      GSize z = graphics_text_layout_get_content_size(b, s_font_label,
                  GRect(0, 0, 100, 40), GTextOverflowModeWordWrap, GTextAlignmentLeft);
      n += snprintf(line + n, sizeof(line) - n, "%02d=%d ", v, z.w);
      if (n > 70) { APP_LOG(APP_LOG_LEVEL_INFO, "minute labels: %s", line); n = 0; line[0] = 0; }
    }
    if (n) APP_LOG(APP_LOG_LEVEL_INFO, "minute labels: %s", line);
    GSize z24 = graphics_text_layout_get_content_size("00", s_font_label,
                  GRect(0, 0, 100, 40), GTextOverflowModeWordWrap, GTextAlignmentLeft);
    GSize z11 = graphics_text_layout_get_content_size("11", s_font_label,
                  GRect(0, 0, 100, 40), GTextOverflowModeWordWrap, GTextAlignmentLeft);
    APP_LOG(APP_LOG_LEVEL_INFO, "00=%d 11=%d line height=%d", z24.w, z11.w, z24.h);
  }
```

To use it today, paste the block into `init()` in `src/main.c` after `s_font_date` is set, build, run, read the log, then remove it.
