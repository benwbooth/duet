#include "ben_common.hpp"

DuetApp ui_app__app_new(const ben::String& data_dir) {
  BEN_TRACE_FN("ui_app__app_new", "src/ui_app.ben", 47);
  BEN_TRACE_LINE(48);
  auto dbh = db__open_db(data_dir);
  BEN_TRACE_LINE(49);
  db__seed_starter_library(dbh);
  BEN_TRACE_LINE(50);
  auto settings = db__load_settings(dbh);
  BEN_TRACE_LINE(51);
  auto works = db__list_works(dbh);
  BEN_TRACE_LINE(52);
  int64_t first_id = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(53);
  if ((!works.empty())) {
    first_id = ben::get_idx<0>(works).id;
  }
  BEN_TRACE_LINE(55);
  auto detail = db__get_work_detail(dbh, first_id);
  BEN_TRACE_LINE(56);
  auto hits = library__discover_catalog(ben::String(""), settings);
  BEN_TRACE_LINE(57);
  auto jobs = db__list_jobs(dbh);
  BEN_TRACE_LINE(58);
  auto downloads = db__list_downloads(dbh);
  BEN_TRACE_LINE(59);
  auto shows = db__list_shows(dbh);
  BEN_TRACE_LINE(60);
  auto episodes = db__list_episodes(dbh);
  BEN_TRACE_LINE(61);
  auto briefing = library__daily_briefing_segments();
  BEN_TRACE_LINE(62);
  return DuetApp{ben::move(dbh), ben::move(settings), ben::move(works), detail, ben::move(jobs), ben::move(downloads), ben::move(shows), ben::move(episodes), ben::move(briefing), ben::move(hits), ben::String("library"), ben::String("all"), ben::String("shelf"), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String("Ask anything about the book so far without spoilers, or tap a quick prompt below."), ben::String(""), detail.position.chapter, detail.position.sentence, ben::String("read-audiobook"), false, detail.position.seconds, static_cast<int64_t>(100LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ben::String(""), false, ben::String(""), false};
}

ben::Array<WorkSummary> ui_app___filtered_works(const DuetApp& app) {
  BEN_TRACE_FN("ui_app___filtered_works", "src/ui_app.ben", 97);
  BEN_TRACE_LINE(98);
  auto q = models__to_lower(app.lib_search.trim());
  BEN_TRACE_LINE(99);
  ben::Array<WorkSummary> out;
  BEN_TRACE_LINE(100);
  { auto __ben_iter = app.works;
  for (const auto& w : __ben_iter) {
    auto ok = true;
    if (((app.lib_filter == ben::String("ebooks")) && (!w.has_ebook))) {
      ok = false;
    } else {
      if (((app.lib_filter == ben::String("audiobooks")) && (!w.has_audiobook))) {
        ok = false;
      } else {
        if (((app.lib_filter == ben::String("sync")) && (!w.has_sync))) {
          ok = false;
        }
      }
    }
    if ((ok && (!q.empty()))) {
      auto tl = models__to_lower(w.title);
      auto al = models__to_lower(w.author);
      auto sl = models__to_lower(w.series);
      if ((((!ben::contains_any(tl, q)) && (!ben::contains_any(al, q))) && (!ben::contains_any(sl, q)))) {
        ok = false;
      }
    }
    if (ok) {
      out.push_back(w);
    }
  } }
  BEN_TRACE_LINE(116);
  return out;
}

El ui_app___nav_tab(const DuetApp& app, const DuetTheme& th, const ben::String& key, const ben::String& label, const ben::String& badge) {
  BEN_TRACE_FN("ui_app___nav_tab", "src/ui_app.ben", 118);
  BEN_TRACE_LINE(119);
  auto active = ((app.view == key) || ((key == ben::String("library")) && (app.view == ben::String("work"))));
  BEN_TRACE_LINE(120);
  auto bg = th.sidebar_bg;
  BEN_TRACE_LINE(121);
  auto fg = th.fg_muted;
  BEN_TRACE_LINE(122);
  if (active) {
    bg = th.card_bg;
    fg = th.fg;
  }
  BEN_TRACE_LINE(125);
  ben::Array<El> row_children = [&]() { auto _v0 = ui__Label(label, static_cast<int64_t>(13LL), active, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, (ben::String("nav:") + ben::to_str(key))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(128);
  if ((!badge.empty())) {
    row_children.push_back(ui__Button(badge, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(7LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent, true, th.accent_fg, (ben::String("nav:") + ben::to_str(key))));
  }
  BEN_TRACE_LINE(130);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), true, bg, (ben::String("nav:") + ben::to_str(key)), row_children);
}

El ui_app___sidebar(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___sidebar", "src/ui_app.ben", 132);
  BEN_TRACE_LINE(133);
  int64_t active_dl = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(134);
  { auto __ben_iter = app.downloads;
  for (const auto& d : __ben_iter) {
    if ((d.state == ben::String("downloading"))) {
      active_dl += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(137);
  int64_t active_jobs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(138);
  { auto __ben_iter = app.jobs;
  for (const auto& j : __ben_iter) {
    if (((ben::RsValue::field_or_status(j) == ben::String("running")) || (ben::RsValue::field_or_status(j) == ben::String("queued")))) {
      active_jobs += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(141);
  auto job_badge = ben::String("");
  BEN_TRACE_LINE(142);
  if ((active_jobs > static_cast<int64_t>(0LL))) {
    job_badge = ben::to_str(active_jobs);
  }
  BEN_TRACE_LINE(144);
  auto dl_label = ben::String("Downloads");
  BEN_TRACE_LINE(145);
  if ((active_dl > static_cast<int64_t>(0LL))) {
    dl_label = (ben::String("Downloads (") + ben::to_str(active_dl) + ben::String(")"));
  }
  BEN_TRACE_LINE(148);
  auto theme_lbl = ben::String("Cream Paper");
  BEN_TRACE_LINE(149);
  if ((!app.settings.dark_ui)) {
    theme_lbl = ben::String("Lamp-lit Study");
  }
  BEN_TRACE_LINE(152);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(216LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar_bg, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("d"), static_cast<int64_t>(30LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(9LL), static_cast<int64_t>(16LL), true, false, true, true, th.accent, true, th.accent_fg, ben::String("nav:library")), ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("duet"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Ebooks & Audio"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))))), ui__Spacer(static_cast<int64_t>(0LL)), ui__Divider(), ui_app___nav_tab(app, th, ben::String("library"), ben::String("Library"), ben::String("")), ui_app___nav_tab(app, th, ben::String("reader"), ben::String("Reader"), ben::String("")), ui_app___nav_tab(app, th, ben::String("discover"), ben::String("Discover"), ben::String("")), ui_app___nav_tab(app, th, ben::String("podcasts"), ben::String("Podcasts"), ben::String("")), ui_app___nav_tab(app, th, ben::String("briefing"), ben::String("Briefing"), ben::String("")), ui_app___nav_tab(app, th, ben::String("jobs"), ben::String("Jobs"), job_badge), ui_app___nav_tab(app, th, ben::String("settings"), ben::String("Settings"), ben::String("")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Divider(), ui__Button(dl_label, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(10LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("nav:jobs")), ui__Button(theme_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.card_bg, true, th.fg_muted, ben::String("action:toggle_theme"))));
}

El ui_app___cover_widget(const ben::String& title, const ben::String& author, int64_t hue, int64_t w, int64_t h, const ben::String& action) {
  BEN_TRACE_FN("ui_app___cover_widget", "src/ui_app.ben", 175);
  BEN_TRACE_LINE(176);
  auto bg = ui_theme__cover_bg(hue);
  BEN_TRACE_LINE(177);
  auto spine = ui_theme__cover_spine(hue);
  BEN_TRACE_LINE(178);
  if ((w < static_cast<int64_t>(100LL))) {
    auto init = ben::String("D");
    if ((!title.empty())) {
      init = ben::ben_slice(title, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
    }
    return ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), w, h, static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), bg, spine, action, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), h, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), h, static_cast<int64_t>(0LL), true, spine, {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(init, static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(248LL), static_cast<int64_t>(242LL), static_cast<int64_t>(232LL)), action), ui__Label(title, static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(214LL), static_cast<int64_t>(200LL)), action), ui__Spacer(static_cast<int64_t>(1LL)))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(193);
  return ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), w, h, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), bg, spine, action, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), h, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), h, static_cast<int64_t>(0LL), true, spine, {}), ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__WrapLabel(title, static_cast<int64_t>(12LL), true, ui__rgb(static_cast<int64_t>(248LL), static_cast<int64_t>(242LL), static_cast<int64_t>(232LL))), ui__Label(author, static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(215LL), static_cast<int64_t>(204LL), static_cast<int64_t>(190LL)), ben::String("")), ui__Spacer(static_cast<int64_t>(1LL)))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_app___pri_btn(const ben::String& text, int64_t height, int64_t pad, int64_t radius, int64_t size, const ben::String& action, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___pri_btn", "src/ui_app.ben", 205);
  BEN_TRACE_LINE(206);
  return ui__Button(text, static_cast<int64_t>(0LL), height, pad, radius, size, true, false, true, true, th.accent, true, th.accent_fg, action);
}

