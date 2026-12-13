#include "ben_common.hpp"

bool self_test___assert(bool cond, const ben::String& msg) {
  BEN_TRACE_FN("self_test___assert", "src/self_test.ben", 14);
  BEN_TRACE_LINE(15);
  if ((!cond)) {
    ben::print((ben::String("ASSERTION FAILED: ") + ben::to_str(msg)));
    return false;
  }
  BEN_TRACE_LINE(18);
  return true;
}

int64_t self_test__test_sentence_splitter() {
  BEN_TRACE_FN("self_test__test_sentence_splitter", "src/self_test.ben", 20);
  BEN_TRACE_LINE(21);
  auto sample = ben::String("Dr. Watson met Mrs. Hudson at 221B Baker St. yesterday. \"Have you heard?\" Mr. Holmes asked. \"Yes!\" cried Lestrade.");
  BEN_TRACE_LINE(22);
  auto sents = models__split_sentences(sample);
  BEN_TRACE_LINE(23);
  if ((!self_test___assert((__ben_field_or_len(sents) == static_cast<int64_t>(4LL)), (ben::String("expected 4 sentences, got ") + ben::to_str(__ben_field_or_len(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(25);
  if ((!self_test___assert((ben::contains_any(ben::get_idx<0>(sents), ben::String("Dr. Watson")) && ben::contains_any(ben::get_idx<0>(sents), ben::String("221B Baker St."))), (ben::String("sentence 0 lost abbrev: ") + ben::to_str(ben::get_idx<0>(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(27);
  if ((!self_test___assert((ben::get_idx<1>(sents) == ben::String("\"Have you heard?\"")), (ben::String("sentence 1 mismatch: ") + ben::to_str(ben::get_idx<1>(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(29);
  if ((!self_test___assert((ben::get_idx<2>(sents) == ben::String("Mr. Holmes asked.")), (ben::String("sentence 2 mismatch: ") + ben::to_str(ben::get_idx<2>(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(31);
  if ((!self_test___assert((ben::get_idx<3>(sents) == ben::String("\"Yes!\" cried Lestrade.")), (ben::String("sentence 3 mismatch: ") + ben::to_str(ben::get_idx<3>(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(33);
  ben::print((ben::String("PASS sentence_splitter: ") + ben::to_str(__ben_field_or_len(sents)) + ben::String(" sentences preserved abbreviations & dialogue")));
  BEN_TRACE_LINE(34);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_sync_index_editions() {
  BEN_TRACE_FN("self_test__test_sync_index_editions", "src/self_test.ben", 36);
  BEN_TRACE_LINE(37);
  auto k1 = models__match_key(ben::String("The Count of Monte Cristo (Unabridged)"), ben::String("Alexandre Dumas"));
  BEN_TRACE_LINE(38);
  auto k2 = models__match_key(ben::String("Count of Monte Cristo"), ben::String("Alexandre Dumas"));
  BEN_TRACE_LINE(39);
  if ((!self_test___assert((k1 == k2), (ben::String("match_key mismatch: ") + ben::to_str(k1) + ben::String(" vs ") + ben::to_str(k2))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(41);
  auto spans = ben::make_arr_or_tup(SyncSpan{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL)}, SyncSpan{static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), static_cast<int64_t>(14LL)}, SyncSpan{static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(25LL)});
  BEN_TRACE_LINE(46);
  auto s_at = models__sync_sentence_at(spans, static_cast<int64_t>(0LL), static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(47);
  if ((!self_test___assert((s_at == static_cast<int64_t>(1LL)), (ben::String("expected sentence 1 at t=11s, got ") + ben::to_str(s_at))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(49);
  auto sp = models__sync_time_for_sentence(spans, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(50);
  if ((!self_test___assert(((sp.start_sec == static_cast<int64_t>(15LL)) && (sp.end_sec == static_cast<int64_t>(25LL))), ben::String("sync_time_for_sentence wrong")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(52);
  ben::print((ben::String("PASS sync_index_editions: match_key=") + ben::to_str(k1) + ben::String(" sync(11s)=sent ") + ben::to_str(s_at)));
  BEN_TRACE_LINE(53);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_podcast_shows_models() {
  BEN_TRACE_FN("self_test__test_podcast_shows_models", "src/self_test.ben", 55);
  BEN_TRACE_LINE(56);
  auto dir = ben::String("/tmp/duet_selftest_pod");
  BEN_TRACE_LINE(57);
  (void)(fs__remove_tree(dir));
  BEN_TRACE_LINE(58);
  auto dbh = db__open_db(dir);
  BEN_TRACE_LINE(59);
  db__seed_starter_library(dbh);
  BEN_TRACE_LINE(60);
  db__add_show(dbh, ben::String("In Our Time Test"), ben::String("BBC"), ben::String("History"), ben::String("https://example.com/rss.xml"));
  BEN_TRACE_LINE(61);
  auto shows = db__list_shows(dbh);
  BEN_TRACE_LINE(62);
  auto eps = db__list_episodes(dbh);
  BEN_TRACE_LINE(63);
  auto segs = library__daily_briefing_segments();
  BEN_TRACE_LINE(64);
  sqlite__close(dbh);
  BEN_TRACE_LINE(65);
  (void)(fs__remove_tree(dir));
  BEN_TRACE_LINE(66);
  if ((!self_test___assert((__ben_field_or_len(shows) >= static_cast<int64_t>(4LL)), (ben::String("expected >=4 shows, got ") + ben::to_str(__ben_field_or_len(shows)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(68);
  if ((!self_test___assert((__ben_field_or_len(eps) >= static_cast<int64_t>(3LL)), (ben::String("expected >=3 episodes, got ") + ben::to_str(__ben_field_or_len(eps)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(70);
  if ((!self_test___assert((__ben_field_or_len(segs) == static_cast<int64_t>(4LL)), (ben::String("expected 4 briefing segments, got ") + ben::to_str(__ben_field_or_len(segs)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(72);
  ben::print((ben::String("PASS podcast_shows_models: ") + ben::to_str(__ben_field_or_len(shows)) + ben::String(" shows, ") + ben::to_str(__ben_field_or_len(eps)) + ben::String(" episodes, ") + ben::to_str(__ben_field_or_len(segs)) + ben::String(" briefing segments")));
  BEN_TRACE_LINE(73);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_library_scanner_db() {
  BEN_TRACE_FN("self_test__test_library_scanner_db", "src/self_test.ben", 75);
  BEN_TRACE_LINE(76);
  auto dir = ben::String("/tmp/duet_selftest_lib");
  BEN_TRACE_LINE(77);
  auto scan_dir = ben::String("/tmp/duet_selftest_books");
  BEN_TRACE_LINE(78);
  (void)(fs__remove_tree(dir));
  BEN_TRACE_LINE(79);
  (void)(fs__remove_tree(scan_dir));
  BEN_TRACE_LINE(80);
  (void)(fs__mkdir_p(scan_dir));
  BEN_TRACE_LINE(81);
  (void)(fs__write_text((ben::to_str(scan_dir) + ben::String("/Jules Verne - Twenty Thousand Leagues.txt")), ben::String("Call me Nemo. The Nautilus sailed beneath the waves.")));
  BEN_TRACE_LINE(82);
  (void)(fs__mkdir_p((ben::to_str(scan_dir) + ben::String("/Arthur Conan Doyle - Hound of the Baskervilles"))));
  BEN_TRACE_LINE(83);
  (void)(fs__write_text((ben::to_str(scan_dir) + ben::String("/Arthur Conan Doyle - Hound of the Baskervilles/01.mp3")), ben::String("audio")));
  BEN_TRACE_LINE(84);
  auto dbh = db__open_db(dir);
  BEN_TRACE_LINE(85);
  auto rep = library__scan_folders(dbh, [&]() { auto _v0 = scan_dir; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(86);
  auto works = db__list_works(dbh);
  BEN_TRACE_LINE(87);
  int64_t wid = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(88);
  { auto __ben_iter = works;
  for (const auto& w : __ben_iter) {
    if (ben::contains_any(w.title, ben::String("Twenty Thousand"))) {
      wid = w.id;
    }
  } }
  BEN_TRACE_LINE(91);
  if ((!self_test___assert((wid > static_cast<int64_t>(0LL)), ben::String("scanned book not persisted in SQLite")))) {
    sqlite__close(dbh);
    (void)(fs__remove_tree(dir));
    (void)(fs__remove_tree(scan_dir));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(96);
  db__save_position(dbh, wid, Position{static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), static_cast<int64_t>(50LL)});
  BEN_TRACE_LINE(97);
  auto jid = db__add_job(dbh, ben::String("sync"), wid, ben::String("Twenty Thousand Leagues"), ben::String("done"), static_cast<int64_t>(100LL), ben::String("ok"));
  BEN_TRACE_LINE(98);
  auto wd = db__get_work_detail(dbh, wid);
  BEN_TRACE_LINE(99);
  auto jobs = db__list_jobs(dbh);
  BEN_TRACE_LINE(100);
  sqlite__close(dbh);
  BEN_TRACE_LINE(101);
  (void)(fs__remove_tree(dir));
  BEN_TRACE_LINE(102);
  (void)(fs__remove_tree(scan_dir));
  BEN_TRACE_LINE(103);
  if ((!self_test___assert(((rep.ebooks >= static_cast<int64_t>(1LL)) && (rep.audiobooks >= static_cast<int64_t>(1LL))), ben::String("scan missed ebook/audio")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(105);
  if ((!self_test___assert((((wd.position.fraction_pct == static_cast<int64_t>(50LL)) && (jid > static_cast<int64_t>(0LL))) && (__ben_field_or_len(jobs) >= static_cast<int64_t>(1LL))), ben::String("position/job persistence failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(107);
  ben::print((ben::String("PASS library_scanner_db: scanned ") + ben::to_str(rep.ebooks) + ben::String(" ebook + ") + ben::to_str(rep.audiobooks) + ben::String(" audiobook, persisted pos & job #") + ben::to_str(jid)));
  BEN_TRACE_LINE(108);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_audio_align_cast() {
  BEN_TRACE_FN("self_test__test_audio_align_cast", "src/self_test.ben", 110);
  BEN_TRACE_LINE(111);
  auto txt = ben::String("Call me Ishmael. \"Where is the Pequod?\" asked Queequeg; the harbor was dark and cold. He waited quietly.");
  BEN_TRACE_LINE(112);
  auto sents = reader_api__resegment_text(txt, static_cast<int64_t>(55LL));
  BEN_TRACE_LINE(113);
  if ((!self_test___assert((__ben_field_or_len(sents) >= static_cast<int64_t>(3LL)), (ben::String("expected >=3 resegmented sentences, got ") + ben::to_str(__ben_field_or_len(sents)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(115);
  auto spans = reader_api__align_sentences_to_duration(sents, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(116);
  if ((!self_test___assert((__ben_field_or_len(spans) == __ben_field_or_len(sents)), ben::String("spans count mismatch")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(118);
  auto last_sp = spans[(__ben_field_or_len(spans) - static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(119);
  if ((!self_test___assert((last_sp.end_sec == static_cast<int64_t>(60LL)), (ben::String("alignment did not end at 60s, got ") + ben::to_str(last_sp.end_sec))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(121);
  auto cast = ben::make_arr_or_tup(CastMember{static_cast<int64_t>(1LL), ben::String("Ishmael"), ben::String("Narrator"), ben::String("v1"), true}, CastMember{static_cast<int64_t>(2LL), ben::String("Queequeg"), ben::String("Harpooneer"), ben::String("v2"), false});
  BEN_TRACE_LINE(125);
  auto speakers = reader_api__assign_cast_speakers(sents, cast);
  BEN_TRACE_LINE(126);
  if ((!self_test___assert((((__ben_field_or_len(speakers) == __ben_field_or_len(sents)) && (ben::get_idx<0>(speakers) == ben::String("Ishmael"))) && (ben::get_idx<1>(speakers) == ben::String("Queequeg"))), ben::String("cast speaker attribution failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(128);
  auto de = reader_api__define_word(ben::String("circumambulate"));
  BEN_TRACE_LINE(129);
  if ((!self_test___assert(((de.pos == ben::String("verb")) && ben::contains_any(de.definition, ben::String("walk"))), ben::String("dictionary lookup failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(131);
  ben::print((ben::String("PASS audio_align_cast: aligned ") + ben::to_str(__ben_field_or_len(spans)) + ben::String(" spans (0..60s), cast attribution & dictionary verified")));
  BEN_TRACE_LINE(132);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_indexers_qbit_vpn() {
  BEN_TRACE_FN("self_test__test_indexers_qbit_vpn", "src/self_test.ben", 134);
  BEN_TRACE_LINE(135);
  auto xml = ben::String("<rss><channel><item><title>Moby Dick EPUB</title><link>https://ex/1</link><size>1240000</size><torznab:attr name=\"seeders\" value=\"18\"/></item><item><title>Odyssey M4B Audiobook</title><link>https://ex/2</link><size>312000000</size><torznab:attr name=\"seeders\" value=\"9\"/></item></channel></rss>");
  BEN_TRACE_LINE(136);
  auto hits = indexers__parse_torznab_rss(xml, ben::String("Prowlarr"));
  BEN_TRACE_LINE(137);
  if ((!self_test___assert((__ben_field_or_len(hits) == static_cast<int64_t>(2LL)), (ben::String("expected 2 torznab hits, got ") + ben::to_str(__ben_field_or_len(hits)))))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(139);
  if ((!self_test___assert(((ben::get_idx<0>(hits).format == ben::String("epub")) && (ben::get_idx<0>(hits).seeders == static_cast<int64_t>(18LL))), ben::String("hit 0 parse failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(141);
  if ((!self_test___assert(((ben::get_idx<1>(hits).kind == ben::String("audiobook")) && (ben::get_idx<1>(hits).format == ben::String("m4b"))), ben::String("hit 1 parse failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(143);
  auto qb = indexers__qbit_status_json(true, ben::String("http://127.0.0.1:8080"));
  BEN_TRACE_LINE(144);
  auto vp = indexers__vpn_status_json(true, ben::String("socks5://127.0.0.1:1080"));
  BEN_TRACE_LINE(145);
  auto au = indexers__annas_search_url(ben::String("https://annas-archive.org/"), ben::String("monte cristo"));
  BEN_TRACE_LINE(146);
  if ((!self_test___assert(((ben::contains_any(qb, ben::String("configured")) && ben::contains_any(vp, ben::String("vpn_enabled"))) && (au == ben::String("https://annas-archive.org/search?q=monte+cristo"))), ben::String("qbit/vpn/annas helpers failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(148);
  ben::print((ben::String("PASS indexers_qbit_vpn: parsed ") + ben::to_str(__ben_field_or_len(hits)) + ben::String(" Torznab items, qBit/VPN/Anna's Archive verified")));
  BEN_TRACE_LINE(149);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_client_manifest_and_http(const ben::String& host_port) {
  BEN_TRACE_FN("self_test__test_client_manifest_and_http", "src/self_test.ben", 151);
  BEN_TRACE_LINE(152);
  auto cdir = ben::String("/tmp/duet_selftest_client");
  BEN_TRACE_LINE(153);
  (void)(fs__remove_tree(cdir));
  BEN_TRACE_LINE(154);
  auto ok_k = client__keep_book_manifest(cdir, static_cast<int64_t>(1LL), ben::String("Moby-Dick"), ben::String("Herman Melville"));
  BEN_TRACE_LINE(155);
  auto kept = client__is_book_kept(cdir, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(156);
  (void)(fs__remove_tree(cdir));
  BEN_TRACE_LINE(157);
  if ((!self_test___assert((ok_k && kept), ben::String("offline keep_book_manifest failed")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(159);
  if ((!host_port.empty())) {
    auto parts = ben::str_split(host_port, ben::String(":"));
    auto host = ben::get_idx<0>(parts);
    int64_t port = static_cast<int64_t>(8484LL);
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
      port = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts))), static_cast<int64_t>(8484LL));
    }
    auto r1 = client__fetch_version(host, port);
    auto r2 = client__fetch_library(host, port);
    auto r3 = client__fetch_work(host, port, static_cast<int64_t>(1LL));
    auto r4 = client__save_remote_position(host, port, static_cast<int64_t>(1LL), Position{static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(42LL)});
    if ((!self_test___assert((r1.ok && ben::contains_any(r1.body, ben::String("duet-ben"))), (ben::String("client.fetch_version failed: ") + ben::to_str(r1.err))))) {
      return static_cast<int64_t>(1LL);
    }
    if ((!self_test___assert((r2.ok && ben::contains_any(r2.body, ben::String("Moby-Dick"))), ben::String("client.fetch_library failed")))) {
      return static_cast<int64_t>(1LL);
    }
    if ((!self_test___assert((r3.ok && ben::contains_any(r3.body, ben::String("assets"))), ben::String("client.fetch_work failed")))) {
      return static_cast<int64_t>(1LL);
    }
    if ((!self_test___assert((r4.ok && ben::contains_any(r4.body, ben::String("42"))), ben::String("client.save_remote_position failed")))) {
      return static_cast<int64_t>(1LL);
    }
    ben::print(ben::String("PASS client_ios_ffi: offline keep manifest + live HTTP client (version/library/work/PUT position) verified"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(179);
  ben::print(ben::String("PASS client_ios_ffi: offline keep manifest verified"));
  BEN_TRACE_LINE(180);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__test_web_spa_bundle() {
  BEN_TRACE_FN("self_test__test_web_spa_bundle", "src/self_test.ben", 182);
  BEN_TRACE_LINE(183);
  auto html = web_bundle__generate_index_html();
  BEN_TRACE_LINE(184);
  auto css = web_bundle__generate_css();
  BEN_TRACE_LINE(185);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("Library"), ben::String("Reader"), ben::String("Discover"), ben::String("Podcasts"), ben::String("Briefing"), ben::String("Jobs"), ben::String("Settings"));
  for (const auto& tab : __ben_iter) {
    if ((!self_test___assert(ben::contains_any(html, tab), (ben::String("SPA HTML missing tab ") + ben::to_str(tab))))) {
      return static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(188);
  if ((!self_test___assert((((ben::contains_any(html, ben::String("/api/library")) && ben::contains_any(html, ben::String("/api/discover"))) && ben::contains_any(html, ben::String("/api/settings"))) && ben::contains_any(css, ben::String("--accent"))), ben::String("SPA HTML/CSS missing API fetches or theme vars")))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(190);
  ben::print((ben::String("PASS web_spa_bundle: 7 interactive SPA tabs + styles.css verified (") + ben::to_str(__ben_field_or_len(html)) + ben::String(" bytes)")));
  BEN_TRACE_LINE(191);
  return static_cast<int64_t>(0LL);
}

int64_t self_test__run_self_test(const ben::String& suite) {
  BEN_TRACE_FN("self_test__run_self_test", "src/self_test.ben", 193);
  BEN_TRACE_LINE(194);
  if ((suite == ben::String("sentence_splitter"))) {
    return self_test__test_sentence_splitter();
  } else {
    if ((suite == ben::String("sync_index_editions"))) {
      return self_test__test_sync_index_editions();
    } else {
      if ((suite == ben::String("podcast_shows_models"))) {
        return self_test__test_podcast_shows_models();
      } else {
        if ((suite == ben::String("library_scanner_db"))) {
          return self_test__test_library_scanner_db();
        } else {
          if ((suite == ben::String("audio_align_cast"))) {
            return self_test__test_audio_align_cast();
          } else {
            if ((suite == ben::String("indexers_qbit_vpn"))) {
              return self_test__test_indexers_qbit_vpn();
            } else {
              if ((suite == ben::String("web_spa_bundle"))) {
                return self_test__test_web_spa_bundle();
              } else {
                if ((suite == ben::String("client_manifest"))) {
                  return self_test__test_client_manifest_and_http(ben::String(""));
                } else {
                  if (ben::str_starts_with(suite, ben::String("client_http:"))) {
                    return self_test__test_client_manifest_and_http(ben::ben_slice(suite, static_cast<int64_t>(12LL), static_cast<int64_t>(suite.size())));
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(212);
  ben::print((ben::String("unknown self-test: ") + ben::to_str(suite)));
  BEN_TRACE_LINE(213);
  return static_cast<int64_t>(1LL);
}

