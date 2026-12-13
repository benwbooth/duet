#include "ben_common.hpp"

ben::String db___esc(const ben::String& s) {
  BEN_TRACE_FN("db___esc", "src/db.ben", 9);
  BEN_TRACE_LINE(10);
  auto out = string__replace(s, ben::make_arr_or_tup(ben::String("\\"), ben::String("\\\\")));
  BEN_TRACE_LINE(11);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("\t"), ben::String("\\t")));
  BEN_TRACE_LINE(12);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("\n"), ben::String("\\n")));
  BEN_TRACE_LINE(13);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("\r"), ben::String("")));
  BEN_TRACE_LINE(14);
  return out;
}

ben::String db___unesc(const ben::String& s) {
  BEN_TRACE_FN("db___unesc", "src/db.ben", 16);
  BEN_TRACE_LINE(17);
  auto out = string__replace(s, ben::make_arr_or_tup(ben::String("\\n"), ben::String("\n")));
  BEN_TRACE_LINE(18);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("\\t"), ben::String("\t")));
  BEN_TRACE_LINE(19);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("\\\\"), ben::String("\\")));
  BEN_TRACE_LINE(20);
  return out;
}

int64_t db___to_i64(const ben::String& s, int64_t fallback) {
  BEN_TRACE_FN("db___to_i64", "src/db.ben", 22);
  BEN_TRACE_LINE(23);
  return ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(s.trim())), fallback);
}

bool db___to_bool(const ben::String& s) {
  BEN_TRACE_FN("db___to_bool", "src/db.ben", 25);
  BEN_TRACE_LINE(26);
  auto t = s.trim();
  BEN_TRACE_LINE(27);
  return ((t == ben::String("1")) || (t == ben::String("true")));
}

ben::String db___bool_i(bool b) {
  BEN_TRACE_FN("db___bool_i", "src/db.ben", 29);
  BEN_TRACE_LINE(30);
  if (b) {
    return ben::String("1");
  }
  BEN_TRACE_LINE(32);
  return ben::String("0");
}

Db db__open_db(const ben::String& data_dir) {
  BEN_TRACE_FN("db__open_db", "src/db.ben", 34);
  BEN_TRACE_LINE(35);
  (void)(fs__mkdir_p(data_dir));
  BEN_TRACE_LINE(36);
  auto db_path = (ben::to_str(data_dir) + ben::String("/duet.db"));
  BEN_TRACE_LINE(37);
  auto db = sqlite__open(db_path);
  BEN_TRACE_LINE(38);
  if ((!sqlite__is_open(db))) {
    return db;
  }
  BEN_TRACE_LINE(40);
  (void)(sqlite__exec(db, ben::String("PRAGMA foreign_keys = ON;")));
  BEN_TRACE_LINE(41);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS works (id INTEGER PRIMARY KEY, title TEXT NOT NULL, author TEXT DEFAULT '', series TEXT DEFAULT '', series_index INTEGER DEFAULT 0, year INTEGER DEFAULT 0, pages INTEGER DEFAULT 0, description TEXT DEFAULT '', match_key TEXT NOT NULL);")));
  BEN_TRACE_LINE(42);
  (void)(sqlite__exec(db, ben::String("CREATE INDEX IF NOT EXISTS works_match ON works(match_key);")));
  BEN_TRACE_LINE(43);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS assets (id INTEGER PRIMARY KEY, work_id INTEGER NOT NULL REFERENCES works(id) ON DELETE CASCADE, kind TEXT NOT NULL, format TEXT NOT NULL, path TEXT NOT NULL UNIQUE, size_bytes INTEGER NOT NULL DEFAULT 0, duration_secs INTEGER NOT NULL DEFAULT 0, origin TEXT NOT NULL DEFAULT 'scan');")));
  BEN_TRACE_LINE(44);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS tracks (asset_id INTEGER NOT NULL REFERENCES assets(id) ON DELETE CASCADE, idx INTEGER NOT NULL, title TEXT NOT NULL, duration_secs INTEGER NOT NULL, url TEXT NOT NULL DEFAULT '', PRIMARY KEY (asset_id, idx));")));
  BEN_TRACE_LINE(45);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS positions (work_id INTEGER PRIMARY KEY REFERENCES works(id) ON DELETE CASCADE, chapter INTEGER NOT NULL DEFAULT 0, sentence INTEGER NOT NULL DEFAULT 0, track INTEGER NOT NULL DEFAULT 0, seconds INTEGER NOT NULL DEFAULT 0, fraction_pct INTEGER NOT NULL DEFAULT 0);")));
  BEN_TRACE_LINE(46);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS sync_spans (work_id INTEGER NOT NULL REFERENCES works(id) ON DELETE CASCADE, chapter INTEGER NOT NULL, sentence INTEGER NOT NULL, track INTEGER NOT NULL, start_sec INTEGER NOT NULL, end_sec INTEGER NOT NULL);")));
  BEN_TRACE_LINE(47);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS cast_members (id INTEGER PRIMARY KEY, work_id INTEGER NOT NULL REFERENCES works(id) ON DELETE CASCADE, name TEXT NOT NULL, description TEXT NOT NULL DEFAULT '', voice TEXT NOT NULL DEFAULT '', is_narrator INTEGER NOT NULL DEFAULT 0);")));
  BEN_TRACE_LINE(48);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS jobs (id INTEGER PRIMARY KEY, kind TEXT NOT NULL, work_id INTEGER NOT NULL, work_title TEXT NOT NULL DEFAULT '', status TEXT NOT NULL DEFAULT 'queued', progress_pct INTEGER NOT NULL DEFAULT 0, message TEXT NOT NULL DEFAULT '');")));
  BEN_TRACE_LINE(49);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS downloads (id TEXT PRIMARY KEY, name TEXT NOT NULL, kind TEXT NOT NULL, source TEXT NOT NULL, state TEXT NOT NULL, progress_pct INTEGER NOT NULL DEFAULT 0, size_bytes INTEGER NOT NULL DEFAULT 0, error_msg TEXT NOT NULL DEFAULT '');")));
  BEN_TRACE_LINE(50);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS shows (id INTEGER PRIMARY KEY, title TEXT NOT NULL, author TEXT NOT NULL DEFAULT '', category TEXT NOT NULL DEFAULT '', feed_url TEXT NOT NULL UNIQUE, auto_ad_skip INTEGER NOT NULL DEFAULT 1);")));
  BEN_TRACE_LINE(51);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS episodes (id INTEGER PRIMARY KEY, show_id INTEGER NOT NULL REFERENCES shows(id) ON DELETE CASCADE, title TEXT NOT NULL, published TEXT NOT NULL DEFAULT '', duration_secs INTEGER NOT NULL DEFAULT 0, progress_secs INTEGER NOT NULL DEFAULT 0, has_ad_scan INTEGER NOT NULL DEFAULT 0, ad_segments INTEGER NOT NULL DEFAULT 0, summary TEXT NOT NULL DEFAULT '');")));
  BEN_TRACE_LINE(52);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS settings (id INTEGER PRIMARY KEY CHECK (id = 1), data TEXT NOT NULL);")));
  BEN_TRACE_LINE(53);
  return db;
}