El ui_app___chip_btn(const ben::String& text, bool active, const ben::String& action, const DuetTheme& th, const Color& alt_bg) {
  BEN_TRACE_FN("ui_app___chip_btn", "src/ui_app.ben", 208);
  BEN_TRACE_LINE(209);
  if (active) {
    return ui__Button(text, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.accent, true, th.accent_fg, action);
  }
  BEN_TRACE_LINE(211);
  return ui__Button(text, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, alt_bg, true, th.fg_muted, action);
}

El ui_app___badge_row(const WorkSummary& w, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___badge_row", "src/ui_app.ben", 213);
  BEN_TRACE_LINE(214);
  ben::Array<El> pills;
  BEN_TRACE_LINE(215);
  if (w.has_ebook) {
    pills.push_back(ui__Button(ben::String("Ebook"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(7LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), true, false, true, true, th.accent_soft, true, th.accent, (ben::String("work:") + ben::to_str(w.id))));
  }
  BEN_TRACE_LINE(217);
  if (w.has_audiobook) {
    pills.push_back(ui__Button(ben::String("Audio"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(7LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), true, false, true, true, th.surface_2, true, th.fg, (ben::String("work:") + ben::to_str(w.id))));
  }
  BEN_TRACE_LINE(219);
  if (w.has_sync) {
    pills.push_back(ui__Button(ben::String("Synced"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(7LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), true, false, true, true, th.good_soft, true, th.good, (ben::String("work:") + ben::to_str(w.id))));
  } else {
    if (w.has_cast) {
      pills.push_back(ui__Button(ben::String("AI cast"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(7LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), true, false, true, true, th.ai_bg, true, th.ai_fg, (ben::String("work:") + ben::to_str(w.id))));
    }
  }
  BEN_TRACE_LINE(223);
  return ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), pills);
}

El ui_app___book_card(const WorkSummary& w, const DuetTheme& th, int64_t card_w) {
  BEN_TRACE_FN("ui_app___book_card", "src/ui_app.ben", 225);
  BEN_TRACE_LINE(226);
  auto byline = w.author;
  BEN_TRACE_LINE(227);
  if ((w.year > static_cast<int64_t>(0LL))) {
    if ((!byline.empty())) {
      byline = (ben::to_str(w.author) + ben::String(" · ") + ben::to_str(w.year));
    } else {
      byline = ben::to_str(w.year);
    }
  }
  BEN_TRACE_LINE(232);
  ben::Array<El> kids = ben::make_arr_or_tup(ui_app___cover_widget(w.title, w.author, w.cover_hue, (card_w - static_cast<int64_t>(20LL)), static_cast<int64_t>(170LL), (ben::String("work:") + ben::to_str(w.id))), ui__Label(w.title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, (ben::String("work:") + ben::to_str(w.id))), ui__Label(byline, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, (ben::String("work:") + ben::to_str(w.id))), ui_app___badge_row(w, th));
  BEN_TRACE_LINE(238);
  if ((w.progress_pct > static_cast<int64_t>(0LL))) {
    kids.push_back(ui__Progress(w.progress_pct, static_cast<int64_t>(5LL)));
  }
  BEN_TRACE_LINE(240);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), card_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, (ben::String("work:") + ben::to_str(w.id)), kids);
}

ben::Array<El> ui_app___library_view(const DuetApp& app, const DuetTheme& th, int64_t content_w) {
  BEN_TRACE_FN("ui_app___library_view", "src/ui_app.ben", 242);
  BEN_TRACE_LINE(243);
  ben::Array<El> items;
  BEN_TRACE_LINE(244);
  auto filtered = ui_app___filtered_works(app);
  BEN_TRACE_LINE(245);
  auto count_txt = (ben::to_str(__ben_field_or_len(app.works)) + ben::String(" books"));
  BEN_TRACE_LINE(246);
  if ((__ben_field_or_len(app.works) == static_cast<int64_t>(1LL))) {
    count_txt = ben::String("1 book");
  }
  BEN_TRACE_LINE(249);
  items.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Library"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(count_txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__TextField(app.lib_search, ben::String("Filter title, author, series..."), (app.focus_field == ben::String("lib_search")), static_cast<int64_t>(240LL), ben::String("focus:lib_search"), ben::String(""), static_cast<int64_t>(0LL)), ui_app___pri_btn(ben::String("Scan folders"), static_cast<int64_t>(32LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("action:scan"), th))));
  BEN_TRACE_LINE(259);
  ben::Array<WorkSummary> reading;
  BEN_TRACE_LINE(260);
  { auto __ben_iter = app.works;
  for (const auto& w : __ben_iter) {
    if (((w.progress_pct > static_cast<int64_t>(0LL)) && (w.progress_pct < static_cast<int64_t>(100LL)))) {
      reading.push_back(w);
    }
  } }
  BEN_TRACE_LINE(263);
  if ((((!reading.empty()) && app.lib_search.empty()) && (app.lib_filter == ben::String("all")))) {
    items.push_back(ui__Label(ben::String("Continue"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
    ben::Array<El> cont_cards;
    int64_t ci = static_cast<int64_t>(0LL);
    { auto __ben_iter = reading;
    for (const auto& rw : __ben_iter) {
      if ((ci >= static_cast<int64_t>(3LL))) {
        break;
      }
      cont_cards.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(10LL), static_cast<int64_t>(285LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, (ben::String("read:") + ben::to_str(rw.id)), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___cover_widget(rw.title, rw.author, rw.cover_hue, static_cast<int64_t>(72LL), static_cast<int64_t>(98LL), (ben::String("read:") + ben::to_str(rw.id))), ui__Column(static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(rw.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, (ben::String("read:") + ben::to_str(rw.id))), ui__Label(rw.author, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Progress(rw.progress_pct, static_cast<int64_t>(5LL)), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(rw.progress_pct) + ben::String("%")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui_app___pri_btn(ben::String("Resume"), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), (ben::String("read:") + ben::to_str(rw.id)), th))))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
      ci += static_cast<int64_t>(1LL);
    } }
    items.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), cont_cards));
  }
  BEN_TRACE_LINE(288);
  items.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("All books"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui_app___chip_btn(ben::String("Shelf"), (app.lib_layout == ben::String("shelf")), ben::String("layout:shelf"), th, th.surface_2), ui_app___chip_btn(ben::String("Grid"), (app.lib_layout == ben::String("grid")), ben::String("layout:grid"), th, th.surface_2), ui_app___chip_btn(ben::String("List"), (app.lib_layout == ben::String("list")), ben::String("layout:list"), th, th.surface_2), ui__Spacer(static_cast<int64_t>(0LL)), ui_app___chip_btn(ben::String("All"), (app.lib_filter == ben::String("all")), ben::String("filter:all"), th, th.card_bg), ui_app___chip_btn(ben::String("Ebooks"), (app.lib_filter == ben::String("ebooks")), ben::String("filter:ebooks"), th, th.card_bg), ui_app___chip_btn(ben::String("Audiobooks"), (app.lib_filter == ben::String("audiobooks")), ben::String("filter:audiobooks"), th, th.card_bg), ui_app___chip_btn(ben::String("Synced"), (app.lib_filter == ben::String("sync")), ben::String("filter:sync"), th, th.card_bg))));
  BEN_TRACE_LINE(300);
  if (filtered.empty()) {
    items.push_back(ui__Card(static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("No matching books"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Add your ebook or audiobook folders in Settings, or search free classics in Discover."), static_cast<int64_t>(13LL), false, th.fg_muted), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___pri_btn(ben::String("Open Settings"), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), ben::String("nav:settings"), th), ui__Button(ben::String("Browse Discover"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("nav:discover")))))));
    return items;
  }
  BEN_TRACE_LINE(311);
  if ((app.lib_layout == ben::String("list"))) {
    { auto __ben_iter = filtered;
    for (const auto& w : __ben_iter) {
      auto pct_txt = ben::String("");
      if ((w.progress_pct > static_cast<int64_t>(0LL))) {
        pct_txt = (ben::to_str(w.progress_pct) + ben::String("%"));
      }
      items.push_back(ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.card_bg, th.border, (ben::String("work:") + ben::to_str(w.id)), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(60LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___cover_widget(w.title, w.author, w.cover_hue, static_cast<int64_t>(42LL), static_cast<int64_t>(58LL), (ben::String("work:") + ben::to_str(w.id))), ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(w.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, (ben::String("work:") + ben::to_str(w.id))), ui__Label(w.author, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui_app___badge_row(w, th))), ui__Label(pct_txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(44LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_muted, ben::String("")), ui_app___pri_btn(ben::String("Open"), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), (ben::String("read:") + ben::to_str(w.id)), th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    } }
  } else {
    auto cols = ((content_w - static_cast<int64_t>(44LL)) / static_cast<int64_t>(212LL));
    if ((cols < static_cast<int64_t>(2LL))) {
      cols = static_cast<int64_t>(2LL);
    }
    if ((cols > static_cast<int64_t>(4LL))) {
      cols = static_cast<int64_t>(4LL);
    }
    auto card_w = (((content_w - static_cast<int64_t>(44LL)) - ((cols - static_cast<int64_t>(1LL)) * static_cast<int64_t>(14LL))) / cols);
    int64_t idx = static_cast<int64_t>(0LL);
    while ((idx < __ben_field_or_len(filtered))) {
      ben::Array<El> row_cards;
      int64_t c = static_cast<int64_t>(0LL);
      while (((c < cols) && (idx < __ben_field_or_len(filtered)))) {
        row_cards.push_back(ui_app___book_card(filtered[idx], th, card_w));
        c += static_cast<int64_t>(1LL);
        idx += static_cast<int64_t>(1LL);
      }
      items.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_cards));
      if ((app.lib_layout == ben::String("shelf"))) {
        items.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), true, ui__rgb(static_cast<int64_t>(78LL), static_cast<int64_t>(52LL), static_cast<int64_t>(34LL)), ben::String(""), {}));
      }
    }
  }
  BEN_TRACE_LINE(346);
  return items;
}

