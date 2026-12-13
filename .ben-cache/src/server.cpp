#include "ben_common.hpp"

ben::String server___work_summary_json(const WorkSummary& w) {
  BEN_TRACE_FN("server___work_summary_json", "src/server.ben", 17);
  BEN_TRACE_LINE(18);
  return json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), w.id), json__kv(ben::String("title"), w.title), json__kv(ben::String("author"), w.author), json__kv(ben::String("series"), w.series), json__kv_int(ben::String("year"), w.year), json__kv_bool(ben::String("has_ebook"), w.has_ebook), json__kv_bool(ben::String("has_audiobook"), w.has_audiobook), json__kv_bool(ben::String("has_narration"), w.has_narration), json__kv_bool(ben::String("has_cast"), w.has_cast), json__kv_bool(ben::String("has_sync"), w.has_sync), json__kv_int(ben::String("progress_pct"), w.progress_pct), json__kv_int(ben::String("cover_hue"), w.cover_hue)));
}

ben::String server___work_detail_json(const WorkDetail& d) {
  BEN_TRACE_FN("server___work_detail_json", "src/server.ben", 33);
  BEN_TRACE_LINE(34);
  ben::Array<ben::String> aitems;
  BEN_TRACE_LINE(35);
  { auto __ben_iter = d.assets;
  for (const auto& a : __ben_iter) {
    aitems.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), a.id), json__kv(ben::String("kind"), a.kind), json__kv(ben::String("format"), a.format), json__kv(ben::String("path"), a.path), json__kv_int(ben::String("size"), a.size_bytes), json__kv_int(ben::String("duration_secs"), a.duration_secs), json__kv(ben::String("origin"), a.origin))));
  } }
  BEN_TRACE_LINE(45);
  ben::Array<ben::String> citems;
  BEN_TRACE_LINE(46);
  { auto __ben_iter = d.cast;
  for (const auto& c : __ben_iter) {
    citems.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), c.id), json__kv(ben::String("name"), c.name), json__kv(ben::String("description"), c.description), json__kv(ben::String("voice"), c.voice), json__kv_bool(ben::String("is_narrator"), c.is_narrator))));
  } }
  BEN_TRACE_LINE(54);
  auto pos_j = json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("chapter"), d.position.chapter), json__kv_int(ben::String("sentence"), d.position.sentence), json__kv_int(ben::String("track"), d.position.track), json__kv_int(ben::String("seconds"), d.position.seconds), json__kv_int(ben::String("fraction_pct"), d.position.fraction_pct)));
  BEN_TRACE_LINE(61);
  return json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), d.summary.id), json__kv(ben::String("title"), d.summary.title), json__kv(ben::String("author"), d.summary.author), json__kv_int(ben::String("year"), d.summary.year), json__kv_int(ben::String("pages"), d.pages), json__kv(ben::String("description"), d.description), json__kv_bool(ben::String("has_sync"), d.summary.has_sync), json__kv_int(ben::String("progress_pct"), d.position.fraction_pct), (ben::String("\"position\":") + ben::to_str(pos_j)), (ben::String("\"assets\":") + ben::to_str(json__arr(aitems))), (ben::String("\"cast\":") + ben::to_str(json__arr(citems)))));
}

ben::String server___cover_svg(const WorkDetail& w) {
  BEN_TRACE_FN("server___cover_svg", "src/server.ben", 75);
  BEN_TRACE_LINE(76);
  auto hue = (w.summary.cover_hue % static_cast<int64_t>(360LL));
  BEN_TRACE_LINE(77);
  auto t_raw = w.summary.title;
  BEN_TRACE_LINE(78);
  auto a_raw = w.summary.author;
  BEN_TRACE_LINE(79);
  auto title = string__replace(t_raw, ben::make_arr_or_tup(ben::String("<"), ben::String("")));
  BEN_TRACE_LINE(80);
  auto author = string__replace(a_raw, ben::make_arr_or_tup(ben::String("<"), ben::String("")));
  BEN_TRACE_LINE(81);
  return (ben::String("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 240 360\"><defs><linearGradient id=\"g\" x1=\"0\" y1=\"0\" x2=\"1\" y2=\"1\"><stop offset=\"0%\" stop-color=\"hsl(") + ben::to_str(hue) + ben::String(",45%,34%)\"/><stop offset=\"100%\" stop-color=\"hsl(") + ben::to_str(hue) + ben::String(",45%,16%)\"/></linearGradient></defs><rect width=\"240\" height=\"360\" rx=\"12\" fill=\"url(#g)\"/><rect width=\"16\" height=\"360\" fill=\"rgba(0,0,0,0.25)\"/><text x=\"128\" y=\"150\" text-anchor=\"middle\" fill=\"#f5ece0\" font-family=\"Georgia,serif\" font-size=\"20\" font-weight=\"bold\">") + ben::to_str(title) + ben::String("</text><text x=\"128\" y=\"190\" text-anchor=\"middle\" fill=\"#d8cbb8\" font-family=\"system-ui,sans-serif\" font-size=\"13\">") + ben::to_str(author) + ben::String("</text></svg>"));
}

