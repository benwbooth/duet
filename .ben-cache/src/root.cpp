#include "ben_common.hpp"

void _handle_key(DuetApp& app, int64_t kc, const ben::String& ch) {
  BEN_TRACE_FN("_handle_key", "src/main.ben", 13);
  BEN_TRACE_LINE(14);
  if ((kc == static_cast<int64_t>(1LL))) {
    app.menu_mode = ben::String("");
    app.show_ask = false;
    app.focus_field = ben::String("");
    return;
  }
  BEN_TRACE_LINE(19);
  if ((app.focus_field == ben::String("lib_search"))) {
    app.lib_search = ui__key_edit(app.lib_search, kc, ch);
  } else {
    if ((app.focus_field == ben::String("discover_query"))) {
      app.discover_query = ui__key_edit(app.discover_query, kc, ch);
      app.search_hits = library__discover_catalog(app.discover_query, app.settings);
    } else {
      if ((app.focus_field == ben::String("new_folder"))) {
        app.new_folder_text = ui__key_edit(app.new_folder_text, kc, ch);
      } else {
        if ((app.focus_field == ben::String("new_feed"))) {
          app.new_feed_text = ui__key_edit(app.new_feed_text, kc, ch);
        } else {
          if ((app.focus_field == ben::String("ask_text"))) {
            app.ask_text = ui__key_edit(app.ask_text, kc, ch);
          }
        }
      }
    }
  }
}

int64_t _run_gui(const CliOpts& opts) {
  BEN_TRACE_FN("_run_gui", "src/main.ben", 31);
  BEN_TRACE_LINE(32);
  web_bundle__ensure_bundle(opts.web_dir);
  BEN_TRACE_LINE(33);
  auto app = ui_app__app_new(opts.data_dir);
  BEN_TRACE_LINE(34);
  auto init_view = env__get_env_or(ben::String("DUET_VIEW"), ben::String(""));
  BEN_TRACE_LINE(35);
  if ((!init_view.empty())) {
    app.view = ben::move(init_view);
  }
  BEN_TRACE_LINE(37);
  auto init_menu = env__get_env_or(ben::String("DUET_MENU"), ben::String(""));
  BEN_TRACE_LINE(38);
  if ((!init_menu.empty())) {
    app.menu_mode = ben::move(init_menu);
  }
  BEN_TRACE_LINE(41);
  int64_t win_w = static_cast<int64_t>(1160LL);
  BEN_TRACE_LINE(42);
  int64_t win_h = static_cast<int64_t>(760LL);
  BEN_TRACE_LINE(43);
  int64_t scroll_y = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(env__get_env_or(ben::String("BENUI_SCROLL_Y"), ben::String("0")))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(44);
  auto is_shot = (!env__get_env_or(ben::String("BENUI_SCREENSHOT"), ben::String("")).empty());
  BEN_TRACE_LINE(46);
  if ((opts.mode == ben::String("screenshot"))) {
    auto c = ui__canvas_new(win_w, win_h);
    auto tree = ui_app__render(app, win_w, win_h, scroll_y);
    ui__render_tree_hovered(c, tree, ben::String(""));
    (void)(ui__save_ppm(c, opts.screenshot_path));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(53);
  if (ui__window_open(ben::String("Duet"))) {
    auto init_w = ui__window_width();
    auto init_h = ui__window_height();
    if (((init_w >= static_cast<int64_t>(640LL)) && (init_h >= static_cast<int64_t>(420LL)))) {
      win_w = ben::move(init_w);
      win_h = ben::move(init_h);
    }
    auto canvas = ui__canvas_new(win_w, win_h);
    auto dirty = true;
    auto hovered = ben::String("");
    auto tree = ui_app__render(app, win_w, win_h, scroll_y);
    while ((!app.should_quit)) {
      if (dirty) {
        tree = ui_app__render(app, win_w, win_h, scroll_y);
        scroll_y = ui__ui_scroll_value(tree);
        ui__render_tree_hovered(canvas, tree, hovered);
        (void)(ui__window_present(canvas));
        dirty = false;
      }
      int64_t ev = (-static_cast<int64_t>(1LL));
      if (is_shot) {
        ev = ui__window_wait_event();
      } else {
        ev = ui__window_wait_event_timeout(static_cast<int64_t>(250LL));
      }
      if ((ev < static_cast<int64_t>(0LL))) {
        app.should_quit = true;
      } else {
        if ((ev == static_cast<int64_t>(1LL))) {
          auto act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
          if ((!act.empty())) {
            ui_app__dispatch(app, act);
            dirty = true;
          }
        } else {
          if ((ev == static_cast<int64_t>(2LL))) {
            auto nw = ui__window_width();
            auto nh = ui__window_height();
            if (((nw >= static_cast<int64_t>(480LL)) && (nh >= static_cast<int64_t>(360LL)))) {
              win_w = nw;
              win_h = nh;
              ui__canvas_resize(canvas, win_w, win_h);
              dirty = true;
            }
          } else {
            if ((ev == static_cast<int64_t>(3LL))) {
              scroll_y = (scroll_y + ui__ui_scroll_dy());
              if ((scroll_y < static_cast<int64_t>(0LL))) {
                scroll_y = static_cast<int64_t>(0LL);
              }
              dirty = true;
            } else {
              if ((ev == static_cast<int64_t>(4LL))) {
                _handle_key(app, ui__key_code(), ui__key_char());
                dirty = true;
              } else {
                if ((ev == static_cast<int64_t>(5LL))) {
                  auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                  if ((nhov != hovered)) {
                    hovered = nhov;
                    dirty = true;
                  }
                }
              }
            }
          }
        }
      }
    }
  } else {
    ben::print((ben::String("duet-ben: headless mode (") + ben::to_str(__ben_field_or_len(app.works)) + ben::String(" books in library)")));
  }
  BEN_TRACE_LINE(108);
  return static_cast<int64_t>(0LL);
}

int64_t main_run() {
  BEN_TRACE_FN("main_run", "src/main.ben", 110);
  BEN_TRACE_LINE(111);
  auto opts = cli__parse_cli(ben::cli_args());
  BEN_TRACE_LINE(112);
  if ((opts.mode == ben::String("help"))) {
    cli__print_help();
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(115);
  if ((opts.mode == ben::String("version"))) {
    cli__print_version();
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(118);
  if ((opts.mode == ben::String("error"))) {
    ben::print(opts.error_msg);
    return opts.exit_code;
  }
  BEN_TRACE_LINE(121);
  if ((opts.mode == ben::String("self_test"))) {
    return self_test__run_self_test(opts.self_test_name);
  }
  BEN_TRACE_LINE(123);
  if ((opts.mode == ben::String("server"))) {
    return server__serve_forever(opts.listen, opts.data_dir, opts.web_dir);
  }
  BEN_TRACE_LINE(125);
  return _run_gui(opts);
}