ben::Array<El> ui_app___work_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___work_view", "src/ui_app.ben", 348);
  BEN_TRACE_LINE(349);
  auto w = app.selected_work;
  BEN_TRACE_LINE(350);
  auto s = w.summary;
  BEN_TRACE_LINE(351);
  ben::Array<El> items;
  BEN_TRACE_LINE(352);
  items.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("< Back to Library"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.card_bg, true, th.fg, ben::String("nav:library")), ui__Spacer(static_cast<int64_t>(1LL)))));
  BEN_TRACE_LINE(357);
  auto meta = s.author;
  BEN_TRACE_LINE(358);
  if ((s.year > static_cast<int64_t>(0LL))) {
    meta = (ben::to_str(meta) + ben::String(" · ") + ben::to_str(s.year));
  }
  BEN_TRACE_LINE(360);
  if ((w.pages > static_cast<int64_t>(0LL))) {
    meta = (ben::to_str(meta) + ben::String(" · ") + ben::to_str(w.pages) + ben::String(" pages"));
  }
  BEN_TRACE_LINE(363);
  auto primary_lbl = ben::String("Read & listen");
  BEN_TRACE_LINE(364);
  if ((s.progress_pct > static_cast<int64_t>(0LL))) {
    primary_lbl = (ben::String("Resume (") + ben::to_str(s.progress_pct) + ben::String("%)"));
  } else {
    if ((!s.has_audiobook)) {
      primary_lbl = ben::String("Read");
    } else {
      if ((!s.has_ebook)) {
        primary_lbl = ben::String("Listen");
      }
    }
  }
  BEN_TRACE_LINE(371);
  items.push_back(ui__Card(static_cast<int64_t>(18LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.card_bg, th.border, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___cover_widget(s.title, s.author, s.cover_hue, static_cast<int64_t>(150LL), static_cast<int64_t>(220LL), (ben::String("read:") + ben::to_str(s.id))), ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(s.title, static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(meta, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui_app___badge_row(s, th), ui__WrapLabel(w.description, static_cast<int64_t>(13LL), false, th.fg_muted), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___pri_btn(primary_lbl, static_cast<int64_t>(36LL), static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(13LL), (ben::String("read:") + ben::to_str(s.id)), th), ui__Button(ben::String("Start Sync Job"), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(14LL), static_cast<int64_t>(17LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, (ben::String("job:sync:") + ben::to_str(s.id))), ui__Button(ben::String("Find Edition"), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(14LL), static_cast<int64_t>(17LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, (ben::String("discover:") + ben::to_str(s.title))))))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(388);
  items.push_back(ui__Label(ben::String("Editions"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(389);
  { auto __ben_iter = w.assets;
  for (const auto& a : __ben_iter) {
    auto lbl = (ben::String("Original ") + ben::to_str(models__to_upper(a.format)));
    if (((a.kind == ben::String("audiobook")) && (a.origin == ben::String("generated")))) {
      lbl = (ben::String("Full cast (AI · ") + ben::to_str(models__to_upper(a.format)) + ben::String(")"));
    } else {
      if ((a.kind == ben::String("audiobook"))) {
        lbl = (ben::String("Original narration (") + ben::to_str(models__to_upper(a.format)) + ben::String(")"));
      }
    }
    auto detail = models__size_label(a.size_bytes);
    if ((a.duration_secs > static_cast<int64_t>(0LL))) {
      detail = (ben::to_str(models__format_time(a.duration_secs)) + ben::String(" · ") + ben::to_str(detail));
    }
    items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(lbl, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(detail, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui_app___pri_btn(ben::String("Open"), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), (ben::String("read:") + ben::to_str(s.id)), th))), ui__Label(a.path, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
  } }
  BEN_TRACE_LINE(407);
  if ((!w.cast.empty())) {
    items.push_back(ui__Label(ben::String("Full Cast Voices (AI)"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
    { auto __ben_iter = w.cast;
    for (const auto& c : __ben_iter) {
      auto role = ben::String("Character");
      if (c.is_narrator) {
        role = ben::String("Narrator");
      }
      items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(c.name, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(role, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), true, false, true, true, th.ai_bg, true, th.ai_fg, ben::String("action:ask_open")))), ui__Label((ben::to_str(c.description) + ben::String(" · voice: ") + ben::to_str(c.voice)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
    } }
  }
  BEN_TRACE_LINE(420);
  return items;
}

ben::Array<El> ui_app___reader_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___reader_view", "src/ui_app.ben", 422);
  BEN_TRACE_LINE(423);
  auto w = app.selected_work;
  BEN_TRACE_LINE(424);
  auto s = w.summary;
  BEN_TRACE_LINE(425);
  auto chapters = library__chapter_titles_for(w);
  BEN_TRACE_LINE(426);
  auto ch_idx = app.reader_chapter;
  BEN_TRACE_LINE(427);
  if ((ch_idx < static_cast<int64_t>(0LL))) {
    ch_idx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(429);
  if ((ch_idx >= __ben_field_or_len(chapters))) {
    ch_idx = (__ben_field_or_len(chapters) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(431);
  auto ch_title = chapters[ch_idx];
  BEN_TRACE_LINE(433);
  auto raw_text = library__chapter_text_for(w, ch_idx);
  BEN_TRACE_LINE(434);
  auto sents = models__split_sentences(raw_text);
  BEN_TRACE_LINE(437);
  auto page_bg = ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(20LL));
  BEN_TRACE_LINE(438);
  auto page_fg = ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(216LL), static_cast<int64_t>(204LL));
  BEN_TRACE_LINE(439);
  auto page_now = th.now_bg;
  BEN_TRACE_LINE(440);
  if ((app.settings.reader_theme == ben::String("light"))) {
    page_bg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(253LL), static_cast<int64_t>(249LL));
    page_fg = ui__rgb(static_cast<int64_t>(34LL), static_cast<int64_t>(32LL), static_cast<int64_t>(29LL));
    page_now = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(231LL), static_cast<int64_t>(163LL));
  } else {
    if ((app.settings.reader_theme == ben::String("sepia"))) {
      page_bg = ui__rgb(static_cast<int64_t>(244LL), static_cast<int64_t>(236LL), static_cast<int64_t>(216LL));
      page_fg = ui__rgb(static_cast<int64_t>(74LL), static_cast<int64_t>(59LL), static_cast<int64_t>(42LL));
      page_now = ui__rgb(static_cast<int64_t>(243LL), static_cast<int64_t>(211LL), static_cast<int64_t>(138LL));
    } else {
      if ((app.settings.reader_theme == ben::String("gray"))) {
        page_bg = ui__rgb(static_cast<int64_t>(54LL), static_cast<int64_t>(54LL), static_cast<int64_t>(58LL));
        page_fg = ui__rgb(static_cast<int64_t>(226LL), static_cast<int64_t>(226LL), static_cast<int64_t>(232LL));
        page_now = ui__rgb(static_cast<int64_t>(98LL), static_cast<int64_t>(82LL), static_cast<int64_t>(36LL));
      }
    }
  }
  BEN_TRACE_LINE(453);
  ben::Array<El> items;
  BEN_TRACE_LINE(454);
  items.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("< Library"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card_bg, true, th.fg, (ben::String("work:") + ben::to_str(s.id))), ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(s.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ch_title, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__Button(ben::String("< Prev"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("reader:prev_ch")), ui__Button(ben::String("Next >"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("reader:next_ch")), ui__Button(ben::String("Display ▾"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.card_bg, true, th.fg, ben::String("menu:display")), ui_app___pri_btn(ben::String("Ask"), static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), ben::String("action:ask_open"), th))));
  BEN_TRACE_LINE(466);
  ben::Array<El> page_children = ben::make_arr_or_tup(ui__Label(ch_title, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), page_fg, ben::String("")), ui__Divider());
  BEN_TRACE_LINE(470);
  int64_t si = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(471);
  { auto __ben_iter = sents;
  for (const auto& sent : __ben_iter) {
    auto is_now = (si == app.reader_sentence);
    auto row_bg = page_bg;
    if (is_now) {
      row_bg = page_now;
    }
    auto tag_fg = th.fg_muted;
    if (is_now) {
      tag_fg = th.accent;
    }
    page_children.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), is_now, row_bg, (ben::String("jump:") + ben::to_str(si)), ben::make_arr_or_tup(ui__Label((ben::String("[") + ben::to_str((si + static_cast<int64_t>(1LL))) + ben::String("]")), static_cast<int64_t>(11LL), is_now, false, static_cast<int64_t>(32LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), tag_fg, (ben::String("jump:") + ben::to_str(si))), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, [&]() { auto _v0 = ui__WrapLabel(sent, app.settings.reader_font_size, false, page_fg); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()))));
    si += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(486);
  items.push_back(ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), page_bg, th.border, ben::String(""), page_children));
  BEN_TRACE_LINE(487);
  return items;
}

El ui_app___reader_player_dock(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___reader_player_dock", "src/ui_app.ben", 489);
  BEN_TRACE_LINE(490);
  auto w = app.selected_work;
  BEN_TRACE_LINE(491);
  auto raw_text = library__chapter_text_for(w, app.reader_chapter);
  BEN_TRACE_LINE(492);
  auto sents = models__split_sentences(raw_text);
  BEN_TRACE_LINE(493);
  int64_t total_sec = static_cast<int64_t>(90LL);
  BEN_TRACE_LINE(494);
  if ((!w.sync_spans.empty())) {
    auto last_sp = w.sync_spans[(__ben_field_or_len(w.sync_spans) - static_cast<int64_t>(1LL))];
    if ((last_sp.end_sec > static_cast<int64_t>(0LL))) {
      total_sec = last_sp.end_sec;
    }
  }
  BEN_TRACE_LINE(498);
  auto pct = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(499);
  if ((total_sec > static_cast<int64_t>(0LL))) {
    pct = ((app.audio_secs * static_cast<int64_t>(100LL)) / total_sec);
  }
  BEN_TRACE_LINE(501);
  if ((pct > static_cast<int64_t>(100LL))) {
    pct = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(503);
  auto play_lbl = ben::String("Play");
  BEN_TRACE_LINE(504);
  if (app.audio_playing) {
    play_lbl = ben::String("Pause");
  }
  BEN_TRACE_LINE(506);
  auto rate_lbl = ben::String("1.0x");
  BEN_TRACE_LINE(507);
  if ((app.audio_rate_x100 == static_cast<int64_t>(125LL))) {
    rate_lbl = ben::String("1.25x");
  } else {
    if ((app.audio_rate_x100 == static_cast<int64_t>(150LL))) {
      rate_lbl = ben::String("1.5x");
    } else {
      if ((app.audio_rate_x100 == static_cast<int64_t>(200LL))) {
        rate_lbl = ben::String("2.0x");
      }
    }
  }
  BEN_TRACE_LINE(514);
  return ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.toolbar_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Synced Audio · Sentence ") + ben::to_str((app.reader_sentence + static_cast<int64_t>(1LL))) + ben::String(" of ") + ben::to_str(__ben_field_or_len(sents))), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label((ben::to_str(models__format_time(app.audio_secs)) + ben::String(" / ") + ben::to_str(models__format_time(total_sec))), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__Progress(pct, static_cast<int64_t>(5LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button((ben::String("Speed: ") + ben::to_str(rate_lbl)), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("player:rate")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("-15s"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("player:back15")), ui_app___pri_btn(play_lbl, static_cast<int64_t>(32LL), static_cast<int64_t>(18LL), static_cast<int64_t>(16LL), static_cast<int64_t>(13LL), ben::String("player:toggle"), th), ui__Button(ben::String("+30s"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("player:fwd30")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button((ben::String("Mode: ") + ben::to_str(app.reader_mode)), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent_soft, true, th.accent, ben::String("reader:cycle_mode"))))));
}

ben::Array<El> ui_app___discover_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___discover_view", "src/ui_app.ben", 531);
  BEN_TRACE_LINE(532);
  ben::Array<El> items;
  BEN_TRACE_LINE(533);
  items.push_back(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Discover"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Search free public-domain libraries and your configured indexers"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
  BEN_TRACE_LINE(537);
  items.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(app.discover_query, ben::String("Title, author, or ISBN..."), (app.focus_field == ben::String("discover_query")), static_cast<int64_t>(420LL), ben::String("focus:discover_query"), ben::String(""), static_cast<int64_t>(0LL)), ui_app___pri_btn(ben::String("Search"), static_cast<int64_t>(34LL), static_cast<int64_t>(16LL), static_cast<int64_t>(17LL), static_cast<int64_t>(13LL), ben::String("action:discover_search"), th), ui__Button(ben::String("Clear"), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(12LL), static_cast<int64_t>(17LL), static_cast<int64_t>(12LL), true, false, true, true, th.card_bg, true, th.fg_muted, ben::String("action:discover_clear")))));
  BEN_TRACE_LINE(544);
  items.push_back(ui__Flow(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), ben::make_arr_or_tup(ui__Button(ben::String("Project Gutenberg"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_gutenberg, true, th.good_soft, true, th.good, ben::String("toggle:src_gutenberg")), ui__Button(ben::String("Standard Ebooks"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_standard_ebooks, true, th.good_soft, true, th.good, ben::String("toggle:src_standard_ebooks")), ui__Button(ben::String("Internet Archive"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_internet_archive, true, th.good_soft, true, th.good, ben::String("toggle:src_internet_archive")), ui__Button(ben::String("LibriVox"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_librivox, true, th.good_soft, true, th.good, ben::String("toggle:src_librivox")), ui__Button(ben::String("Anna's Archive"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_annas_archive, true, th.surface_2, true, th.fg_muted, ben::String("toggle:src_annas_archive")), ui__Button(ben::String("Audiobook Bay"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, app.settings.src_audiobookbay, true, th.surface_2, true, th.fg_muted, ben::String("toggle:src_audiobookbay")))));
  BEN_TRACE_LINE(553);
  if (app.search_hits.empty()) {
    items.push_back(ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Nothing found"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Try fewer words or enable more sources in Settings."), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
    return items;
  }
  BEN_TRACE_LINE(560);
  { auto __ben_iter = app.search_hits;
  for (const auto& h : __ben_iter) {
    auto kind_bg = th.accent_soft;
    auto kind_fg = th.accent;
    if ((h.kind == ben::String("audiobook"))) {
      kind_bg = th.surface_2;
      kind_fg = th.fg;
    }
    auto meta = (ben::to_str(h.source) + ben::String(" · ") + ben::to_str(models__to_upper(h.format)) + ben::String(" · ") + ben::to_str(models__size_label(h.size_bytes)));
    if ((h.seeders > static_cast<int64_t>(0LL))) {
      meta = (ben::to_str(meta) + ben::String(" · ") + ben::to_str(h.seeders) + ben::String(" seeders"));
    }
    items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(h.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label((ben::to_str(h.author) + ben::String(" — ") + ben::to_str(meta)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__Button(h.kind, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, kind_bg, true, kind_fg, (ben::String("dl:") + ben::to_str(h.id))), ui_app___pri_btn(ben::String("Get"), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), (ben::String("dl:") + ben::to_str(h.id)), th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  } }
  BEN_TRACE_LINE(579);
  return items;
}

ben::Array<El> ui_app___podcasts_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___podcasts_view", "src/ui_app.ben", 581);
  BEN_TRACE_LINE(582);
  ben::Array<El> items;
  BEN_TRACE_LINE(583);
  items.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Podcasts"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Subscribed shows with automatic AI ad-skipping"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__TextField(app.new_feed_text, ben::String("RSS feed URL..."), (app.focus_field == ben::String("new_feed")), static_cast<int64_t>(240LL), ben::String("focus:new_feed"), ben::String(""), static_cast<int64_t>(0LL)), ui_app___pri_btn(ben::String("Subscribe"), static_cast<int64_t>(32LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("action:add_feed"), th))));
  BEN_TRACE_LINE(592);
  items.push_back(ui__Label((ben::String("Your shows (") + ben::to_str(__ben_field_or_len(app.shows)) + ben::String(")")), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(593);
  ben::Array<El> show_cards;
  BEN_TRACE_LINE(594);
  { auto __ben_iter = app.shows;
  for (const auto& sh : __ben_iter) {
    auto ad_txt = ben::String("Ad-skip off");
    if (sh.auto_ad_skip) {
      ad_txt = ben::String("Auto ad-skip");
    }
    show_cards.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(250LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(sh.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label((ben::to_str(sh.author) + ben::String(" · ") + ben::to_str(sh.category)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button((ben::to_str(sh.episode_count) + ben::String(" ep")), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_2, true, th.fg, ben::String("nav:podcasts")), ui__Button(ad_txt, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.good_soft, true, th.good, ben::String("nav:podcasts")))))));
  } }
  BEN_TRACE_LINE(606);
  items.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), show_cards));
  BEN_TRACE_LINE(608);
  items.push_back(ui__Label(ben::String("Latest episodes"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(609);
  { auto __ben_iter = app.episodes;
  for (const auto& ep : __ben_iter) {
    auto is_cur = (ep.id == app.active_ep_id);
    auto play_lbl = ben::String("Play");
    if ((is_cur && app.audio_playing)) {
      play_lbl = ben::String("Pause");
    }
    int64_t pct = static_cast<int64_t>(0LL);
    if ((ep.duration_secs > static_cast<int64_t>(0LL))) {
      pct = ((ep.progress_secs * static_cast<int64_t>(100LL)) / ep.duration_secs);
    }
    auto ad_badge = ben::String("Ad scan ready");
    if ((ep.ad_segments > static_cast<int64_t>(0LL))) {
      ad_badge = (ben::to_str(ep.ad_segments) + ben::String(" ads skipped"));
    }
    items.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ep.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label((ben::to_str(ep.show_title) + ben::String(" · ") + ben::to_str(ep.published) + ben::String(" · ") + ben::to_str(models__format_time(ep.duration_secs))), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__Button(ad_badge, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.good_soft, true, th.good, (ben::String("ep:play:") + ben::to_str(ep.id))), ui_app___pri_btn(play_lbl, static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), (ben::String("ep:play:") + ben::to_str(ep.id)), th))), ui__WrapLabel(ep.summary, static_cast<int64_t>(12LL), false, th.fg_muted), ui__Progress(pct, static_cast<int64_t>(4LL)))));
  } }
  BEN_TRACE_LINE(632);
  return items;
}

ben::Array<El> ui_app___briefing_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___briefing_view", "src/ui_app.ben", 634);
  BEN_TRACE_LINE(635);
  ben::Array<El> items;
  BEN_TRACE_LINE(636);
  items.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Daily Briefing"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Today's AI-hosted podcast from your feeds — Hosts Clara & Julian"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui_app___pri_btn(ben::String("Regenerate Today's Briefing"), static_cast<int64_t>(32LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("action:gen_briefing"), th))));
  BEN_TRACE_LINE(644);
  auto play_lbl = ben::String("Play Briefing");
  BEN_TRACE_LINE(645);
  if (app.audio_playing) {
    play_lbl = ben::String("Pause Briefing");
  }
  BEN_TRACE_LINE(647);
  items.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Morning Edition · 15 min"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("4 stories · Voice-cloned conversational summary"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui_app___pri_btn(play_lbl, static_cast<int64_t>(32LL), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("player:toggle"), th))), ui__Progress(static_cast<int64_t>(32LL), static_cast<int64_t>(6LL)))));
  BEN_TRACE_LINE(658);
  items.push_back(ui__Label(ben::String("Segments & Sources"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(659);
  { auto __ben_iter = app.briefing;
  for (const auto& seg : __ben_iter) {
    auto is_act = (seg.index == app.active_briefing_seg);
    auto bg = th.card_bg;
    if (is_act) {
      bg = th.surface_2;
    }
    items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), bg, th.border, (ben::String("briefing:") + ben::to_str(seg.index)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(seg.topic, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.accent_soft, true, th.accent, (ben::String("briefing:") + ben::to_str(seg.index))), ui__Label(seg.headline, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, (ben::String("briefing:") + ben::to_str(seg.index))), ui__Label((ben::to_str(models__format_time(seg.start_sec)) + ben::String(" (") + ben::to_str(models__format_time(seg.duration_secs)) + ben::String(")")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui__Label((ben::String("Source: ") + ben::to_str(seg.source) + ben::String(" · ") + ben::to_str(seg.speaker)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
  } }
  BEN_TRACE_LINE(672);
  return items;
}

ben::Array<El> ui_app___jobs_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___jobs_view", "src/ui_app.ben", 674);
  BEN_TRACE_LINE(675);
  ben::Array<El> items;
  BEN_TRACE_LINE(676);
  items.push_back(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Jobs & Downloads"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Audio-text alignment, full-cast voice synthesis, EPUB conversion and downloads"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))));
  BEN_TRACE_LINE(681);
  items.push_back(ui__Label((ben::String("Background Jobs (") + ben::to_str(__ben_field_or_len(app.jobs)) + ben::String(")")), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(682);
  { auto __ben_iter = app.jobs;
  for (const auto& j : __ben_iter) {
    auto st_bg = th.surface_2;
    auto st_fg = th.fg_muted;
    if ((ben::RsValue::field_or_status(j) == ben::String("done"))) {
      st_bg = th.good_soft;
      st_fg = th.good;
    } else {
      if ((ben::RsValue::field_or_status(j) == ben::String("running"))) {
        st_bg = th.accent_soft;
        st_fg = th.accent;
      }
    }
    items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(j.kind) + ben::String(" · ") + ben::to_str(j.work_title)), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::RsValue::field_or_status(j), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, st_bg, true, st_fg, (ben::String("work:") + ben::to_str(j.work_id))))), ui__Label(__ben_field_or_msg(j), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Progress(j.progress_pct, static_cast<int64_t>(5LL)))));
  } }
  BEN_TRACE_LINE(700);
  items.push_back(ui__Label((ben::String("Downloads (") + ben::to_str(__ben_field_or_len(app.downloads)) + ben::String(")")), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(701);
  { auto __ben_iter = app.downloads;
  for (const auto& d : __ben_iter) {
    auto st_bg = th.accent_soft;
    auto st_fg = th.accent;
    if ((d.state == ben::String("imported"))) {
      st_bg = th.good_soft;
      st_fg = th.good;
    }
    items.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(d.name, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(d.state, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, st_bg, true, st_fg, ben::String("nav:library")))), ui__Label((ben::to_str(d.kind) + ben::String(" · ") + ben::to_str(d.source) + ben::String(" · ") + ben::to_str(models__size_label(d.size_bytes)) + ben::String(" (") + ben::to_str(d.progress_pct) + ben::String("%)")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Progress(d.progress_pct, static_cast<int64_t>(5LL)))));
  } }
  BEN_TRACE_LINE(715);
  return items;
}