ben::String db___settings_to_json(const DuetSettings& s) {
  BEN_TRACE_FN("db___settings_to_json", "src/db.ben", 55);
  BEN_TRACE_LINE(56);
  ben::Array<ben::String> dirs;
  BEN_TRACE_LINE(57);
  { auto __ben_iter = s.library_dirs;
  for (const auto& d : __ben_iter) {
    dirs.push_back(json__quote(d));
  } }
  BEN_TRACE_LINE(59);
  auto fields = ben::make_arr_or_tup(json__kv(ben::String("library_dirs_raw"), ben::str_join(s.library_dirs, ben::String("|"))), json__kv(ben::String("import_dir"), s.import_dir), json__kv(ben::String("inbox_dir"), s.inbox_dir), json__kv(ben::String("proxy_url"), s.proxy_url), json__kv_bool(ben::String("setup_done"), s.setup_done), json__kv_bool(ben::String("src_gutenberg"), s.src_gutenberg), json__kv_bool(ben::String("src_standard_ebooks"), s.src_standard_ebooks), json__kv_bool(ben::String("src_internet_archive"), s.src_internet_archive), json__kv_bool(ben::String("src_librivox"), s.src_librivox), json__kv_bool(ben::String("src_annas_archive"), s.src_annas_archive), json__kv_bool(ben::String("src_libgen"), s.src_libgen), json__kv_bool(ben::String("src_audiobookbay"), s.src_audiobookbay), json__kv_bool(ben::String("qbit_enabled"), s.qbit_enabled), json__kv(ben::String("qbit_url"), s.qbit_url), json__kv_bool(ben::String("vpn_enabled"), s.vpn_enabled), json__kv(ben::String("chat_endpoint"), s.chat_endpoint), json__kv(ben::String("chat_model"), s.chat_model), json__kv(ben::String("tts_endpoint"), s.tts_endpoint), json__kv(ben::String("reader_theme"), s.reader_theme), json__kv_int(ben::String("reader_font_size"), s.reader_font_size), json__kv(ben::String("reader_layout"), s.reader_layout), json__kv_bool(ben::String("reader_follow_audio"), s.reader_follow_audio), json__kv_bool(ben::String("reader_page_curl"), s.reader_page_curl), json__kv_bool(ben::String("eink_mode"), s.eink_mode), json__kv_bool(ben::String("dark_ui"), s.dark_ui));
  BEN_TRACE_LINE(86);
  return json__obj(fields);
}

ben::String db__settings_to_json(const DuetSettings& s) {
  BEN_TRACE_FN("db__settings_to_json", "src/db.ben", 88);
  BEN_TRACE_LINE(89);
  return db___settings_to_json(s);
}

void db__save_settings(const Db& db, const DuetSettings& s) {
  BEN_TRACE_FN("db__save_settings", "src/db.ben", 91);
  BEN_TRACE_LINE(92);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(94);
  auto raw = db___settings_to_json(s);
  BEN_TRACE_LINE(95);
  auto sql = (ben::String("INSERT INTO settings (id, data) VALUES (1, ") + ben::to_str(sqlite__sql_quote(raw)) + ben::String(") ON CONFLICT(id) DO UPDATE SET data = excluded.data;"));
  BEN_TRACE_LINE(96);
  (void)(sqlite__exec(db, sql));
}

