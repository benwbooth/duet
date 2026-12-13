#include "ben_common.hpp"

DuetTheme ui_theme__dark() {
  BEN_TRACE_FN("ui_theme__dark", "src/ui_theme.ben", 23);
  BEN_TRACE_LINE(24);
  return DuetTheme{true, ui__rgb(static_cast<int64_t>(21LL), static_cast<int64_t>(18LL), static_cast<int64_t>(15LL)), ui__rgb(static_cast<int64_t>(27LL), static_cast<int64_t>(23LL), static_cast<int64_t>(19LL)), ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(17LL)), ui__rgb(static_cast<int64_t>(33LL), static_cast<int64_t>(28LL), static_cast<int64_t>(23LL)), ui__rgb(static_cast<int64_t>(44LL), static_cast<int64_t>(38LL), static_cast<int64_t>(32LL)), ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(49LL), static_cast<int64_t>(41LL)), ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(230LL), static_cast<int64_t>(218LL)), ui__rgb(static_cast<int64_t>(165LL), static_cast<int64_t>(151LL), static_cast<int64_t>(138LL)), ui__rgb(static_cast<int64_t>(227LL), static_cast<int64_t>(162LL), static_cast<int64_t>(106LL)), ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(42LL), static_cast<int64_t>(29LL)), ui__rgb(static_cast<int64_t>(29LL), static_cast<int64_t>(20LL), static_cast<int64_t>(13LL)), ui__rgb(static_cast<int64_t>(124LL), static_cast<int64_t>(196LL), static_cast<int64_t>(151LL)), ui__rgb(static_cast<int64_t>(31LL), static_cast<int64_t>(51LL), static_cast<int64_t>(39LL)), ui__rgb(static_cast<int64_t>(77LL), static_cast<int64_t>(60LL), static_cast<int64_t>(20LL)), ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(36LL), static_cast<int64_t>(58LL)), ui__rgb(static_cast<int64_t>(208LL), static_cast<int64_t>(175LL), static_cast<int64_t>(235LL))};
}

DuetTheme ui_theme__light() {
  BEN_TRACE_FN("ui_theme__light", "src/ui_theme.ben", 44);
  BEN_TRACE_LINE(45);
  return DuetTheme{false, ui__rgb(static_cast<int64_t>(247LL), static_cast<int64_t>(242LL), static_cast<int64_t>(234LL)), ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(231LL), static_cast<int64_t>(218LL)), ui__rgb(static_cast<int64_t>(244LL), static_cast<int64_t>(237LL), static_cast<int64_t>(226LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(252LL), static_cast<int64_t>(247LL)), ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(233LL), static_cast<int64_t>(220LL)), ui__rgb(static_cast<int64_t>(220LL), static_cast<int64_t>(208LL), static_cast<int64_t>(190LL)), ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(35LL), static_cast<int64_t>(29LL)), ui__rgb(static_cast<int64_t>(118LL), static_cast<int64_t>(106LL), static_cast<int64_t>(94LL)), ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(90LL), static_cast<int64_t>(44LL)), ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(224LL), static_cast<int64_t>(204LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(250LL), static_cast<int64_t>(243LL)), ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(118LL), static_cast<int64_t>(76LL)), ui__rgb(static_cast<int64_t>(218LL), static_cast<int64_t>(238LL), static_cast<int64_t>(223LL)), ui__rgb(static_cast<int64_t>(252LL), static_cast<int64_t>(226LL), static_cast<int64_t>(155LL)), ui__rgb(static_cast<int64_t>(236LL), static_cast<int64_t>(225LL), static_cast<int64_t>(248LL)), ui__rgb(static_cast<int64_t>(112LL), static_cast<int64_t>(66LL), static_cast<int64_t>(156LL))};
}

DuetTheme ui_theme__for_mode(bool is_dark) {
  BEN_TRACE_FN("ui_theme__for_mode", "src/ui_theme.ben", 65);
  BEN_TRACE_LINE(66);
  if (is_dark) {
    return ui_theme__dark();
  }
  BEN_TRACE_LINE(68);
  return ui_theme__light();
}