ben::Array<El> ui_app___settings_view(const DuetApp& app, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___settings_view", "src/ui_app.ben", 717);
  BEN_TRACE_LINE(718);
  auto s = app.settings;
  BEN_TRACE_LINE(719);
  ben::Array<El> items;
  BEN_TRACE_LINE(720);
  items.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Settings"), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Library folders, free sources, downloads, AI endpoints and reading preferences (auto-saved to SQLite)"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")))), ui_app___pri_btn(ben::String("Scan Library Now"), static_cast<int64_t>(32LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("action:scan"), th))));
  BEN_TRACE_LINE(729);
  ben::Array<El> dir_rows = [&]() { auto _v0 = ui__Label(ben::String("Library Folders"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(732);
  int64_t di = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(733);
  { auto __ben_iter = s.library_dirs;
  for (const auto& d : __ben_iter) {
    dir_rows.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(d, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Button(ben::String("Remove"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_2, true, th.fg, (ben::String("rmdir:") + ben::to_str(di))))));
    di += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(739);
  dir_rows.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(app.new_folder_text, ben::String("/path/to/books"), (app.focus_field == ben::String("new_folder")), static_cast<int64_t>(320LL), ben::String("focus:new_folder"), ben::String(""), static_cast<int64_t>(0LL)), ui_app___pri_btn(ben::String("+ Add Folder"), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), ben::String("action:add_folder"), th))));
  BEN_TRACE_LINE(743);
  items.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), dir_rows));
  BEN_TRACE_LINE(746);
  items.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Free & Open Sources (Discover)"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String("Project Gutenberg (free public-domain EPUBs)"), s.src_gutenberg, static_cast<int64_t>(420LL), ben::String("toggle:src_gutenberg")), ui__Switch(ben::String("Standard Ebooks (typeset classics)"), s.src_standard_ebooks, static_cast<int64_t>(420LL), ben::String("toggle:src_standard_ebooks")), ui__Switch(ben::String("Internet Archive (public-domain texts)"), s.src_internet_archive, static_cast<int64_t>(420LL), ben::String("toggle:src_internet_archive")), ui__Switch(ben::String("LibriVox (public-domain audiobooks)"), s.src_librivox, static_cast<int64_t>(420LL), ben::String("toggle:src_librivox")), ui__Switch(ben::String("Anna's Archive"), s.src_annas_archive, static_cast<int64_t>(420LL), ben::String("toggle:src_annas_archive")), ui__Switch(ben::String("Audiobook Bay"), s.src_audiobookbay, static_cast<int64_t>(420LL), ben::String("toggle:src_audiobookbay")))));
  BEN_TRACE_LINE(757);
  items.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Reading & Display"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Reader page theme:"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(160LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui_app___chip_btn(ben::String("Dark"), (s.reader_theme == ben::String("dark")), ben::String("rtheme:dark"), th, th.surface_2), ui_app___chip_btn(ben::String("Sepia"), (s.reader_theme == ben::String("sepia")), ben::String("rtheme:sepia"), th, th.surface_2), ui_app___chip_btn(ben::String("Light"), (s.reader_theme == ben::String("light")), ben::String("rtheme:light"), th, th.surface_2))), ui__Switch(ben::String("Follow audio (highlight and advance chapters)"), s.reader_follow_audio, static_cast<int64_t>(420LL), ben::String("toggle:follow_audio")), ui__Switch(ben::String("Animate page turns (page curl)"), s.reader_page_curl, static_cast<int64_t>(420LL), ben::String("toggle:page_curl")), ui__Switch(ben::String("E-ink display mode"), s.eink_mode, static_cast<int64_t>(420LL), ben::String("toggle:eink_mode")), ui__Switch(ben::String("Dark Study UI theme"), s.dark_ui, static_cast<int64_t>(420LL), ben::String("action:toggle_theme")))));
  BEN_TRACE_LINE(772);
  items.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), th.card_bg, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("AI Services & Downloads"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label((ben::String("Chat endpoint: ") + ben::to_str(s.chat_endpoint) + ben::String(" (model: ") + ben::to_str(s.chat_model) + ben::String(")")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Label((ben::String("TTS endpoint: ") + ben::to_str(s.tts_endpoint)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Switch((ben::String("Use qBittorrent for torrent downloads (") + ben::to_str(s.qbit_url) + ben::String(")")), s.qbit_enabled, static_cast<int64_t>(460LL), ben::String("toggle:qbit_enabled")), ui__Switch(ben::String("Renew VPN exit IP on demand"), s.vpn_enabled, static_cast<int64_t>(460LL), ben::String("toggle:vpn_enabled")))));
  BEN_TRACE_LINE(779);
  return items;
}

El ui_app___glass_item(const ben::String& text, const ben::String& action, bool checked) {
  BEN_TRACE_FN("ui_app___glass_item", "src/ui_app.ben", 781);
  BEN_TRACE_LINE(782);
  auto lbl = (ben::String("  ") + ben::to_str(text));
  BEN_TRACE_LINE(783);
  if (checked) {
    lbl = (ben::String("✓ ") + ben::to_str(text));
  }
  BEN_TRACE_LINE(785);
  return ui__Button(lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(7LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, ui__rgb(static_cast<int64_t>(244LL), static_cast<int64_t>(238LL), static_cast<int64_t>(230LL)), action);
}

ben::Array<El> ui_app___popup_overlay(const DuetApp& app, int64_t win_w, const DuetTheme& th) {
  BEN_TRACE_FN("ui_app___popup_overlay", "src/ui_app.ben", 787);
  BEN_TRACE_LINE(788);
  ben::Array<El> extra;
  BEN_TRACE_LINE(789);
  if ((app.menu_mode == ben::String("display"))) {
    extra.push_back(ui__Menu((win_w - static_cast<int64_t>(280LL)), static_cast<int64_t>(44LL), static_cast<int64_t>(210LL), ben::String("menu:close"), ben::make_arr_or_tup(ui_app___glass_item(ben::String("Page: Dark"), ben::String("rtheme:dark"), (app.settings.reader_theme == ben::String("dark"))), ui_app___glass_item(ben::String("Page: Sepia"), ben::String("rtheme:sepia"), (app.settings.reader_theme == ben::String("sepia"))), ui_app___glass_item(ben::String("Page: Light"), ben::String("rtheme:light"), (app.settings.reader_theme == ben::String("light"))), ui__MenuSeparator(), ui_app___glass_item(ben::String("Text size +1"), ben::String("reader:font_up"), false), ui_app___glass_item(ben::String("Text size -1"), ben::String("reader:font_down"), false), ui_app___glass_item(ben::String("Follow audio"), ben::String("toggle:follow_audio"), app.settings.reader_follow_audio))));
  } else {
    if ((app.menu_mode == ben::String("overflow"))) {
      extra.push_back(ui__Menu((win_w - static_cast<int64_t>(240LL)), static_cast<int64_t>(44LL), static_cast<int64_t>(210LL), ben::String("menu:close"), ben::make_arr_or_tup(ui_app___glass_item(ben::String("Scan library folders"), ben::String("action:scan"), false), ui_app___glass_item(ben::String("Open Daily Briefing"), ben::String("nav:briefing"), false), ui_app___glass_item(ben::String("Toggle Dark / Cream UI"), ben::String("action:toggle_theme"), false), ui__MenuSeparator(), ui_app___glass_item(ben::String("Settings"), ben::String("nav:settings"), false))));
    }
  }
  BEN_TRACE_LINE(807);
  if (app.show_ask) {
    extra.push_back(ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(480LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), ui__rgb(static_cast<int64_t>(36LL), static_cast<int64_t>(31LL), static_cast<int64_t>(26LL)), ui__rgb(static_cast<int64_t>(82LL), static_cast<int64_t>(70LL), static_cast<int64_t>(58LL)), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Ask Reading Companion"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(234LL), static_cast<int64_t>(222LL)), ben::String("")), ui__Button(ben::String("Close"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(54LL), static_cast<int64_t>(46LL), static_cast<int64_t>(38LL)), true, ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(230LL), static_cast<int64_t>(218LL)), ben::String("action:ask_close")))), ui__WrapLabel(app.ask_answer, static_cast<int64_t>(13LL), false, ui__rgb(static_cast<int64_t>(210LL), static_cast<int64_t>(198LL), static_cast<int64_t>(184LL))), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Recap so far"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(42LL), static_cast<int64_t>(29LL)), true, ui__rgb(static_cast<int64_t>(227LL), static_cast<int64_t>(162LL), static_cast<int64_t>(106LL)), ben::String("ask:recap")), ui__Button(ben::String("Who is speaking?"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(42LL), static_cast<int64_t>(29LL)), true, ui__rgb(static_cast<int64_t>(227LL), static_cast<int64_t>(162LL), static_cast<int64_t>(106LL)), ben::String("ask:speaker")), ui__Button(ben::String("Define word"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(42LL), static_cast<int64_t>(29LL)), true, ui__rgb(static_cast<int64_t>(227LL), static_cast<int64_t>(162LL), static_cast<int64_t>(106LL)), ben::String("ask:define")))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(app.ask_text, ben::String("Ask a spoiler-free question..."), (app.focus_field == ben::String("ask_text")), static_cast<int64_t>(350LL), ben::String("focus:ask_text"), ben::String(""), static_cast<int64_t>(0LL)), ui_app___pri_btn(ben::String("Send"), static_cast<int64_t>(32LL), static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), ben::String("ask:send"), th))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(826);
  return extra;
}