DuetSettings db__load_settings(const Db& db) {
  BEN_TRACE_FN("db__load_settings", "src/db.ben", 98);
  BEN_TRACE_LINE(99);
  auto s = models__default_settings();
  BEN_TRACE_LINE(100);
  if ((!sqlite__is_open(db))) {
    return s;
  }
  BEN_TRACE_LINE(102);
  auto rows = sqlite__query(db, ben::String("SELECT data FROM settings WHERE id = 1;"));
  BEN_TRACE_LINE(103);
  if (rows.empty()) {
    db__save_settings(db, s);
    return s;
  }
  BEN_TRACE_LINE(106);
  auto raw = ben::get_idx<0>(ben::get_idx<0>(rows));
  BEN_TRACE_LINE(107);
  auto dirs_raw = ben::or_else(json__get(raw, ben::String("library_dirs_raw")), ben::String(""));
  BEN_TRACE_LINE(108);
  if ((!dirs_raw.empty())) {
    ben::Array<ben::String> dirs;
    { auto __ben_iter = ben::str_split(dirs_raw, ben::String("|"));
    for (const auto& part : __ben_iter) {
      auto t = part.trim();
      if ((!t.empty())) {
        dirs.push_back(t);
      }
    } }
    s.library_dirs = ben::move(dirs);
  } else {
    if (ben::contains_any(raw, ben::String("\"library_dirs_raw\":\"\""))) {
      s.library_dirs = {};
    }
  }
  BEN_TRACE_LINE(117);
  s.import_dir = ben::or_else(json__get(raw, ben::String("import_dir")), s.import_dir);
  BEN_TRACE_LINE(118);
  s.inbox_dir = ben::or_else(json__get(raw, ben::String("inbox_dir")), s.inbox_dir);
  BEN_TRACE_LINE(119);
  s.proxy_url = ben::or_else(json__get(raw, ben::String("proxy_url")), s.proxy_url);
  BEN_TRACE_LINE(120);
  s.setup_done = (ben::or_else(json__get(raw, ben::String("setup_done")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(121);
  s.src_gutenberg = (ben::or_else(json__get(raw, ben::String("src_gutenberg")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(122);
  s.src_standard_ebooks = (ben::or_else(json__get(raw, ben::String("src_standard_ebooks")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(123);
  s.src_internet_archive = (ben::or_else(json__get(raw, ben::String("src_internet_archive")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(124);
  s.src_librivox = (ben::or_else(json__get(raw, ben::String("src_librivox")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(125);
  s.src_annas_archive = (ben::or_else(json__get(raw, ben::String("src_annas_archive")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(126);
  s.src_libgen = (ben::or_else(json__get(raw, ben::String("src_libgen")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(127);
  s.src_audiobookbay = (ben::or_else(json__get(raw, ben::String("src_audiobookbay")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(128);
  s.qbit_enabled = (ben::or_else(json__get(raw, ben::String("qbit_enabled")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(129);
  s.qbit_url = ben::or_else(json__get(raw, ben::String("qbit_url")), s.qbit_url);
  BEN_TRACE_LINE(130);
  s.vpn_enabled = (ben::or_else(json__get(raw, ben::String("vpn_enabled")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(131);
  s.chat_endpoint = ben::or_else(json__get(raw, ben::String("chat_endpoint")), s.chat_endpoint);
  BEN_TRACE_LINE(132);
  s.chat_model = ben::or_else(json__get(raw, ben::String("chat_model")), s.chat_model);
  BEN_TRACE_LINE(133);
  s.tts_endpoint = ben::or_else(json__get(raw, ben::String("tts_endpoint")), s.tts_endpoint);
  BEN_TRACE_LINE(134);
  s.reader_theme = ben::or_else(json__get(raw, ben::String("reader_theme")), s.reader_theme);
  BEN_TRACE_LINE(135);
  auto fs_s = ben::or_else(json__get(raw, ben::String("reader_font_size")), ben::String("16"));
  BEN_TRACE_LINE(136);
  s.reader_font_size = db___to_i64(fs_s, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(137);
  s.reader_layout = ben::or_else(json__get(raw, ben::String("reader_layout")), s.reader_layout);
  BEN_TRACE_LINE(138);
  s.reader_follow_audio = (ben::or_else(json__get(raw, ben::String("reader_follow_audio")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(139);
  s.reader_page_curl = (ben::or_else(json__get(raw, ben::String("reader_page_curl")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(140);
  s.eink_mode = (ben::or_else(json__get(raw, ben::String("eink_mode")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(141);
  s.dark_ui = (ben::or_else(json__get(raw, ben::String("dark_ui")), ben::String("true")) == ben::String("true"));
  BEN_TRACE_LINE(142);
  return s;
}

ben::Array<WorkSummary> db__list_works(const Db& db) {
  BEN_TRACE_FN("db__list_works", "src/db.ben", 144);
  BEN_TRACE_LINE(145);
  ben::Array<WorkSummary> out;
  BEN_TRACE_LINE(146);
  if ((!sqlite__is_open(db))) {
    return out;
  }
  BEN_TRACE_LINE(148);
  auto q = ben::String("SELECT w.id, w.title, COALESCE(w.author,''), COALESCE(w.series,''), w.series_index, w.year, EXISTS(SELECT 1 FROM assets a WHERE a.work_id=w.id AND a.kind='ebook'), EXISTS(SELECT 1 FROM assets a WHERE a.work_id=w.id AND a.kind='audiobook'), EXISTS(SELECT 1 FROM assets a WHERE a.work_id=w.id AND a.kind='audiobook' AND a.origin!='generated'), EXISTS(SELECT 1 FROM assets a WHERE a.work_id=w.id AND a.kind='audiobook' AND a.origin='generated'), EXISTS(SELECT 1 FROM sync_spans s WHERE s.work_id=w.id), COALESCE((SELECT p.fraction_pct FROM positions p WHERE p.work_id=w.id), 0) FROM works w ORDER BY (SELECT COALESCE(p2.fraction_pct, 0) FROM positions p2 WHERE p2.work_id=w.id) DESC, w.id ASC;");
  BEN_TRACE_LINE(149);
  auto rows = sqlite__query(db, q);
  BEN_TRACE_LINE(150);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(12LL))) {
      auto title = db___unesc(ben::get_idx<1>(r));
      out.push_back(WorkSummary{db___to_i64(ben::get_idx<0>(r), static_cast<int64_t>(0LL)), title, db___unesc(ben::get_idx<2>(r)), db___unesc(ben::get_idx<3>(r)), db___to_i64(ben::get_idx<4>(r), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<5>(r), static_cast<int64_t>(0LL)), db___to_bool(r[static_cast<int64_t>(6LL)]), db___to_bool(r[static_cast<int64_t>(7LL)]), db___to_bool(r[static_cast<int64_t>(8LL)]), db___to_bool(r[static_cast<int64_t>(9LL)]), db___to_bool(r[static_cast<int64_t>(10LL)]), db___to_i64(r[static_cast<int64_t>(11LL)], static_cast<int64_t>(0LL)), models__hue_of(title)});
    }
  } }
  BEN_TRACE_LINE(168);
  return out;
}

WorkDetail db__get_work_detail(const Db& db, int64_t work_id) {
  BEN_TRACE_FN("db__get_work_detail", "src/db.ben", 170);
  BEN_TRACE_LINE(171);
  auto sum = WorkSummary{work_id, ben::String("Unknown Book"), ben::String(""), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, false, false, false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL)};
  BEN_TRACE_LINE(176);
  auto desc = ben::String("");
  BEN_TRACE_LINE(177);
  int64_t pages = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(178);
  ben::Array<Asset> assets;
  BEN_TRACE_LINE(179);
  auto pos = Position{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(180);
  ben::Array<CastMember> cast;
  BEN_TRACE_LINE(181);
  ben::Array<SyncSpan> spans;
  BEN_TRACE_LINE(183);
  if (sqlite__is_open(db)) {
    auto wr = sqlite__query(db, (ben::String("SELECT id, title, COALESCE(author,''), COALESCE(series,''), series_index, year, pages, COALESCE(description,'') FROM works WHERE id = ") + ben::to_str(work_id) + ben::String(";")));
    if (((!wr.empty()) && (__ben_field_or_len(ben::get_idx<0>(wr)) >= static_cast<int64_t>(8LL)))) {
      auto t = db___unesc(ben::get_idx<1>(ben::get_idx<0>(wr)));
      sum.title = t;
      sum.author = db___unesc(ben::get_idx<2>(ben::get_idx<0>(wr)));
      sum.series = db___unesc(ben::get_idx<3>(ben::get_idx<0>(wr)));
      sum.series_index = db___to_i64(ben::get_idx<4>(ben::get_idx<0>(wr)), static_cast<int64_t>(0LL));
      sum.year = db___to_i64(ben::get_idx<5>(ben::get_idx<0>(wr)), static_cast<int64_t>(0LL));
      pages = db___to_i64(ben::get_idx<0>(wr)[static_cast<int64_t>(6LL)], static_cast<int64_t>(0LL));
      desc = db___unesc(ben::get_idx<0>(wr)[static_cast<int64_t>(7LL)]);
      sum.cover_hue = models__hue_of(t);
    }
    auto ar = sqlite__query(db, (ben::String("SELECT id, work_id, kind, format, path, size_bytes, duration_secs, origin FROM assets WHERE work_id = ") + ben::to_str(work_id) + ben::String(" ORDER BY kind DESC, id ASC;")));
    { auto __ben_iter = ar;
    for (const auto& row : __ben_iter) {
      if ((__ben_field_or_len(row) >= static_cast<int64_t>(8LL))) {
        auto aid = db___to_i64(ben::get_idx<0>(row), static_cast<int64_t>(0LL));
        auto akind = ben::get_idx<2>(row);
        auto aorig = row[static_cast<int64_t>(7LL)];
        if ((akind == ben::String("ebook"))) {
          sum.has_ebook = true;
        } else {
          if ((akind == ben::String("audiobook"))) {
            sum.has_audiobook = true;
            if ((aorig == ben::String("generated"))) {
              sum.has_cast = true;
            } else {
              sum.has_narration = true;
            }
          }
        }
        ben::Array<Track> trks;
        auto tr = sqlite__query(db, (ben::String("SELECT idx, title, duration_secs, url FROM tracks WHERE asset_id = ") + ben::to_str(aid) + ben::String(" ORDER BY idx ASC;")));
        { auto __ben_iter = tr;
        for (const auto& trow : __ben_iter) {
          if ((__ben_field_or_len(trow) >= static_cast<int64_t>(4LL))) {
            trks.push_back(Track{db___to_i64(ben::get_idx<0>(trow), static_cast<int64_t>(0LL)), db___unesc(ben::get_idx<1>(trow)), db___to_i64(ben::get_idx<2>(trow), static_cast<int64_t>(0LL)), db___unesc(ben::get_idx<3>(trow))});
          }
        } }
        assets.push_back(Asset{aid, work_id, akind, ben::get_idx<3>(row), db___unesc(ben::get_idx<4>(row)), db___to_i64(ben::get_idx<5>(row), static_cast<int64_t>(0LL)), db___to_i64(row[static_cast<int64_t>(6LL)], static_cast<int64_t>(0LL)), aorig, trks});
      }
    } }
    auto pr = sqlite__query(db, (ben::String("SELECT chapter, sentence, track, seconds, fraction_pct FROM positions WHERE work_id = ") + ben::to_str(work_id) + ben::String(";")));
    if (((!pr.empty()) && (__ben_field_or_len(ben::get_idx<0>(pr)) >= static_cast<int64_t>(5LL)))) {
      pos = Position{db___to_i64(ben::get_idx<0>(ben::get_idx<0>(pr)), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<1>(ben::get_idx<0>(pr)), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<2>(ben::get_idx<0>(pr)), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<3>(ben::get_idx<0>(pr)), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<4>(ben::get_idx<0>(pr)), static_cast<int64_t>(0LL))};
      sum.progress_pct = pos.fraction_pct;
    }
    auto cr = sqlite__query(db, (ben::String("SELECT id, name, description, voice, is_narrator FROM cast_members WHERE work_id = ") + ben::to_str(work_id) + ben::String(" ORDER BY is_narrator DESC, id ASC;")));
    { auto __ben_iter = cr;
    for (const auto& crow : __ben_iter) {
      if ((__ben_field_or_len(crow) >= static_cast<int64_t>(5LL))) {
        cast.push_back(CastMember{db___to_i64(ben::get_idx<0>(crow), static_cast<int64_t>(0LL)), db___unesc(ben::get_idx<1>(crow)), db___unesc(ben::get_idx<2>(crow)), db___unesc(ben::get_idx<3>(crow)), db___to_bool(ben::get_idx<4>(crow))});
      }
    } }
    auto sr = sqlite__query(db, (ben::String("SELECT chapter, sentence, track, start_sec, end_sec FROM sync_spans WHERE work_id = ") + ben::to_str(work_id) + ben::String(" ORDER BY chapter ASC, sentence ASC;")));
    { auto __ben_iter = sr;
    for (const auto& srow : __ben_iter) {
      if ((__ben_field_or_len(srow) >= static_cast<int64_t>(5LL))) {
        spans.push_back(SyncSpan{db___to_i64(ben::get_idx<0>(srow), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<1>(srow), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<2>(srow), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<3>(srow), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<4>(srow), static_cast<int64_t>(0LL))});
      }
    } }
    if ((!spans.empty())) {
      sum.has_sync = true;
    }
  }
  BEN_TRACE_LINE(246);
  return WorkDetail{ben::move(sum), ben::move(desc), pages, ben::make_arr_or_tup(ben::String("Classic"), ben::String("Literature")), ben::move(assets), ben::move(pos), ben::move(cast), ben::move(spans)};
}

void db__save_position(const Db& db, int64_t work_id, const Position& pos) {
  BEN_TRACE_FN("db__save_position", "src/db.ben", 251);
  BEN_TRACE_LINE(252);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(254);
  auto sql = (ben::String("INSERT INTO positions (work_id, chapter, sentence, track, seconds, fraction_pct) VALUES (") + ben::to_str(work_id) + ben::String(", ") + ben::to_str(pos.chapter) + ben::String(", ") + ben::to_str(pos.sentence) + ben::String(", ") + ben::to_str(pos.track) + ben::String(", ") + ben::to_str(pos.seconds) + ben::String(", ") + ben::to_str(pos.fraction_pct) + ben::String(") ON CONFLICT(work_id) DO UPDATE SET chapter=excluded.chapter, sentence=excluded.sentence, track=excluded.track, seconds=excluded.seconds, fraction_pct=excluded.fraction_pct;"));
  BEN_TRACE_LINE(255);
  (void)(sqlite__exec(db, sql));
}

int64_t db__upsert_work_and_asset(const Db& db, const ben::String& title, const ben::String& author, int64_t year, const ben::String& desc, const ben::String& kind, const ben::String& fmt, const ben::String& fpath, int64_t size_bytes, int64_t dur_secs, const ben::String& origin) {
  BEN_TRACE_FN("db__upsert_work_and_asset", "src/db.ben", 257);
  BEN_TRACE_LINE(258);
  if ((!sqlite__is_open(db))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(260);
  auto mk = models__match_key(title, author);
  BEN_TRACE_LINE(261);
  auto existing = sqlite__query(db, (ben::String("SELECT id FROM works WHERE match_key = ") + ben::to_str(sqlite__sql_quote(mk)) + ben::String(" LIMIT 1;")));
  BEN_TRACE_LINE(262);
  int64_t wid = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(263);
  if (existing.empty()) {
    (void)(sqlite__exec(db, (ben::String("INSERT INTO works (title, author, year, description, match_key) VALUES (") + ben::to_str(sqlite__sql_quote(db___esc(title))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(author))) + ben::String(", ") + ben::to_str(year) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(desc))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(mk)) + ben::String(");"))));
    auto r2 = sqlite__query(db, ben::String("SELECT last_insert_rowid();"));
    if ((!r2.empty())) {
      wid = db___to_i64(ben::get_idx<0>(ben::get_idx<0>(r2)), static_cast<int64_t>(0LL));
    }
  } else {
    wid = db___to_i64(ben::get_idx<0>(ben::get_idx<0>(existing)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(271);
  auto a_ex = sqlite__query(db, (ben::String("SELECT id FROM assets WHERE path = ") + ben::to_str(sqlite__sql_quote(db___esc(fpath))) + ben::String(";")));
  BEN_TRACE_LINE(272);
  if (a_ex.empty()) {
    (void)(sqlite__exec(db, (ben::String("INSERT INTO assets (work_id, kind, format, path, size_bytes, duration_secs, origin) VALUES (") + ben::to_str(wid) + ben::String(", ") + ben::to_str(sqlite__sql_quote(kind)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(fmt)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(fpath))) + ben::String(", ") + ben::to_str(size_bytes) + ben::String(", ") + ben::to_str(dur_secs) + ben::String(", ") + ben::to_str(sqlite__sql_quote(origin)) + ben::String(");"))));
  }
  BEN_TRACE_LINE(274);
  return wid;
}

ben::Array<JobItem> db__list_jobs(const Db& db) {
  BEN_TRACE_FN("db__list_jobs", "src/db.ben", 276);
  BEN_TRACE_LINE(277);
  ben::Array<JobItem> out;
  BEN_TRACE_LINE(278);
  if ((!sqlite__is_open(db))) {
    return out;
  }
  BEN_TRACE_LINE(280);
  auto rows = sqlite__query(db, ben::String("SELECT id, kind, work_id, work_title, status, progress_pct, message FROM jobs ORDER BY id DESC;"));
  BEN_TRACE_LINE(281);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(7LL))) {
      out.push_back(JobItem{db___to_i64(ben::get_idx<0>(r), static_cast<int64_t>(0LL)), ben::get_idx<1>(r), db___to_i64(ben::get_idx<2>(r), static_cast<int64_t>(0LL)), db___unesc(ben::get_idx<3>(r)), ben::get_idx<4>(r), db___to_i64(ben::get_idx<5>(r), static_cast<int64_t>(0LL)), db___unesc(r[static_cast<int64_t>(6LL)])});
    }
  } }
  BEN_TRACE_LINE(287);
  return out;
}

int64_t db__add_job(const Db& db, const ben::String& kind, int64_t work_id, const ben::String& work_title, const ben::String& status, int64_t pct, const ben::String& msg) {
  BEN_TRACE_FN("db__add_job", "src/db.ben", 289);
  BEN_TRACE_LINE(290);
  if ((!sqlite__is_open(db))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(292);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO jobs (kind, work_id, work_title, status, progress_pct, message) VALUES (") + ben::to_str(sqlite__sql_quote(kind)) + ben::String(", ") + ben::to_str(work_id) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(work_title))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(status)) + ben::String(", ") + ben::to_str(pct) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(msg))) + ben::String(");"))));
  BEN_TRACE_LINE(293);
  auto r = sqlite__query(db, ben::String("SELECT last_insert_rowid();"));
  BEN_TRACE_LINE(294);
  if (r.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(296);
  return db___to_i64(ben::get_idx<0>(ben::get_idx<0>(r)), static_cast<int64_t>(0LL));
}

ben::Array<DownloadItem> db__list_downloads(const Db& db) {
  BEN_TRACE_FN("db__list_downloads", "src/db.ben", 298);
  BEN_TRACE_LINE(299);
  ben::Array<DownloadItem> out;
  BEN_TRACE_LINE(300);
  if ((!sqlite__is_open(db))) {
    return out;
  }
  BEN_TRACE_LINE(302);
  auto rows = sqlite__query(db, ben::String("SELECT id, name, kind, source, state, progress_pct, size_bytes, error_msg FROM downloads ORDER BY rowid DESC;"));
  BEN_TRACE_LINE(303);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(8LL))) {
      out.push_back(DownloadItem{ben::get_idx<0>(r), db___unesc(ben::get_idx<1>(r)), ben::get_idx<2>(r), ben::get_idx<3>(r), ben::get_idx<4>(r), db___to_i64(ben::get_idx<5>(r), static_cast<int64_t>(0LL)), db___to_i64(r[static_cast<int64_t>(6LL)], static_cast<int64_t>(0LL)), db___unesc(r[static_cast<int64_t>(7LL)])});
    }
  } }
  BEN_TRACE_LINE(309);
  return out;
}

void db__add_download(const Db& db, const ben::String& id, const ben::String& name, const ben::String& kind, const ben::String& source, const ben::String& state, int64_t pct, int64_t size_bytes) {
  BEN_TRACE_FN("db__add_download", "src/db.ben", 311);
  BEN_TRACE_LINE(312);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(314);
  (void)(sqlite__exec(db, (ben::String("INSERT OR REPLACE INTO downloads (id, name, kind, source, state, progress_pct, size_bytes, error_msg) VALUES (") + ben::to_str(sqlite__sql_quote(id)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(name))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(kind)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(source)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(state)) + ben::String(", ") + ben::to_str(pct) + ben::String(", ") + ben::to_str(size_bytes) + ben::String(", '');"))));
}

void db__delete_download(const Db& db, const ben::String& id) {
  BEN_TRACE_FN("db__delete_download", "src/db.ben", 316);
  BEN_TRACE_LINE(317);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(319);
  (void)(sqlite__exec(db, (ben::String("DELETE FROM downloads WHERE id = ") + ben::to_str(sqlite__sql_quote(id)) + ben::String(";"))));
}

void db__save_sync_spans(const Db& db, int64_t work_id, const ben::Array<SyncSpan>& spans) {
  BEN_TRACE_FN("db__save_sync_spans", "src/db.ben", 321);
  BEN_TRACE_LINE(322);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(324);
  (void)(sqlite__exec(db, (ben::String("DELETE FROM sync_spans WHERE work_id = ") + ben::to_str(work_id) + ben::String(";"))));
  BEN_TRACE_LINE(325);
  { auto __ben_iter = spans;
  for (const auto& sp : __ben_iter) {
    (void)(sqlite__exec(db, (ben::String("INSERT INTO sync_spans (work_id, chapter, sentence, track, start_sec, end_sec) VALUES (") + ben::to_str(work_id) + ben::String(", ") + ben::to_str(sp.chapter) + ben::String(", ") + ben::to_str(sp.sentence) + ben::String(", ") + ben::to_str(sp.track) + ben::String(", ") + ben::to_str(sp.start_sec) + ben::String(", ") + ben::to_str(sp.end_sec) + ben::String(");"))));
  } }
}

void db__update_work_meta(const Db& db, int64_t work_id, const ben::String& title, const ben::String& author) {
  BEN_TRACE_FN("db__update_work_meta", "src/db.ben", 328);
  BEN_TRACE_LINE(329);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(331);
  if ((!title.trim().empty())) {
    (void)(sqlite__exec(db, (ben::String("UPDATE works SET title = ") + ben::to_str(sqlite__sql_quote(db___esc(title.trim()))) + ben::String(" WHERE id = ") + ben::to_str(work_id) + ben::String(";"))));
  }
  BEN_TRACE_LINE(333);
  if ((!author.trim().empty())) {
    (void)(sqlite__exec(db, (ben::String("UPDATE works SET author = ") + ben::to_str(sqlite__sql_quote(db___esc(author.trim()))) + ben::String(" WHERE id = ") + ben::to_str(work_id) + ben::String(";"))));
  }
}

ben::Array<PodcastShow> db__list_shows(const Db& db) {
  BEN_TRACE_FN("db__list_shows", "src/db.ben", 336);
  BEN_TRACE_LINE(337);
  ben::Array<PodcastShow> out;
  BEN_TRACE_LINE(338);
  if ((!sqlite__is_open(db))) {
    return out;
  }
  BEN_TRACE_LINE(340);
  auto rows = sqlite__query(db, ben::String("SELECT s.id, s.title, s.author, s.category, s.feed_url, s.auto_ad_skip, (SELECT COUNT(*) FROM episodes e WHERE e.show_id=s.id) FROM shows s ORDER BY s.id ASC;"));
  BEN_TRACE_LINE(341);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(7LL))) {
      auto title = db___unesc(ben::get_idx<1>(r));
      out.push_back(PodcastShow{db___to_i64(ben::get_idx<0>(r), static_cast<int64_t>(0LL)), title, db___unesc(ben::get_idx<2>(r)), db___unesc(ben::get_idx<3>(r)), db___unesc(ben::get_idx<4>(r)), db___to_i64(r[static_cast<int64_t>(6LL)], static_cast<int64_t>(0LL)), db___to_bool(ben::get_idx<5>(r)), models__hue_of(title)});
    }
  } }
  BEN_TRACE_LINE(349);
  return out;
}

void db__add_show(const Db& db, const ben::String& title, const ben::String& author, const ben::String& category, const ben::String& feed_url) {
  BEN_TRACE_FN("db__add_show", "src/db.ben", 351);
  BEN_TRACE_LINE(352);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(354);
  (void)(sqlite__exec(db, (ben::String("INSERT OR IGNORE INTO shows (title, author, category, feed_url, auto_ad_skip) VALUES (") + ben::to_str(sqlite__sql_quote(db___esc(title))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(author))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(category))) + ben::String(", ") + ben::to_str(sqlite__sql_quote(db___esc(feed_url))) + ben::String(", 1);"))));
}

ben::Array<PodcastEpisode> db__list_episodes(const Db& db) {
  BEN_TRACE_FN("db__list_episodes", "src/db.ben", 356);
  BEN_TRACE_LINE(357);
  ben::Array<PodcastEpisode> out;
  BEN_TRACE_LINE(358);
  if ((!sqlite__is_open(db))) {
    return out;
  }
  BEN_TRACE_LINE(360);
  auto rows = sqlite__query(db, ben::String("SELECT e.id, e.show_id, s.title, e.title, e.published, e.duration_secs, e.progress_secs, e.has_ad_scan, e.ad_segments, e.summary FROM episodes e JOIN shows s ON s.id=e.show_id ORDER BY e.id ASC;"));
  BEN_TRACE_LINE(361);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(10LL))) {
      out.push_back(PodcastEpisode{db___to_i64(ben::get_idx<0>(r), static_cast<int64_t>(0LL)), db___to_i64(ben::get_idx<1>(r), static_cast<int64_t>(0LL)), db___unesc(ben::get_idx<2>(r)), db___unesc(ben::get_idx<3>(r)), ben::get_idx<4>(r), db___to_i64(ben::get_idx<5>(r), static_cast<int64_t>(0LL)), db___to_i64(r[static_cast<int64_t>(6LL)], static_cast<int64_t>(0LL)), db___to_bool(r[static_cast<int64_t>(7LL)]), db___to_i64(r[static_cast<int64_t>(8LL)], static_cast<int64_t>(0LL)), db___unesc(r[static_cast<int64_t>(9LL)])});
    }
  } }
  BEN_TRACE_LINE(369);
  return out;
}

void db__seed_starter_library(const Db& db) {
  BEN_TRACE_FN("db__seed_starter_library", "src/db.ben", 371);
  BEN_TRACE_LINE(372);
  if ((!sqlite__is_open(db))) {
    return;
  }
  BEN_TRACE_LINE(374);
  auto cnt_r = sqlite__query(db, ben::String("SELECT COUNT(*) FROM works;"));
  BEN_TRACE_LINE(375);
  if (((!cnt_r.empty()) && (db___to_i64(ben::get_idx<0>(ben::get_idx<0>(cnt_r)), static_cast<int64_t>(0LL)) > static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(378);
  (void)(sqlite__exec(db, ben::String("BEGIN TRANSACTION;")));
  BEN_TRACE_LINE(381);
  auto w1 = db__upsert_work_and_asset(db, ben::String("Moby-Dick; or, The Whale"), ben::String("Herman Melville"), static_cast<int64_t>(1851LL), ben::String("The voyage of the whaling ship Pequod and Captain Ahab's obsessive pursuit of the white whale."), ben::String("ebook"), ben::String("epub"), ben::String("starter://moby-dick.epub"), static_cast<int64_t>(1240000LL), static_cast<int64_t>(0LL), ben::String("scan"));
  BEN_TRACE_LINE(382);
  (void)(db__upsert_work_and_asset(db, ben::String("Moby-Dick; or, The Whale"), ben::String("Herman Melville"), static_cast<int64_t>(1851LL), ben::String(""), ben::String("audiobook"), ben::String("m4b"), ben::String("starter://moby-dick.m4b"), static_cast<int64_t>(418000000LL), static_cast<int64_t>(84200LL), ben::String("scan")));
  BEN_TRACE_LINE(383);
  (void)(db__upsert_work_and_asset(db, ben::String("Moby-Dick; or, The Whale"), ben::String("Herman Melville"), static_cast<int64_t>(1851LL), ben::String(""), ben::String("audiobook"), ben::String("opus"), ben::String("starter://moby-dick-cast"), static_cast<int64_t>(295000000LL), static_cast<int64_t>(79400LL), ben::String("generated")));
  BEN_TRACE_LINE(384);
  (void)(sqlite__exec(db, (ben::String("UPDATE works SET pages=635 WHERE id=") + ben::to_str(w1) + ben::String(";"))));
  BEN_TRACE_LINE(385);
  db__save_position(db, w1, Position{static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(19LL), static_cast<int64_t>(38LL)});
  BEN_TRACE_LINE(386);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO cast_members (work_id, name, description, voice, is_narrator) VALUES (") + ben::to_str(w1) + ben::String(", 'Ishmael (Narrator)', 'Thoughtful New England sailor with measured cadence', 'qwen3-ishmael', 1);"))));
  BEN_TRACE_LINE(387);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO cast_members (work_id, name, description, voice, is_narrator) VALUES (") + ben::to_str(w1) + ben::String(", 'Captain Ahab', 'Gravelly, commanding sea captain', 'qwen3-ahab', 0);"))));
  BEN_TRACE_LINE(388);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO cast_members (work_id, name, description, voice, is_narrator) VALUES (") + ben::to_str(w1) + ben::String(", 'Queequeg', 'Calm, resonant South Seas harpooneer', 'qwen3-queequeg', 0);"))));
  BEN_TRACE_LINE(389);
  int64_t si = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(390);
  while ((si < static_cast<int64_t>(12LL))) {
    auto st = (si * static_cast<int64_t>(7LL));
    auto en = (st + static_cast<int64_t>(6LL));
    (void)(sqlite__exec(db, (ben::String("INSERT INTO sync_spans (work_id, chapter, sentence, track, start_sec, end_sec) VALUES (") + ben::to_str(w1) + ben::String(", 0, ") + ben::to_str(si) + ben::String(", 0, ") + ben::to_str(st) + ben::String(", ") + ben::to_str(en) + ben::String(");"))));
    si += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(397);
  auto w2 = db__upsert_work_and_asset(db, ben::String("Pride and Prejudice"), ben::String("Jane Austen"), static_cast<int64_t>(1813LL), ben::String("Elizabeth Bennet navigates manners, upbringing, morality, and marriage in Regency England."), ben::String("ebook"), ben::String("epub"), ben::String("starter://pride-and-prejudice.epub"), static_cast<int64_t>(760000LL), static_cast<int64_t>(0LL), ben::String("scan"));
  BEN_TRACE_LINE(398);
  (void)(db__upsert_work_and_asset(db, ben::String("Pride and Prejudice"), ben::String("Jane Austen"), static_cast<int64_t>(1813LL), ben::String(""), ben::String("audiobook"), ben::String("mp3"), ben::String("starter://pride-and-prejudice-mp3"), static_cast<int64_t>(264000000LL), static_cast<int64_t>(41200LL), ben::String("scan")));
  BEN_TRACE_LINE(399);
  (void)(sqlite__exec(db, (ben::String("UPDATE works SET pages=432 WHERE id=") + ben::to_str(w2) + ben::String(";"))));
  BEN_TRACE_LINE(400);
  db__save_position(db, w2, Position{static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(64LL)});
  BEN_TRACE_LINE(401);
  si = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(402);
  while ((si < static_cast<int64_t>(10LL))) {
    auto st = (si * static_cast<int64_t>(6LL));
    auto en = (st + static_cast<int64_t>(5LL));
    (void)(sqlite__exec(db, (ben::String("INSERT INTO sync_spans (work_id, chapter, sentence, track, start_sec, end_sec) VALUES (") + ben::to_str(w2) + ben::String(", 0, ") + ben::to_str(si) + ben::String(", 0, ") + ben::to_str(st) + ben::String(", ") + ben::to_str(en) + ben::String(");"))));
    si += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(409);
  auto w3 = db__upsert_work_and_asset(db, ben::String("Frankenstein"), ben::String("Mary Shelley"), static_cast<int64_t>(1818LL), ben::String("Victor Frankenstein creates a sapient creature in an unorthodox scientific experiment."), ben::String("ebook"), ben::String("epub"), ben::String("starter://frankenstein.epub"), static_cast<int64_t>(540000LL), static_cast<int64_t>(0LL), ben::String("scan"));
  BEN_TRACE_LINE(410);
  (void)(db__upsert_work_and_asset(db, ben::String("Frankenstein"), ben::String("Mary Shelley"), static_cast<int64_t>(1818LL), ben::String(""), ben::String("audiobook"), ben::String("opus"), ben::String("starter://frankenstein-cast"), static_cast<int64_t>(142000000LL), static_cast<int64_t>(28900LL), ben::String("generated")));
  BEN_TRACE_LINE(411);
  (void)(sqlite__exec(db, (ben::String("UPDATE works SET pages=280 WHERE id=") + ben::to_str(w3) + ben::String(";"))));
  BEN_TRACE_LINE(412);
  db__save_position(db, w3, Position{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL)});
  BEN_TRACE_LINE(413);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO cast_members (work_id, name, description, voice, is_narrator) VALUES (") + ben::to_str(w3) + ben::String(", 'Robert Walton', 'Earnest Arctic explorer writing home', 'qwen3-walton', 1);"))));
  BEN_TRACE_LINE(414);
  (void)(sqlite__exec(db, (ben::String("INSERT INTO cast_members (work_id, name, description, voice, is_narrator) VALUES (") + ben::to_str(w3) + ben::String(", 'Victor Frankenstein', 'Feverish, intense young natural philosopher', 'qwen3-victor', 0);"))));
  BEN_TRACE_LINE(417);
  auto w4 = db__upsert_work_and_asset(db, ben::String("The Odyssey"), ben::String("Homer"), static_cast<int64_t>(1899LL), ben::String("Odysseus' ten-year journey home to Ithaca after the fall of Troy."), ben::String("ebook"), ben::String("epub"), ben::String("starter://odyssey.epub"), static_cast<int64_t>(890000LL), static_cast<int64_t>(0LL), ben::String("scan"));
  BEN_TRACE_LINE(418);
  (void)(db__upsert_work_and_asset(db, ben::String("The Odyssey"), ben::String("Homer"), static_cast<int64_t>(1899LL), ben::String(""), ben::String("audiobook"), ben::String("m4b"), ben::String("starter://odyssey.m4b"), static_cast<int64_t>(312000000LL), static_cast<int64_t>(52400LL), ben::String("scan")));
  BEN_TRACE_LINE(419);
  (void)(sqlite__exec(db, (ben::String("UPDATE works SET pages=541 WHERE id=") + ben::to_str(w4) + ben::String(";"))));
  BEN_TRACE_LINE(420);
  si = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(421);
  while ((si < static_cast<int64_t>(8LL))) {
    auto st = (si * static_cast<int64_t>(8LL));
    auto en = (st + static_cast<int64_t>(7LL));
    (void)(sqlite__exec(db, (ben::String("INSERT INTO sync_spans (work_id, chapter, sentence, track, start_sec, end_sec) VALUES (") + ben::to_str(w4) + ben::String(", 0, ") + ben::to_str(si) + ben::String(", 0, ") + ben::to_str(st) + ben::String(", ") + ben::to_str(en) + ben::String(");"))));
    si += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(428);
  auto w5 = db__upsert_work_and_asset(db, ben::String("Meditations"), ben::String("Marcus Aurelius"), static_cast<int64_t>(180LL), ben::String("Personal writings of the Roman Emperor on Stoic philosophy and self-discipline."), ben::String("ebook"), ben::String("epub"), ben::String("starter://meditations.epub"), static_cast<int64_t>(410000LL), static_cast<int64_t>(0LL), ben::String("scan"));
  BEN_TRACE_LINE(429);
  (void)(sqlite__exec(db, (ben::String("UPDATE works SET pages=254 WHERE id=") + ben::to_str(w5) + ben::String(";"))));
  BEN_TRACE_LINE(432);
  (void)(db__upsert_work_and_asset(db, ben::String("The War of the Worlds"), ben::String("H. G. Wells"), static_cast<int64_t>(1898LL), ben::String("Martian tripods invade Victorian England."), ben::String("audiobook"), ben::String("m4b"), ben::String("starter://war-of-the-worlds.m4b"), static_cast<int64_t>(198000000LL), static_cast<int64_t>(23400LL), ben::String("scan")));
  BEN_TRACE_LINE(435);
  (void)(db__add_job(db, ben::String("sync"), w2, ben::String("Pride and Prejudice"), ben::String("done"), static_cast<int64_t>(100LL), ben::String("Aligned 2,840 sentences with 14 MP3 tracks")));
  BEN_TRACE_LINE(436);
  (void)(db__add_job(db, ben::String("full_cast"), w3, ben::String("Frankenstein"), ben::String("running"), static_cast<int64_t>(68LL), ben::String("Recording Chapter 9 dialogue (Victor & Creature)")));
  BEN_TRACE_LINE(437);
  db__add_download(db, ben::String("dl-1"), ben::String("The Count of Monte Cristo (Standard Ebooks)"), ben::String("ebook"), ben::String("Standard Ebooks"), ben::String("imported"), static_cast<int64_t>(100LL), static_cast<int64_t>(1840000LL));
  BEN_TRACE_LINE(438);
  db__add_download(db, ben::String("dl-2"), ben::String("Great Expectations (LibriVox)"), ben::String("audiobook"), ben::String("LibriVox"), ben::String("downloading"), static_cast<int64_t>(54LL), static_cast<int64_t>(340000000LL));
  BEN_TRACE_LINE(441);
  db__add_show(db, ben::String("In Our Time"), ben::String("BBC Radio 4"), ben::String("History & Ideas"), ben::String("https://podcasts.files.bbci.co.uk/b006qykl.rss"));
  BEN_TRACE_LINE(442);
  db__add_show(db, ben::String("Acquired"), ben::String("Ben Gilbert & David Rosenthal"), ben::String("Technology"), ben::String("https://feeds.transistor.fm/acquired"));
  BEN_TRACE_LINE(443);
  db__add_show(db, ben::String("The Rest Is History"), ben::String("Tom Holland & Dominic Sandbrook"), ben::String("History"), ben::String("https://feeds.megaphone.fm/GLT4787413333"));
  BEN_TRACE_LINE(444);
  (void)(sqlite__exec(db, ben::String("INSERT OR IGNORE INTO episodes (id, show_id, title, published, duration_secs, progress_secs, has_ad_scan, ad_segments, summary) VALUES (1, 1, 'The Library of Alexandria', 'Today', 2760, 840, 1, 0, 'Melvyn Bragg and guests discuss the scholars, scrolls and legacy of the ancient world''s greatest library.');")));
  BEN_TRACE_LINE(445);
  (void)(sqlite__exec(db, ben::String("INSERT OR IGNORE INTO episodes (id, show_id, title, published, duration_secs, progress_secs, has_ad_scan, ad_segments, summary) VALUES (2, 2, 'TSMC: The Foundry That Powers Everything', 'Yesterday', 14200, 3120, 1, 4, 'Morris Chang''s vision and how Taiwan Semiconductor reshaped modern computing. 4 sponsor segments auto-skipped.');")));
  BEN_TRACE_LINE(446);
  (void)(sqlite__exec(db, ben::String("INSERT OR IGNORE INTO episodes (id, show_id, title, published, duration_secs, progress_secs, has_ad_scan, ad_segments, summary) VALUES (3, 3, 'The Fall of Constantinople, 1453', 'Tuesday', 3640, 0, 1, 2, 'Siege warfare, Mehmed II, and the final days of Byzantium.');")));
  BEN_TRACE_LINE(447);
  (void)(sqlite__exec(db, ben::String("COMMIT;")));
}