Theme ui_theme__ui_theme_for(bool is_dark) {
  BEN_TRACE_FN("ui_theme__ui_theme_for", "src/ui_theme.ben", 70);
  BEN_TRACE_LINE(71);
  if (is_dark) {
    auto th = ui__hearth_dark();
    th.bg = ui__rgb(static_cast<int64_t>(21LL), static_cast<int64_t>(18LL), static_cast<int64_t>(15LL));
    th.surface = ui__rgb(static_cast<int64_t>(33LL), static_cast<int64_t>(28LL), static_cast<int64_t>(23LL));
    th.panel = ui__rgb(static_cast<int64_t>(44LL), static_cast<int64_t>(38LL), static_cast<int64_t>(32LL));
    th.accent = ui__rgb(static_cast<int64_t>(227LL), static_cast<int64_t>(162LL), static_cast<int64_t>(106LL));
    th.text = ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(230LL), static_cast<int64_t>(218LL));
    th.muted = ui__rgb(static_cast<int64_t>(165LL), static_cast<int64_t>(151LL), static_cast<int64_t>(138LL));
    th.border = ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(49LL), static_cast<int64_t>(41LL));
    return th;
  }
  BEN_TRACE_LINE(81);
  auto lth = ui__hearth_light();
  BEN_TRACE_LINE(82);
  lth.bg = ui__rgb(static_cast<int64_t>(247LL), static_cast<int64_t>(242LL), static_cast<int64_t>(234LL));
  BEN_TRACE_LINE(83);
  lth.surface = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(252LL), static_cast<int64_t>(247LL));
  BEN_TRACE_LINE(84);
  lth.panel = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(233LL), static_cast<int64_t>(220LL));
  BEN_TRACE_LINE(85);
  lth.accent = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(90LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(86);
  lth.text = ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(35LL), static_cast<int64_t>(29LL));
  BEN_TRACE_LINE(87);
  lth.muted = ui__rgb(static_cast<int64_t>(118LL), static_cast<int64_t>(106LL), static_cast<int64_t>(94LL));
  BEN_TRACE_LINE(88);
  lth.border = ui__rgb(static_cast<int64_t>(220LL), static_cast<int64_t>(208LL), static_cast<int64_t>(190LL));
  BEN_TRACE_LINE(89);
  return lth;
}

Color ui_theme__cover_bg(int64_t hue) {
  BEN_TRACE_FN("ui_theme__cover_bg", "src/ui_theme.ben", 92);
  BEN_TRACE_LINE(93);
  auto h = (hue % static_cast<int64_t>(360LL));
  BEN_TRACE_LINE(94);
  if ((h < static_cast<int64_t>(45LL))) {
    return ui__rgb(static_cast<int64_t>(112LL), static_cast<int64_t>(64LL), static_cast<int64_t>(42LL));
  }
  BEN_TRACE_LINE(96);
  if ((h < static_cast<int64_t>(90LL))) {
    return ui__rgb(static_cast<int64_t>(98LL), static_cast<int64_t>(78LL), static_cast<int64_t>(38LL));
  }
  BEN_TRACE_LINE(98);
  if ((h < static_cast<int64_t>(135LL))) {
    return ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(88LL), static_cast<int64_t>(58LL));
  }
  BEN_TRACE_LINE(100);
  if ((h < static_cast<int64_t>(180LL))) {
    return ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(86LL), static_cast<int64_t>(92LL));
  }
  BEN_TRACE_LINE(102);
  if ((h < static_cast<int64_t>(225LL))) {
    return ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(72LL), static_cast<int64_t>(110LL));
  }
  BEN_TRACE_LINE(104);
  if ((h < static_cast<int64_t>(270LL))) {
    return ui__rgb(static_cast<int64_t>(68LL), static_cast<int64_t>(58LL), static_cast<int64_t>(106LL));
  }
  BEN_TRACE_LINE(106);
  if ((h < static_cast<int64_t>(315LL))) {
    return ui__rgb(static_cast<int64_t>(98LL), static_cast<int64_t>(54LL), static_cast<int64_t>(84LL));
  }
  BEN_TRACE_LINE(108);
  return ui__rgb(static_cast<int64_t>(108LL), static_cast<int64_t>(50LL), static_cast<int64_t>(56LL));
}

Color ui_theme__cover_spine(int64_t hue) {
  BEN_TRACE_FN("ui_theme__cover_spine", "src/ui_theme.ben", 110);
  BEN_TRACE_LINE(111);
  auto c = ui_theme__cover_bg(hue);
  BEN_TRACE_LINE(112);
  auto r = (c.r - static_cast<int64_t>(22LL));
  BEN_TRACE_LINE(113);
  auto g = (c.g - static_cast<int64_t>(22LL));
  BEN_TRACE_LINE(114);
  auto b = (c.b - static_cast<int64_t>(22LL));
  BEN_TRACE_LINE(115);
  if ((r < static_cast<int64_t>(12LL))) {
    r = static_cast<int64_t>(12LL);
  }
  BEN_TRACE_LINE(117);
  if ((g < static_cast<int64_t>(12LL))) {
    g = static_cast<int64_t>(12LL);
  }
  BEN_TRACE_LINE(119);
  if ((b < static_cast<int64_t>(12LL))) {
    b = static_cast<int64_t>(12LL);
  }
  BEN_TRACE_LINE(121);
  return ui__rgb(r, g, b);
}