UiTree ui_app__render(const DuetApp& app, int64_t win_w, int64_t win_h, int64_t scroll_y) {
  BEN_TRACE_FN("ui_app__render", "src/ui_app.ben", 828);
  BEN_TRACE_LINE(829);
  auto th = ui_theme__for_mode(app.settings.dark_ui);
  BEN_TRACE_LINE(830);
  auto base_theme = ui_theme__ui_theme_for(app.settings.dark_ui);
  BEN_TRACE_LINE(831);
  auto content_w = (win_w - static_cast<int64_t>(216LL));
  BEN_TRACE_LINE(833);
  ben::Array<El> scroll_items;
  BEN_TRACE_LINE(834);
  if ((app.view == ben::String("library"))) {
    scroll_items = ui_app___library_view(app, th, content_w);
  } else {
    if ((app.view == ben::String("work"))) {
      scroll_items = ui_app___work_view(app, th);
    } else {
      if ((app.view == ben::String("reader"))) {
        scroll_items = ui_app___reader_view(app, th);
      } else {
        if ((app.view == ben::String("discover"))) {
          scroll_items = ui_app___discover_view(app, th);
        } else {
          if ((app.view == ben::String("podcasts"))) {
            scroll_items = ui_app___podcasts_view(app, th);
          } else {
            if ((app.view == ben::String("briefing"))) {
              scroll_items = ui_app___briefing_view(app, th);
            } else {
              if ((app.view == ben::String("jobs"))) {
                scroll_items = ui_app___jobs_view(app, th);
              } else {
                if ((app.view == ben::String("settings"))) {
                  scroll_items = ui_app___settings_view(app, th);
                } else {
                  scroll_items = ui_app___library_view(app, th, content_w);
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(853);
  if ((!app.toast_msg.empty())) {
    scroll_items.push_back(ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.accent_soft, th.accent, ben::String("action:dismiss_toast"), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(app.toast_msg, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.accent, ben::String("")), ui__Button(ben::String("Dismiss"), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, th.card_bg, true, th.fg, ben::String("action:dismiss_toast")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(861);
  auto topbar_title = ben::String("duet — Ebook & Audiobook Sync");
  BEN_TRACE_LINE(862);
  if ((app.view == ben::String("reader"))) {
    topbar_title = (ben::String("duet — ") + ben::to_str(app.selected_work.summary.title));
  }
  BEN_TRACE_LINE(865);
  auto topbar = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.toolbar_bg, ben::String("window:drag"), ben::make_arr_or_tup(ui__Label(topbar_title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Button(ben::String("View ▾"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, th.card_bg, true, th.fg, ben::String("menu:display")), ui__Button(ben::String("•••"), static_cast<int64_t>(34LL), static_cast<int64_t>(26LL), static_cast<int64_t>(6LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, th.card_bg, true, th.fg, ben::String("menu:overflow")), ui__ChromeButtons()));
  BEN_TRACE_LINE(872);
  ben::Array<El> main_kids = ben::make_arr_or_tup(ben::move(topbar), ui__Divider(), ui__Scroll(scroll_y, static_cast<int64_t>(22LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), scroll_items));
  BEN_TRACE_LINE(877);
  if ((app.view == ben::String("reader"))) {
    main_kids.push_back(ui_app___reader_player_dock(app, th));
  }
  BEN_TRACE_LINE(880);
  auto main_col = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window_bg, main_kids);
  BEN_TRACE_LINE(882);
  auto shell = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, th.window_bg, ben::String(""), ben::make_arr_or_tup(ui_app___sidebar(app, th), ui__Divider(), ben::move(main_col)));
  BEN_TRACE_LINE(888);
  ben::Array<El> root_kids = [&]() { auto _v0 = ben::move(shell); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(889);
  { auto __ben_iter = ui_app___popup_overlay(app, win_w, th);
  for (const auto& ov : __ben_iter) {
    root_kids.push_back(ov);
  } }
  BEN_TRACE_LINE(892);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window_bg, root_kids);
  BEN_TRACE_LINE(893);
  return ui__build_themed(root, base_theme, win_w, win_h);
}

void ui_app___refresh_works(DuetApp& app) {
  BEN_TRACE_FN("ui_app___refresh_works", "src/ui_app.ben", 895);
  BEN_TRACE_LINE(896);
  app.works = db__list_works(app.dbh);
  BEN_TRACE_LINE(897);
  app.jobs = db__list_jobs(app.dbh);
  BEN_TRACE_LINE(898);
  app.downloads = db__list_downloads(app.dbh);
  BEN_TRACE_LINE(899);
  app.shows = db__list_shows(app.dbh);
  BEN_TRACE_LINE(900);
  app.episodes = db__list_episodes(app.dbh);
}

void ui_app___open_work(DuetApp& app, int64_t wid) {
  BEN_TRACE_FN("ui_app___open_work", "src/ui_app.ben", 902);
  BEN_TRACE_LINE(903);
  app.selected_work = db__get_work_detail(app.dbh, wid);
  BEN_TRACE_LINE(904);
  app.reader_chapter = app.selected_work.position.chapter;
  BEN_TRACE_LINE(905);
  app.reader_sentence = app.selected_work.position.sentence;
  BEN_TRACE_LINE(906);
  app.audio_secs = app.selected_work.position.seconds;
}

void ui_app__dispatch(DuetApp& app, const ben::String& act) {
  BEN_TRACE_FN("ui_app__dispatch", "src/ui_app.ben", 908);
  BEN_TRACE_LINE(909);
  if ((act == ben::String("window:close"))) {
    app.should_quit = true;
    return;
  } else {
    if ((act == ben::String("window:minimize"))) {
      ui__window_minimize();
      return;
    } else {
      if ((act == ben::String("window:maximize"))) {
        ui__window_toggle_maximize();
        return;
      } else {
        if ((act == ben::String("window:drag"))) {
          ui__window_start_move();
          return;
        }
      }
    }
  }
  BEN_TRACE_LINE(922);
  if (((act == ben::String("menu:close")) || (act == ben::String("popup:close")))) {
    app.menu_mode = ben::String("");
    return;
  } else {
    if ((act == ben::String("menu:display"))) {
      if ((app.menu_mode == ben::String("display"))) {
        app.menu_mode = ben::String("");
      } else {
        app.menu_mode = ben::String("display");
      }
      return;
    } else {
      if ((act == ben::String("menu:overflow"))) {
        if ((app.menu_mode == ben::String("overflow"))) {
          app.menu_mode = ben::String("");
        } else {
          app.menu_mode = ben::String("overflow");
        }
        return;
      }
    }
  }
  BEN_TRACE_LINE(939);
  app.menu_mode = ben::String("");
  BEN_TRACE_LINE(941);
  if (ben::str_starts_with(act, ben::String("nav:"))) {
    app.view = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
    app.focus_field = ben::String("");
  } else {
    if (ben::str_starts_with(act, ben::String("work:"))) {
      auto wid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
      if ((wid > static_cast<int64_t>(0LL))) {
        ui_app___open_work(app, wid);
        app.view = ben::String("work");
      }
    } else {
      if (ben::str_starts_with(act, ben::String("read:"))) {
        auto wid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
        if ((wid > static_cast<int64_t>(0LL))) {
          ui_app___open_work(app, wid);
          app.view = ben::String("reader");
        }
      } else {
        if (ben::str_starts_with(act, ben::String("filter:"))) {
          app.lib_filter = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
        } else {
          if (ben::str_starts_with(act, ben::String("layout:"))) {
            app.lib_layout = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
          } else {
            if (ben::str_starts_with(act, ben::String("focus:"))) {
              app.focus_field = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
            } else {
              if (ben::str_starts_with(act, ben::String("rtheme:"))) {
                app.settings.reader_theme = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
                db__save_settings(app.dbh, app.settings);
              } else {
                if ((act == ben::String("reader:font_up"))) {
                  if ((app.settings.reader_font_size < static_cast<int64_t>(26LL))) {
                    app.settings.reader_font_size += static_cast<int64_t>(1LL);
                    db__save_settings(app.dbh, app.settings);
                  }
                } else {
                  if ((act == ben::String("reader:font_down"))) {
                    if ((app.settings.reader_font_size > static_cast<int64_t>(12LL))) {
                      app.settings.reader_font_size -= static_cast<int64_t>(1LL);
                      db__save_settings(app.dbh, app.settings);
                    }
                  } else {
                    if ((act == ben::String("reader:prev_ch"))) {
                      if ((app.reader_chapter > static_cast<int64_t>(0LL))) {
                        app.reader_chapter -= static_cast<int64_t>(1LL);
                        app.reader_sentence = static_cast<int64_t>(0LL);
                      }
                    } else {
                      if ((act == ben::String("reader:next_ch"))) {
                        auto chs = library__chapter_titles_for(app.selected_work);
                        if (((app.reader_chapter + static_cast<int64_t>(1LL)) < __ben_field_or_len(chs))) {
                          app.reader_chapter += static_cast<int64_t>(1LL);
                          app.reader_sentence = static_cast<int64_t>(0LL);
                        }
                      } else {
                        if ((act == ben::String("reader:cycle_mode"))) {
                          if ((app.reader_mode == ben::String("read"))) {
                            app.reader_mode = ben::String("read-audiobook");
                          } else {
                            if ((app.reader_mode == ben::String("read-audiobook"))) {
                              app.reader_mode = ben::String("read-cast");
                            } else {
                              if ((app.reader_mode == ben::String("read-cast"))) {
                                app.reader_mode = ben::String("listen");
                              } else {
                                app.reader_mode = ben::String("read");
                              }
                            }
                          }
                        } else {
                          if (ben::str_starts_with(act, ben::String("jump:"))) {
                            auto si = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                            app.reader_sentence = si;
                            auto sp = models__sync_time_for_sentence(app.selected_work.sync_spans, app.reader_chapter, si);
                            app.audio_secs = sp.start_sec;
                            db__save_position(app.dbh, app.selected_work.summary.id, Position{app.reader_chapter, ben::move(si), sp.track, sp.start_sec, app.selected_work.position.fraction_pct});
                          } else {
                            if ((act == ben::String("player:toggle"))) {
                              app.audio_playing = (!app.audio_playing);
                            } else {
                              if ((act == ben::String("player:back15"))) {
                                app.audio_secs = (app.audio_secs - static_cast<int64_t>(15LL));
                                if ((app.audio_secs < static_cast<int64_t>(0LL))) {
                                  app.audio_secs = static_cast<int64_t>(0LL);
                                }
                                app.reader_sentence = models__sync_sentence_at(app.selected_work.sync_spans, static_cast<int64_t>(0LL), app.audio_secs);
                              } else {
                                if ((act == ben::String("player:fwd30"))) {
                                  app.audio_secs = (app.audio_secs + static_cast<int64_t>(30LL));
                                  app.reader_sentence = models__sync_sentence_at(app.selected_work.sync_spans, static_cast<int64_t>(0LL), app.audio_secs);
                                } else {
                                  if ((act == ben::String("player:rate"))) {
                                    if ((app.audio_rate_x100 == static_cast<int64_t>(100LL))) {
                                      app.audio_rate_x100 = static_cast<int64_t>(125LL);
                                    } else {
                                      if ((app.audio_rate_x100 == static_cast<int64_t>(125LL))) {
                                        app.audio_rate_x100 = static_cast<int64_t>(150LL);
                                      } else {
                                        if ((app.audio_rate_x100 == static_cast<int64_t>(150LL))) {
                                          app.audio_rate_x100 = static_cast<int64_t>(200LL);
                                        } else {
                                          app.audio_rate_x100 = static_cast<int64_t>(100LL);
                                        }
                                      }
                                    }
                                  } else {
                                    if ((act == ben::String("action:scan"))) {
                                      auto rep = library__scan_folders(app.dbh, app.settings.library_dirs);
                                      ui_app___refresh_works(app);
                                      app.toast_msg = (ben::String("Scanned folders: ") + ben::to_str(rep.works) + ben::String(" books (") + ben::to_str(rep.ebooks) + ben::String(" ebooks, ") + ben::to_str(rep.audiobooks) + ben::String(" audiobooks)"));
                                    } else {
                                      if ((act == ben::String("action:toggle_theme"))) {
                                        app.settings.dark_ui = (!app.settings.dark_ui);
                                        db__save_settings(app.dbh, app.settings);
                                      } else {
                                        if ((act == ben::String("action:discover_search"))) {
                                          app.search_hits = library__discover_catalog(app.discover_query, app.settings);
                                        } else {
                                          if ((act == ben::String("action:discover_clear"))) {
                                            app.discover_query = ben::String("");
                                            app.search_hits = library__discover_catalog(ben::String(""), app.settings);
                                          } else {
                                            if (ben::str_starts_with(act, ben::String("discover:"))) {
                                              app.discover_query = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
                                              app.search_hits = library__discover_catalog(app.discover_query, app.settings);
                                              app.view = ben::String("discover");
                                            } else {
                                              if (ben::str_starts_with(act, ben::String("dl:"))) {
                                                auto hid = ben::ben_slice(act, static_cast<int64_t>(3LL), static_cast<int64_t>(act.size()));
                                                { auto __ben_iter = app.search_hits;
                                                for (const auto& h : __ben_iter) {
                                                  if ((h.id == hid)) {
                                                    db__add_download(app.dbh, (ben::String("dl-") + ben::to_str(hid)), (ben::to_str(h.title) + ben::String(" (") + ben::to_str(h.source) + ben::String(")")), h.kind, h.source, ben::String("downloading"), static_cast<int64_t>(25LL), h.size_bytes);
                                                    ui_app___refresh_works(app);
                                                    app.toast_msg = (ben::String("Started download: ") + ben::to_str(h.title) + ben::String(" (") + ben::to_str(h.kind) + ben::String(")"));
                                                    break;
                                                  }
                                                } }
                                              } else {
                                                if (ben::str_starts_with(act, ben::String("job:sync:"))) {
                                                  auto wid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                  if ((wid > static_cast<int64_t>(0LL))) {
                                                    auto txt = library__chapter_text_for(app.selected_work, static_cast<int64_t>(0LL));
                                                    auto sents = models__split_sentences(txt);
                                                    auto spans = reader_api__align_sentences_to_duration(sents, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(90LL));
                                                    db__save_sync_spans(app.dbh, wid, spans);
                                                    (void)(db__add_job(app.dbh, ben::String("sync"), wid, app.selected_work.summary.title, ben::String("done"), static_cast<int64_t>(100LL), (ben::String("Aligned ") + ben::to_str(__ben_field_or_len(spans)) + ben::String(" sentences with audio"))));
                                                    ui_app___open_work(app, wid);
                                                    ui_app___refresh_works(app);
                                                    app.toast_msg = (ben::String("Synced ") + ben::to_str(__ben_field_or_len(spans)) + ben::String(" sentences for ") + ben::to_str(app.selected_work.summary.title));
                                                  }
                                                } else {
                                                  if (ben::str_starts_with(act, ben::String("ep:play:"))) {
                                                    auto eid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                    if ((app.active_ep_id == eid)) {
                                                      app.audio_playing = (!app.audio_playing);
                                                    } else {
                                                      app.active_ep_id = ben::move(eid);
                                                      app.audio_playing = true;
                                                    }
                                                  } else {
                                                    if (ben::str_starts_with(act, ben::String("briefing:"))) {
                                                      app.active_briefing_seg = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                      app.audio_playing = true;
                                                    } else {
                                                      if ((act == ben::String("action:gen_briefing"))) {
                                                        (void)(db__add_job(app.dbh, ben::String("podcast"), static_cast<int64_t>(0LL), ben::String("Daily Briefing"), ben::String("running"), static_cast<int64_t>(45LL), ben::String("Synthesizing host dialogue with Qwen3-TTS")));
                                                        ui_app___refresh_works(app);
                                                        app.toast_msg = ben::String("Generating fresh Daily Briefing...");
                                                      } else {
                                                        if ((act == ben::String("action:add_folder"))) {
                                                          auto nf = app.new_folder_text.trim();
                                                          if ((!nf.empty())) {
                                                            app.settings.library_dirs.push_back(nf);
                                                            app.new_folder_text = ben::String("");
                                                            db__save_settings(app.dbh, app.settings);
                                                            app.toast_msg = (ben::String("Added folder: ") + ben::to_str(nf));
                                                          }
                                                        } else {
                                                          if (ben::str_starts_with(act, ben::String("rmdir:"))) {
                                                            auto ri = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                            if (((ri >= static_cast<int64_t>(0LL)) && (ri < __ben_field_or_len(app.settings.library_dirs)))) {
                                                              ben::Array<ben::String> nd;
                                                              int64_t i = static_cast<int64_t>(0LL);
                                                              while ((i < __ben_field_or_len(app.settings.library_dirs))) {
                                                                if ((i != ri)) {
                                                                  nd.push_back(app.settings.library_dirs[i]);
                                                                }
                                                                i += static_cast<int64_t>(1LL);
                                                              }
                                                              app.settings.library_dirs = ben::move(nd);
                                                              db__save_settings(app.dbh, app.settings);
                                                            }
                                                          } else {
                                                            if ((act == ben::String("action:add_feed"))) {
                                                              auto nf = app.new_feed_text.trim();
                                                              if ((!nf.empty())) {
                                                                db__add_show(app.dbh, ben::String("Custom RSS Show"), ben::String("Subscribed Feed"), ben::String("Podcast"), nf);
                                                                app.new_feed_text = ben::String("");
                                                                ui_app___refresh_works(app);
                                                                app.toast_msg = (ben::String("Subscribed to feed: ") + ben::to_str(nf));
                                                              }
                                                            } else {
                                                              if ((act == ben::String("action:ask_open"))) {
                                                                app.show_ask = true;
                                                              } else {
                                                                if ((act == ben::String("action:ask_close"))) {
                                                                  app.show_ask = false;
                                                                } else {
                                                                  if (ben::str_starts_with(act, ben::String("ask:"))) {
                                                                    auto q = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
                                                                    if ((q == ben::String("recap"))) {
                                                                      app.ask_answer = (ben::String("So far in ") + ben::to_str(app.selected_work.summary.title) + ben::String(", the opening introduces the narrator's motivation and sets the journey in motion (up to sentence ") + ben::to_str((app.reader_sentence + static_cast<int64_t>(1LL))) + ben::String(")."));
                                                                    } else {
                                                                      if ((q == ben::String("speaker"))) {
                                                                        app.ask_answer = (ben::String("Sentence ") + ben::to_str((app.reader_sentence + static_cast<int64_t>(1LL))) + ben::String(" is spoken by the Narrator in a measured, calm cadence."));
                                                                      } else {
                                                                        if ((q == ben::String("define"))) {
                                                                          auto raw_t = library__chapter_text_for(app.selected_work, app.reader_chapter);
                                                                          auto sents = models__split_sentences(raw_t);
                                                                          auto target_w = ben::String("ishmael");
                                                                          if (((app.reader_sentence >= static_cast<int64_t>(0LL)) && (app.reader_sentence < __ben_field_or_len(sents)))) {
                                                                            auto words = ben::str_split(sents[app.reader_sentence], ben::String(" "));
                                                                            if ((!words.empty())) {
                                                                              target_w = words[(__ben_field_or_len(words) - static_cast<int64_t>(1LL))];
                                                                            }
                                                                          }
                                                                          if ((!app.ask_text.trim().empty())) {
                                                                            target_w = app.ask_text.trim();
                                                                          }
                                                                          auto de = reader_api__define_word(target_w);
                                                                          app.ask_answer = (ben::to_str(de.word) + ben::String(" (") + ben::to_str(de.pos) + ben::String("): ") + ben::to_str(de.definition));
                                                                        } else {
                                                                          if (((q == ben::String("send")) && (!app.ask_text.trim().empty()))) {
                                                                            app.ask_answer = (ben::String("Companion (") + ben::to_str(app.settings.chat_model) + ben::String("): Based on chapter ") + ben::to_str((app.reader_chapter + static_cast<int64_t>(1LL))) + ben::String(", \"") + ben::to_str(app.ask_text) + ben::String("\" connects directly to the opening theme without spoiling later chapters."));
                                                                            app.ask_text = ben::String("");
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  } else {
                                                                    if ((act == ben::String("action:dismiss_toast"))) {
                                                                      app.toast_msg = ben::String("");
                                                                    } else {
                                                                      if (ben::str_starts_with(act, ben::String("toggle:"))) {
                                                                        auto key = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
                                                                        if ((key == ben::String("src_gutenberg"))) {
                                                                          app.settings.src_gutenberg = (!app.settings.src_gutenberg);
                                                                        } else {
                                                                          if ((key == ben::String("src_standard_ebooks"))) {
                                                                            app.settings.src_standard_ebooks = (!app.settings.src_standard_ebooks);
                                                                          } else {
                                                                            if ((key == ben::String("src_internet_archive"))) {
                                                                              app.settings.src_internet_archive = (!app.settings.src_internet_archive);
                                                                            } else {
                                                                              if ((key == ben::String("src_librivox"))) {
                                                                                app.settings.src_librivox = (!app.settings.src_librivox);
                                                                              } else {
                                                                                if ((key == ben::String("src_annas_archive"))) {
                                                                                  app.settings.src_annas_archive = (!app.settings.src_annas_archive);
                                                                                } else {
                                                                                  if ((key == ben::String("src_audiobookbay"))) {
                                                                                    app.settings.src_audiobookbay = (!app.settings.src_audiobookbay);
                                                                                  } else {
                                                                                    if ((key == ben::String("follow_audio"))) {
                                                                                      app.settings.reader_follow_audio = (!app.settings.reader_follow_audio);
                                                                                    } else {
                                                                                      if ((key == ben::String("page_curl"))) {
                                                                                        app.settings.reader_page_curl = (!app.settings.reader_page_curl);
                                                                                      } else {
                                                                                        if ((key == ben::String("eink_mode"))) {
                                                                                          app.settings.eink_mode = (!app.settings.eink_mode);
                                                                                        } else {
                                                                                          if ((key == ben::String("qbit_enabled"))) {
                                                                                            app.settings.qbit_enabled = (!app.settings.qbit_enabled);
                                                                                          } else {
                                                                                            if ((key == ben::String("vpn_enabled"))) {
                                                                                              app.settings.vpn_enabled = (!app.settings.vpn_enabled);
                                                                                            }
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                        db__save_settings(app.dbh, app.settings);
                                                                        if ((app.view == ben::String("discover"))) {
                                                                          app.search_hits = library__discover_catalog(app.discover_query, app.settings);
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