int64_t server___parse_id_from_path(const ben::String& path, const ben::String& prefix) {
  BEN_TRACE_FN("server___parse_id_from_path", "src/server.ben", 83);
  BEN_TRACE_LINE(84);
  if ((!ben::str_starts_with(path, prefix))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(86);
  auto rest = ben::ben_slice(path, __ben_field_or_len(prefix), static_cast<int64_t>(path.size()));
  BEN_TRACE_LINE(87);
  auto parts = ben::str_split(rest, ben::String("/"));
  BEN_TRACE_LINE(88);
  if (parts.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(90);
  return ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
}

ben::String server___query_param(const ben::String& query, const ben::String& key) {
  BEN_TRACE_FN("server___query_param", "src/server.ben", 92);
  BEN_TRACE_LINE(93);
  if (query.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(95);
  auto pairs = ben::str_split(query, ben::String("&"));
  BEN_TRACE_LINE(96);
  { auto __ben_iter = pairs;
  for (const auto& p : __ben_iter) {
    auto eq = string__index_of(p, ben::String("="));
    if ((eq > static_cast<int64_t>(0LL))) {
      auto k = ben::ben_slice(p, static_cast<int64_t>(0LL), eq);
      if ((k == key)) {
        auto v = ben::ben_slice(p, (eq + static_cast<int64_t>(1LL)), static_cast<int64_t>(p.size()));
        return string__replace(v, ben::make_arr_or_tup(ben::String("+"), ben::String(" ")));
      }
    }
  } }
  BEN_TRACE_LINE(103);
  return ben::String("");
}

HttpResponse server___handle_works_route(const Db& dbh, const HttpRequest& req, const ben::String& path) {
  BEN_TRACE_FN("server___handle_works_route", "src/server.ben", 105);
  BEN_TRACE_LINE(106);
  auto wid = server___parse_id_from_path(path, ben::String("/api/works/"));
  BEN_TRACE_LINE(107);
  if ((wid <= static_cast<int64_t>(0LL))) {
    return http__http_json(static_cast<int64_t>(404LL), json__obj([&]() { auto _v0 = json__kv(ben::String("error"), ben::String("work not found")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(109);
  auto rest = ben::ben_slice(path, __ben_field_or_len(ben::String("/api/works/")), static_cast<int64_t>(path.size()));
  BEN_TRACE_LINE(110);
  auto parts = ben::str_split(rest, ben::String("/"));
  BEN_TRACE_LINE(111);
  if ((__ben_field_or_len(parts) == static_cast<int64_t>(1LL))) {
    if ((req.method == ben::String("PATCH"))) {
      auto nt = ben::or_else(json__get(req.body, ben::String("title")), ben::String(""));
      auto na = ben::or_else(json__get(req.body, ben::String("author")), ben::String(""));
      db__update_work_meta(dbh, wid, nt, na);
    }
    auto wd = db__get_work_detail(dbh, wid);
    return http__http_json(static_cast<int64_t>(200LL), server___work_detail_json(wd));
  }
  BEN_TRACE_LINE(119);
  auto sub = ben::get_idx<1>(parts);
  BEN_TRACE_LINE(120);
  auto wd = db__get_work_detail(dbh, wid);
  BEN_TRACE_LINE(121);
  if ((sub == ben::String("cover"))) {
    return HttpResponse{static_cast<int64_t>(200LL), ben::String("image/svg+xml; charset=utf-8"), server___cover_svg(wd)};
  } else {
    if ((sub == ben::String("position"))) {
      if ((req.method == ben::String("PUT"))) {
        auto ch = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("chapter")), ben::String("0")))), wd.position.chapter);
        auto se = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("sentence")), ben::String("0")))), wd.position.sentence);
        auto tr = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("track")), ben::String("0")))), wd.position.track);
        auto sc = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("seconds")), ben::String("0")))), wd.position.seconds);
        auto fp = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("fraction_pct")), ben::String("0")))), wd.position.fraction_pct);
        auto np = Position{ch, se, ben::move(tr), sc, fp};
        db__save_position(dbh, wid, np);
        return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("ok"), ben::String("true")), json__kv_int(ben::String("chapter"), ch), json__kv_int(ben::String("sentence"), se), json__kv_int(ben::String("seconds"), sc), json__kv_int(ben::String("fraction_pct"), fp))));
      }
      return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("chapter"), wd.position.chapter), json__kv_int(ben::String("sentence"), wd.position.sentence), json__kv_int(ben::String("track"), wd.position.track), json__kv_int(ben::String("seconds"), wd.position.seconds), json__kv_int(ben::String("fraction_pct"), wd.position.fraction_pct))));
    } else {
      if ((sub == ben::String("sync"))) {
        if ((((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL)) && (ben::get_idx<2>(parts) == ben::String("live"))) && (req.method == ben::String("POST")))) {
          auto txt = library__chapter_text_for(wd, static_cast<int64_t>(0LL));
          auto sents = models__split_sentences(txt);
          auto spans = reader_api__align_sentences_to_duration(sents, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(90LL));
          db__save_sync_spans(dbh, wid, spans);
          (void)(db__add_job(dbh, ben::String("sync"), wid, wd.summary.title, ben::String("done"), static_cast<int64_t>(100LL), (ben::String("Aligned ") + ben::to_str(__ben_field_or_len(spans)) + ben::String(" sentences"))));
          return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("work_id"), wid), json__kv_int(ben::String("spans"), __ben_field_or_len(spans)))));
        }
        ben::Array<ben::String> sp_items;
        { auto __ben_iter = wd.sync_spans;
        for (const auto& sp : __ben_iter) {
          sp_items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("chapter"), sp.chapter), json__kv_int(ben::String("sentence"), sp.sentence), json__kv_int(ben::String("track"), sp.track), json__kv_int(ben::String("start_sec"), sp.start_sec), json__kv_int(ben::String("end_sec"), sp.end_sec))));
        } }
        return http__http_json(static_cast<int64_t>(200LL), json__arr(sp_items));
      } else {
        if ((sub == ben::String("chapters"))) {
          int64_t ch_idx = static_cast<int64_t>(0LL);
          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
            ch_idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(parts))), static_cast<int64_t>(0LL));
          }
          return http__http_json(static_cast<int64_t>(200LL), reader_api__chapter_layout_json(wd, ch_idx));
        } else {
          if ((sub == ben::String("comic"))) {
            return http__http_json(static_cast<int64_t>(200LL), reader_api__comic_info_json(wd));
          } else {
            if ((sub == ben::String("cast"))) {
              ben::Array<ben::String> citems;
              { auto __ben_iter = wd.cast;
              for (const auto& c : __ben_iter) {
                citems.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), c.id), json__kv(ben::String("name"), c.name), json__kv(ben::String("description"), c.description), json__kv(ben::String("voice"), c.voice), json__kv_bool(ben::String("is_narrator"), c.is_narrator))));
              } }
              return http__http_json(static_cast<int64_t>(200LL), json__arr(citems));
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(176);
  return http__http_json(static_cast<int64_t>(404LL), json__obj([&]() { auto _v0 = json__kv(ben::String("error"), ben::String("unknown work subroute")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
}

HttpResponse server__handle_request(const Db& dbh, const ben::String& web_dir, const HttpRequest& req) {
  BEN_TRACE_FN("server__handle_request", "src/server.ben", 178);
  BEN_TRACE_LINE(179);
  auto path = req.path;
  BEN_TRACE_LINE(180);
  auto qidx = string__index_of(path, ben::String("?"));
  BEN_TRACE_LINE(181);
  auto query = ben::String("");
  BEN_TRACE_LINE(182);
  if ((qidx >= static_cast<int64_t>(0LL))) {
    query = ben::ben_slice(path, (qidx + static_cast<int64_t>(1LL)), static_cast<int64_t>(path.size()));
    path = ben::ben_slice(path, static_cast<int64_t>(0LL), qidx);
  }
  BEN_TRACE_LINE(186);
  if ((path == ben::String("/api/version"))) {
    return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("ui"), ben::String("duet-ben-0.1.0")), json__kv(ben::String("server"), ben::String("duet-ben")))));
  } else {
    if ((path == ben::String("/api/library"))) {
      auto works = db__list_works(dbh);
      ben::Array<ben::String> items;
      { auto __ben_iter = works;
      for (const auto& w : __ben_iter) {
        items.push_back(server___work_summary_json(w));
      } }
      return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
    } else {
      if (((path == ben::String("/api/library/scan")) && (req.method == ben::String("POST")))) {
        auto s = db__load_settings(dbh);
        auto rep = library__scan_folders(dbh, s.library_dirs);
        return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("works"), rep.works), json__kv_int(ben::String("ebooks"), rep.ebooks), json__kv_int(ben::String("audiobooks"), rep.audiobooks))));
      } else {
        if ((path == ben::String("/api/folders"))) {
          auto s = db__load_settings(dbh);
          ben::Array<ben::String> fitems;
          { auto __ben_iter = s.library_dirs;
          for (const auto& d : __ben_iter) {
            fitems.push_back(json__quote(d));
          } }
          return http__http_json(static_cast<int64_t>(200LL), json__arr(fitems));
        } else {
          if (ben::str_starts_with(path, ben::String("/api/works/"))) {
            return server___handle_works_route(dbh, req, path);
          } else {
            if ((path == ben::String("/api/define"))) {
              auto word = server___query_param(query, ben::String("word"));
              auto entry = reader_api__define_word(word);
              return http__http_json(static_cast<int64_t>(200LL), reader_api__dict_entry_json(entry));
            } else {
              if ((path == ben::String("/api/settings/test-qbittorrent"))) {
                auto s = db__load_settings(dbh);
                return http__http_json(static_cast<int64_t>(200LL), indexers__qbit_status_json(s.qbit_enabled, s.qbit_url));
              } else {
                if ((path == ben::String("/api/settings"))) {
                  if ((req.method == ben::String("PUT"))) {
                    auto s = db__load_settings(dbh);
                    auto rt = ben::or_else(json__get(req.body, ben::String("reader_theme")), ben::String(""));
                    if ((!rt.empty())) {
                      s.reader_theme = ben::move(rt);
                    }
                    auto du = ben::or_else(json__get(req.body, ben::String("dark_ui")), ben::String(""));
                    if ((du == ben::String("true"))) {
                      s.dark_ui = true;
                    } else {
                      if ((du == ben::String("false"))) {
                        s.dark_ui = false;
                      }
                    }
                    db__save_settings(dbh, s);
                    return http__http_json(static_cast<int64_t>(200LL), db__settings_to_json(s));
                  }
                  auto s = db__load_settings(dbh);
                  return http__http_json(static_cast<int64_t>(200LL), db__settings_to_json(s));
                } else {
                  if ((path == ben::String("/api/jobs"))) {
                    if ((req.method == ben::String("POST"))) {
                      auto kind = ben::or_else(json__get(req.body, ben::String("kind")), ben::String("sync"));
                      auto wid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("work_id")), ben::String("1")))), static_cast<int64_t>(1LL));
                      auto wd = db__get_work_detail(dbh, wid);
                      auto jid = db__add_job(dbh, kind, wid, wd.summary.title, ben::String("queued"), static_cast<int64_t>(0LL), (ben::String("Queued ") + ben::to_str(kind) + ben::String(" job")));
                      return http__http_json(static_cast<int64_t>(201LL), json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), jid), json__kv(ben::String("status"), ben::String("queued")))));
                    }
                    auto jobs = db__list_jobs(dbh);
                    ben::Array<ben::String> items;
                    { auto __ben_iter = jobs;
                    for (const auto& j : __ben_iter) {
                      items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), j.id), json__kv(ben::String("kind"), j.kind), json__kv_int(ben::String("work_id"), j.work_id), json__kv(ben::String("title"), j.work_title), json__kv(ben::String("status"), ben::RsValue::field_or_status(j)), json__kv_int(ben::String("progress_pct"), j.progress_pct), json__kv(ben::String("message"), __ben_field_or_msg(j)))));
                    } }
                    return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                  } else {
                    if ((path == ben::String("/api/activity"))) {
                      auto jobs = db__list_jobs(dbh);
                      ben::Array<ben::String> items;
                      { auto __ben_iter = jobs;
                      for (const auto& j : __ben_iter) {
                        items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), j.id), json__kv(ben::String("kind"), j.kind), json__kv(ben::String("title"), j.work_title), json__kv(ben::String("status"), ben::RsValue::field_or_status(j)))));
                      } }
                      return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                    } else {
                      if ((path == ben::String("/api/downloads"))) {
                        if ((req.method == ben::String("POST"))) {
                          auto did = ben::or_else(json__get(req.body, ben::String("id")), ben::String("dl-custom"));
                          auto dname = ben::or_else(json__get(req.body, ben::String("name")), ben::String("New Download"));
                          auto dkind = ben::or_else(json__get(req.body, ben::String("kind")), ben::String("ebook"));
                          auto dsrc = ben::or_else(json__get(req.body, ben::String("source")), ben::String("Standard Ebooks"));
                          db__add_download(dbh, did, dname, dkind, dsrc, ben::String("downloading"), static_cast<int64_t>(10LL), static_cast<int64_t>(1048576LL));
                          return http__http_json(static_cast<int64_t>(201LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), did), json__kv(ben::String("state"), ben::String("downloading")))));
                        }
                        auto dls = db__list_downloads(dbh);
                        ben::Array<ben::String> items;
                        { auto __ben_iter = dls;
                        for (const auto& d : __ben_iter) {
                          items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), d.id), json__kv(ben::String("name"), d.name), json__kv(ben::String("kind"), d.kind), json__kv(ben::String("source"), d.source), json__kv(ben::String("state"), d.state), json__kv_int(ben::String("progress_pct"), d.progress_pct), json__kv_int(ben::String("size"), d.size_bytes))));
                        } }
                        return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                      } else {
                        if ((ben::str_starts_with(path, ben::String("/api/downloads/")) && (req.method == ben::String("DELETE")))) {
                          auto did = ben::ben_slice(path, __ben_field_or_len(ben::String("/api/downloads/")), static_cast<int64_t>(path.size()));
                          db__delete_download(dbh, did);
                          return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("deleted"), true), json__kv(ben::String("id"), did))));
                        } else {
                          if ((path == ben::String("/api/inbox"))) {
                            auto s = db__load_settings(dbh);
                            return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("import_dir"), s.import_dir), json__kv(ben::String("inbox_dir"), s.inbox_dir), json__kv_int(ben::String("pending"), static_cast<int64_t>(0LL)))));
                          } else {
                            if (((path == ben::String("/api/discover")) || (path == ben::String("/api/search")))) {
                              auto sq = server___query_param(query, ben::String("q"));
                              auto s = db__load_settings(dbh);
                              auto hits = library__discover_catalog(sq, s);
                              ben::Array<ben::String> items;
                              { auto __ben_iter = hits;
                              for (const auto& h : __ben_iter) {
                                items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), h.id), json__kv(ben::String("title"), h.title), json__kv(ben::String("author"), h.author), json__kv(ben::String("kind"), h.kind), json__kv(ben::String("source"), h.source), json__kv(ben::String("format"), h.format), json__kv_int(ben::String("size"), h.size_bytes), json__kv_int(ben::String("seeders"), h.seeders))));
                              } }
                              return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                            } else {
                              if ((path == ben::String("/api/mirrors"))) {
                                auto s = db__load_settings(dbh);
                                return http__http_json(static_cast<int64_t>(200LL), indexers__mirrors_status_json(s));
                              } else {
                                if ((path == ben::String("/api/vpn/status"))) {
                                  auto s = db__load_settings(dbh);
                                  return http__http_json(static_cast<int64_t>(200LL), indexers__vpn_status_json(s.vpn_enabled, s.proxy_url));
                                } else {
                                  if ((path == ben::String("/api/shows"))) {
                                    if ((req.method == ben::String("POST"))) {
                                      auto st = ben::or_else(json__get(req.body, ben::String("title")), ben::String("Subscribed Show"));
                                      auto au = ben::or_else(json__get(req.body, ben::String("author")), ben::String("RSS"));
                                      auto cat = ben::or_else(json__get(req.body, ben::String("category")), ben::String("Podcast"));
                                      auto fu = ben::or_else(json__get(req.body, ben::String("feed_url")), ben::String("https://example.com/feed.xml"));
                                      db__add_show(dbh, st, au, cat, fu);
                                      return http__http_json(static_cast<int64_t>(201LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("title"), st), json__kv(ben::String("feed_url"), fu))));
                                    }
                                    auto shows = db__list_shows(dbh);
                                    ben::Array<ben::String> items;
                                    { auto __ben_iter = shows;
                                    for (const auto& sh : __ben_iter) {
                                      items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), sh.id), json__kv(ben::String("title"), sh.title), json__kv(ben::String("author"), sh.author), json__kv(ben::String("category"), sh.category), json__kv_int(ben::String("episodes"), sh.episode_count), json__kv_bool(ben::String("auto_ad_skip"), sh.auto_ad_skip))));
                                    } }
                                    return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                                  } else {
                                    if ((path == ben::String("/api/episodes"))) {
                                      auto eps = db__list_episodes(dbh);
                                      ben::Array<ben::String> items;
                                      { auto __ben_iter = eps;
                                      for (const auto& ep : __ben_iter) {
                                        items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), ep.id), json__kv_int(ben::String("show_id"), ep.show_id), json__kv(ben::String("show_title"), ep.show_title), json__kv(ben::String("title"), ep.title), json__kv(ben::String("published"), ep.published), json__kv_int(ben::String("duration_secs"), ep.duration_secs), json__kv_int(ben::String("progress_secs"), ep.progress_secs), json__kv_int(ben::String("ad_segments"), ep.ad_segments), json__kv(ben::String("summary"), ep.summary))));
                                      } }
                                      return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                                    } else {
                                      if ((path == ben::String("/api/briefing"))) {
                                        auto segs = library__daily_briefing_segments();
                                        ben::Array<ben::String> items;
                                        { auto __ben_iter = segs;
                                        for (const auto& seg : __ben_iter) {
                                          items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("index"), seg.index), json__kv(ben::String("topic"), seg.topic), json__kv(ben::String("headline"), seg.headline), json__kv(ben::String("source"), seg.source), json__kv_int(ben::String("start_sec"), seg.start_sec), json__kv_int(ben::String("duration_secs"), seg.duration_secs), json__kv(ben::String("speaker"), seg.speaker))));
                                        } }
                                        return http__http_json(static_cast<int64_t>(200LL), json__arr(items));
                                      } else {
                                        if (((path == ben::String("/api/assistant/ask")) && (req.method == ben::String("POST")))) {
                                          auto q = ben::or_else(json__get(req.body, ben::String("question")), ben::String(""));
                                          auto wid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(json__get(req.body, ben::String("work_id")), ben::String("1")))), static_cast<int64_t>(1LL));
                                          auto wd = db__get_work_detail(dbh, wid);
                                          auto ans = (ben::String("Based on ") + ben::to_str(wd.summary.title) + ben::String(" up to chapter ") + ben::to_str((wd.position.chapter + static_cast<int64_t>(1LL))) + ben::String(", sentence ") + ben::to_str((wd.position.sentence + static_cast<int64_t>(1LL))) + ben::String(": your question '") + ben::to_str(q) + ben::String("' relates to the opening scene without spoiling later chapters."));
                                          return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("answer"), ans), json__kv_int(ben::String("work_id"), wid))));
                                        } else {
                                          if ((path == ben::String("/styles.css"))) {
                                            auto css_p = (ben::to_str(web_dir) + ben::String("/styles.css"));
                                            if (fs__path_exists(css_p)) {
                                              auto css = ben::or_else(fs__read_text(css_p), ben::String(""));
                                              return HttpResponse{static_cast<int64_t>(200LL), ben::String("text/css; charset=utf-8"), ben::move(css)};
                                            }
                                            return HttpResponse{static_cast<int64_t>(200LL), ben::String("text/css; charset=utf-8"), web_bundle__generate_css()};
                                          } else {
                                            if ((!ben::str_starts_with(path, ben::String("/api/")))) {
                                              auto idx_p = (ben::to_str(web_dir) + ben::String("/index.html"));
                                              if (fs__path_exists(idx_p)) {
                                                auto html = ben::or_else(fs__read_text(idx_p), ben::String(""));
                                                return http__http_html(static_cast<int64_t>(200LL), html);
                                              }
                                              return http__http_html(static_cast<int64_t>(200LL), web_bundle__generate_index_html());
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
  BEN_TRACE_LINE(382);
  return http__http_json(static_cast<int64_t>(404LL), json__obj([&]() { auto _v0 = json__kv(ben::String("error"), ben::String("not found")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
}

ben::Array<ben::String> server__parse_listen_addr(const ben::String& addr) {
  BEN_TRACE_FN("server__parse_listen_addr", "src/server.ben", 384);
  BEN_TRACE_LINE(385);
  auto parts = ben::str_split(addr, ben::String(":"));
  BEN_TRACE_LINE(386);
  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
    return ben::make_arr_or_tup(ben::get_idx<0>(parts), parts[(__ben_field_or_len(parts) - static_cast<int64_t>(1LL))]);
  }
  BEN_TRACE_LINE(388);
  return ben::make_arr_or_tup(ben::String("127.0.0.1"), ben::String("8484"));
}

int64_t server__serve_forever(const ben::String& listen_addr, const ben::String& data_dir, const ben::String& web_dir) {
  BEN_TRACE_FN("server__serve_forever", "src/server.ben", 390);
  BEN_TRACE_LINE(391);
  auto dbh = db__open_db(data_dir);
  BEN_TRACE_LINE(392);
  db__seed_starter_library(dbh);
  BEN_TRACE_LINE(393);
  web_bundle__ensure_bundle(web_dir);
  BEN_TRACE_LINE(395);
  auto hp = server__parse_listen_addr(listen_addr);
  BEN_TRACE_LINE(396);
  auto host = ben::get_idx<0>(hp);
  BEN_TRACE_LINE(397);
  auto port = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(hp))), static_cast<int64_t>(8484LL));
  BEN_TRACE_LINE(398);
  auto lres = net__net_listen(host, port);
  BEN_TRACE_LINE(399);
  if ((!static_cast<bool>(lres))) {
    ben::print((ben::String("duet: failed to bind ") + ben::to_str(listen_addr)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(402);
  auto lfd = lres.unwrap();
  BEN_TRACE_LINE(403);
  ben::print((ben::String("duet: listening on http://") + ben::to_str(host) + ben::String(":") + ben::to_str(port) + ben::String(" (data_dir=") + ben::to_str(data_dir) + ben::String(", web_dir=") + ben::to_str(web_dir) + ben::String(")")));
  BEN_TRACE_LINE(405);
  auto running = true;
  BEN_TRACE_LINE(406);
  while (running) {
    auto ares = net__net_accept(lfd);
    if ((!static_cast<bool>(ares))) {
      break;
    }
    auto cfd = ares.unwrap();
    auto raw = net__net_read(cfd, static_cast<int64_t>(16384LL));
    if ((!raw.empty())) {
      auto req = http__http_parse_request(raw);
      auto resp = server__handle_request(dbh, web_dir, req);
      (void)(net__net_write(cfd, http__http_format_response(resp)));
    }
    net__net_close(cfd);
  }
  BEN_TRACE_LINE(417);
  net__net_close(lfd);
  BEN_TRACE_LINE(418);
  return static_cast<int64_t>(0LL);
}

