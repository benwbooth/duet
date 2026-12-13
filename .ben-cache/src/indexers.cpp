#include "ben_common.hpp"

ben::String indexers___xml_tag_value(const ben::String& xml, const ben::String& tag) {
  BEN_TRACE_FN("indexers___xml_tag_value", "src/indexers.ben", 7);
  BEN_TRACE_LINE(8);
  auto open_t = (ben::String("<") + ben::to_str(tag) + ben::String(">"));
  BEN_TRACE_LINE(9);
  auto close_t = (ben::String("</") + ben::to_str(tag) + ben::String(">"));
  BEN_TRACE_LINE(10);
  auto s_idx = string__index_of(xml, open_t);
  BEN_TRACE_LINE(11);
  if ((s_idx < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(13);
  auto after = ben::ben_slice(xml, (s_idx + __ben_field_or_len(open_t)), static_cast<int64_t>(xml.size()));
  BEN_TRACE_LINE(14);
  auto e_idx = string__index_of(after, close_t);
  BEN_TRACE_LINE(15);
  if ((e_idx < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(17);
  auto val = ben::ben_slice(after, static_cast<int64_t>(0LL), e_idx).trim();
  BEN_TRACE_LINE(18);
  if ((ben::str_starts_with(val, ben::String("<![CDATA[")) && ben::str_ends_with(val, ben::String("]]>")))) {
    return ben::ben_slice(val, static_cast<int64_t>(9LL), (__ben_field_or_len(val) - static_cast<int64_t>(3LL))).trim();
  }
  BEN_TRACE_LINE(20);
  return val;
}

ben::String indexers___torznab_attr(const ben::String& xml, const ben::String& name) {
  BEN_TRACE_FN("indexers___torznab_attr", "src/indexers.ben", 22);
  BEN_TRACE_LINE(23);
  auto needle = (ben::String("name=\"") + ben::to_str(name) + ben::String("\" value=\""));
  BEN_TRACE_LINE(24);
  auto idx = string__index_of(xml, needle);
  BEN_TRACE_LINE(25);
  if ((idx < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(27);
  auto rest = ben::ben_slice(xml, (idx + __ben_field_or_len(needle)), static_cast<int64_t>(xml.size()));
  BEN_TRACE_LINE(28);
  auto q = string__index_of(rest, ben::String("\""));
  BEN_TRACE_LINE(29);
  if ((q < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(31);
  return ben::ben_slice(rest, static_cast<int64_t>(0LL), q).trim();
}

ben::Array<SearchHit> indexers__parse_torznab_rss(const ben::String& xml, const ben::String& source_name) {
  BEN_TRACE_FN("indexers__parse_torznab_rss", "src/indexers.ben", 34);
  BEN_TRACE_LINE(35);
  ben::Array<SearchHit> out;
  BEN_TRACE_LINE(36);
  auto chunks = ben::str_split(xml, ben::String("<item>"));
  BEN_TRACE_LINE(37);
  int64_t idx = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(38);
  while ((idx < __ben_field_or_len(chunks))) {
    auto chunk = chunks[idx];
    auto title = indexers___xml_tag_value(chunk, ben::String("title"));
    auto link = indexers___xml_tag_value(chunk, ben::String("link"));
    auto size_s = indexers___xml_tag_value(chunk, ben::String("size"));
    auto seed_s = indexers___torznab_attr(chunk, ben::String("seeders"));
    if ((!title.empty())) {
      auto tl = models__to_lower(title);
      auto kind = ben::String("ebook");
      auto fmt = ben::String("epub");
      if (((ben::contains_any(tl, ben::String("mp3")) || ben::contains_any(tl, ben::String("m4b"))) || ben::contains_any(tl, ben::String("audiobook")))) {
        kind = ben::String("audiobook");
        if (ben::contains_any(tl, ben::String("m4b"))) {
          fmt = ben::String("m4b");
        } else {
          fmt = ben::String("mp3");
        }
      } else {
        if (ben::contains_any(tl, ben::String("pdf"))) {
          fmt = ben::String("pdf");
        } else {
          if (ben::contains_any(tl, ben::String("cbz"))) {
            fmt = ben::String("cbz");
          }
        }
      }
      auto sz = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(size_s.trim())), static_cast<int64_t>(0LL));
      auto seeds = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(seed_s.trim())), static_cast<int64_t>(0LL));
      out.push_back(SearchHit{(ben::String("tz-") + ben::to_str(idx)), title, ben::String(""), kind, source_name, fmt, sz, seeds, link, false});
    }
    idx += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(73);
  return out;
}

bool indexers__validate_proxy_url(const ben::String& raw) {
  BEN_TRACE_FN("indexers__validate_proxy_url", "src/indexers.ben", 75);
  BEN_TRACE_LINE(76);
  auto t = models__to_lower(raw.trim());
  BEN_TRACE_LINE(77);
  if (t.empty()) {
    return true;
  }
  BEN_TRACE_LINE(79);
  return ((ben::str_starts_with(t, ben::String("http://")) || ben::str_starts_with(t, ben::String("https://"))) || ben::str_starts_with(t, ben::String("socks5://")));
}

ben::String indexers__vpn_status_json(bool vpn_enabled, const ben::String& proxy_url) {
  BEN_TRACE_FN("indexers__vpn_status_json", "src/indexers.ben", 81);
  BEN_TRACE_LINE(82);
  auto state = ben::String("direct");
  BEN_TRACE_LINE(83);
  if (vpn_enabled) {
    state = ben::String("vpn_enabled");
  } else {
    if ((!proxy_url.trim().empty())) {
      state = ben::String("proxy");
    }
  }
  BEN_TRACE_LINE(87);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("vpn_enabled"), vpn_enabled), json__kv(ben::String("proxy_url"), proxy_url), json__kv_bool(ben::String("proxy_valid"), indexers__validate_proxy_url(proxy_url)), json__kv(ben::String("mode"), state)));
}

ben::String indexers__qbit_add_payload(const ben::String& torrent_url, const ben::String& save_path, const ben::String& category) {
  BEN_TRACE_FN("indexers__qbit_add_payload", "src/indexers.ben", 94);
  BEN_TRACE_LINE(95);
  return (ben::String("urls=") + ben::to_str(torrent_url) + ben::String("&savepath=") + ben::to_str(save_path) + ben::String("&category=") + ben::to_str(category));
}

ben::String indexers__qbit_status_json(bool enabled, const ben::String& qbit_url) {
  BEN_TRACE_FN("indexers__qbit_status_json", "src/indexers.ben", 97);
  BEN_TRACE_LINE(98);
  auto ok_url = false;
  BEN_TRACE_LINE(99);
  auto u = models__to_lower(qbit_url.trim());
  BEN_TRACE_LINE(100);
  if ((ben::str_starts_with(u, ben::String("http://")) || ben::str_starts_with(u, ben::String("https://")))) {
    ok_url = true;
  }
  BEN_TRACE_LINE(102);
  auto st = ben::String("disabled");
  BEN_TRACE_LINE(103);
  if ((enabled && ok_url)) {
    st = ben::String("configured");
  }
  BEN_TRACE_LINE(105);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("enabled"), enabled), json__kv(ben::String("url"), qbit_url), json__kv_bool(ben::String("url_valid"), ok_url), json__kv(ben::String("status"), st)));
}

