/* Small in-game menu for this fork: FPS limit and FPS counter. Uses the drawing code from menu_logic.h. */
#pragma once

#define GK_CFG_PATH "/data/lpz/mihawk40.cfg"
static const int GK_LIMITS[] = {80, 70, 60, 50, 40};   /* frames on screen; real frames are half */
#define GK_NLIMITS ((int)(sizeof GK_LIMITS / sizeof GK_LIMITS[0]))
enum { GK_IT_LIMIT, GK_IT_COUNTER, GK_IT_CLOSE, GK_NITEMS };
static int g_limit_idx;

static void gk_cfg_load(void) {
  g_limit_idx = 0;
  g_set.fps = 1;
  g_set.c_menu = g_set.c_fg = 0;   /* one shortcut only: L1+R1+Right */
  FILE *c = fopen(GK_CFG_PATH, "r");
  if (!c) return;
  char l[64]; int v;
  while (fgets(l, sizeof l, c)) {
    if (cfg_int(l, "fps_limit", &v)) for (int i = 0; i < GK_NLIMITS; i++) if (GK_LIMITS[i] == v) g_limit_idx = i;
    if (cfg_int(l, "fps_counter", &v)) g_set.fps = v != 0;
  }
  fclose(c);
}
static void gk_cfg_save(void) {
  FILE *c = fopen(GK_CFG_PATH, "w");
  if (!c) return;
  fprintf(c, "fps_limit=%d\nfps_counter=%d\n", GK_LIMITS[g_limit_idx], g_set.fps);
  fclose(c);
}
static unsigned gk_real_milli(void) { return (unsigned)GK_LIMITS[g_limit_idx] * 500u; }
static uint64_t gk_cap_ticks(void) { return (uint64_t)(2000000.0 / GK_LIMITS[g_limit_idx] * g_tsc_mhz); }

static void gk_ui_push(pid_t pid) {
  char v[32];
  memset(g_ui, 0, sizeof g_ui);
  *(uint32_t *)g_ui = g_menu_open ? 1u : 0u;
  ui_line(0, 5, "  LPZ MIHAWK40");
  ui_line(1, 3, "  Frame generation settings");
  snprintf(v, sizeof v, "%d FPS", GK_LIMITS[g_limit_idx]);
  ui_item(3, g_sel == GK_IT_LIMIT, "FPS limit", v);
  snprintf(v, sizeof v, "     %d real + %d generated", GK_LIMITS[g_limit_idx] / 2, GK_LIMITS[g_limit_idx] / 2);
  ui_line(4, 6, v);
  ui_item(6, g_sel == GK_IT_COUNTER, "FPS counter", g_set.fps ? "On" : "Off");
  ui_action(8, g_sel == GK_IT_CLOSE, "Save and close");
  ui_line(13, 3, "  Open or close: L1+R1+Right");
  ui_line(14, 3, "  D-pad: select and change  -  O: close");
  kernel_proc_copyin(pid, g_ui, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, ui), sizeof g_ui);
}
static void gk_apply(pid_t pid) {
  int32_t fg = !g_menu_open;       /* frame generation pauses while the menu is open, so it does not flicker */
  uint32_t open = (uint32_t)g_menu_open;
  uint64_t cap = gk_cap_ticks();
  kernel_proc_copyin(pid, &cap, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, cap_ticks), sizeof cap);
  kernel_proc_copyin(pid, &fg, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, fg_on), sizeof fg);
  kernel_proc_copyin(pid, &open, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, menu_open), sizeof open);
}
static void gk_menu_tick(pid_t pid, uint32_t b, uint64_t now_ms, FILE *log) {
  static uint32_t prev;
  static uint64_t hold;
  static int fired;
  const uint32_t combo = COMBOS[0].mask;
  uint32_t pressed = b & ~prev;
  int changed = 0;
  prev = b;
  if ((b & combo) == combo) { if (!hold) hold = now_ms; }
  else hold = 0;
  if (!(b & combo)) fired = 0;
  if (!fired && hold && now_ms - hold >= 400) {
    fired = 1; g_menu_open = !g_menu_open; g_sel = 0; changed = 1;
  } else if (g_menu_open && !(b & (BT_L1 | BT_R1))) {
    if (pressed & BT_UP) { g_sel = (g_sel + GK_NITEMS - 1) % GK_NITEMS; changed = 1; }
    if (pressed & BT_DOWN) { g_sel = (g_sel + 1) % GK_NITEMS; changed = 1; }
    int d = (pressed & (BT_RIGHT | BT_CROSS)) ? 1 : (pressed & BT_LEFT) ? -1 : 0;
    if (d && g_sel == GK_IT_LIMIT) { g_limit_idx = (g_limit_idx + GK_NLIMITS + d) % GK_NLIMITS; changed = 1; }
    if (d && g_sel == GK_IT_COUNTER) { g_set.fps = !g_set.fps; changed = 1; }
    if ((pressed & BT_CIRCLE) || ((pressed & BT_CROSS) && g_sel == GK_IT_CLOSE)) { g_menu_open = 0; changed = 1; }
  }
  if (!changed) return;
  if (!g_menu_open) {
    gk_cfg_save();
    if (log) fprintf(log, "menu closed: fps_limit=%d fps_counter=%d\n", GK_LIMITS[g_limit_idx], g_set.fps);
  }
  gk_ui_push(pid);
  gk_apply(pid);
}