ben::String indexers__annas_search_url(const ben::String& base_url, const ben::String& query) {
  BEN_TRACE_FN("indexers__annas_search_url", "src/indexers.ben", 112);
  BEN_TRACE_LINE(113);
  auto base = base_url.trim();
  BEN_TRACE_LINE(114);
  if (base.empty()) {
    base = ben::String("https://annas-archive.org");
  }
  BEN_TRACE_LINE(116);
  if (ben::str_ends_with(base, ben::String("/"))) {
    base = ben::ben_slice(base, static_cast<int64_t>(0LL), (__ben_field_or_len(base) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(118);
  auto qt = query.trim();
  BEN_TRACE_LINE(119);
  auto q = string__replace(qt, ben::make_arr_or_tup(ben::String(" "), ben::String("+")));
  BEN_TRACE_LINE(120);
  return (ben::to_str(base) + ben::String("/search?q=") + ben::to_str(q));
}

ben::String indexers__mirrors_status_json(const DuetSettings& s) {
  BEN_TRACE_FN("indexers__mirrors_status_json", "src/indexers.ben", 122);
  BEN_TRACE_LINE(123);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("gutenberg"), s.src_gutenberg), json__kv_bool(ben::String("standard_ebooks"), s.src_standard_ebooks), json__kv_bool(ben::String("internet_archive"), s.src_internet_archive), json__kv_bool(ben::String("librivox"), s.src_librivox), json__kv_bool(ben::String("annas_archive"), s.src_annas_archive), json__kv_bool(ben::String("libgen"), s.src_libgen), json__kv_bool(ben::String("audiobookbay"), s.src_audiobookbay)));
}

