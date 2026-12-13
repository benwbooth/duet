#include "ben_common.hpp"

ben::String library___ext(const ben::String& path) {
  BEN_TRACE_FN("library___ext", "src/library.ben", 15);
  BEN_TRACE_LINE(16);
  auto parts = ben::str_split(path, ben::String("."));
  BEN_TRACE_LINE(17);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(19);
  return models__to_lower(parts[(__ben_field_or_len(parts) - static_cast<int64_t>(1LL))]);
}

ben::String library___stem(const ben::String& path) {
  BEN_TRACE_FN("library___stem", "src/library.ben", 21);
  BEN_TRACE_LINE(22);
  auto base = fs__basename(path);
  BEN_TRACE_LINE(23);
  auto i = (__ben_field_or_len(base) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(24);
  while ((i >= static_cast<int64_t>(0LL))) {
    if ((ben::ben_slice(base, i, (i + static_cast<int64_t>(1LL))) == ben::String("."))) {
      return ben::ben_slice(base, static_cast<int64_t>(0LL), i);
    }
    i -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(28);
  return base;
}

bool library___is_ebook_ext(const ben::String& ext) {
  BEN_TRACE_FN("library___is_ebook_ext", "src/library.ben", 30);
  BEN_TRACE_LINE(31);
  return ((((((((((((ext == ben::String("epub")) || (ext == ben::String("pdf"))) || (ext == ben::String("txt"))) || (ext == ben::String("md"))) || (ext == ben::String("html"))) || (ext == ben::String("htm"))) || (ext == ben::String("cbz"))) || (ext == ben::String("cbr"))) || (ext == ben::String("cb7"))) || (ext == ben::String("cbt"))) || (ext == ben::String("mobi"))) || (ext == ben::String("azw3")));
}

bool library___is_audio_ext(const ben::String& ext) {
  BEN_TRACE_FN("library___is_audio_ext", "src/library.ben", 33);
  BEN_TRACE_LINE(34);
  return ((((((ext == ben::String("m4b")) || (ext == ben::String("mp3"))) || (ext == ben::String("m4a"))) || (ext == ben::String("flac"))) || (ext == ben::String("ogg"))) || (ext == ben::String("opus")));
}

ben::Array<ben::String> library___infer_title_author(const ben::String& stem) {
  BEN_TRACE_FN("library___infer_title_author", "src/library.ben", 36);
  BEN_TRACE_LINE(38);
  if (ben::contains_any(stem, ben::String(" - "))) {
    auto parts = ben::str_split(stem, ben::String(" - "));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
      return ben::make_arr_or_tup(ben::get_idx<1>(parts).trim(), ben::get_idx<0>(parts).trim());
    }
  }
  BEN_TRACE_LINE(42);
  return ben::make_arr_or_tup(string__replace(stem, ben::make_arr_or_tup(ben::String("_"), ben::String(" "))), ben::String(""));
}

void library___scan_dir_rec(const Db& dbh, const ben::String& dir, ScanReport& rep, int64_t depth) {
  BEN_TRACE_FN("library___scan_dir_rec", "src/library.ben", 44);
  BEN_TRACE_LINE(45);
  if (((depth > static_cast<int64_t>(4LL)) || (!fs__path_exists(dir)))) {
    return;
  }
  BEN_TRACE_LINE(47);
  auto entries = fs__list_dir(dir);
  BEN_TRACE_LINE(48);
  { auto __ben_iter = entries;
  for (const auto& name : __ben_iter) {
    if (ben::str_starts_with(name, ben::String("."))) {
      continue;
    }
    auto full = (ben::to_str(dir) + ben::String("/") + ben::to_str(name));
    if (fs_is_dir(full)) {
      auto sub = fs__list_dir(full);
      auto has_audio = false;
      int64_t track_cnt = static_cast<int64_t>(0LL);
      { auto __ben_iter = sub;
      for (const auto& sname : __ben_iter) {
        auto sext = library___ext(sname);
        if (library___is_audio_ext(sext)) {
          has_audio = true;
          track_cnt += static_cast<int64_t>(1LL);
        }
      } }
      if (has_audio) {
        auto ta = library___infer_title_author(name);
        (void)(db__upsert_work_and_asset(dbh, ben::get_idx<0>(ta), ben::get_idx<1>(ta), static_cast<int64_t>(0LL), ben::String(""), ben::String("audiobook"), ben::String("mp3"), full, (track_cnt * static_cast<int64_t>(12000000LL)), (track_cnt * static_cast<int64_t>(1800LL)), ben::String("scan")));
        rep.audiobooks += static_cast<int64_t>(1LL);
        rep.scanned_files += track_cnt;
      } else {
        library___scan_dir_rec(dbh, full, rep, (depth + static_cast<int64_t>(1LL)));
      }
    } else {
      auto ext = library___ext(name);
      if (library___is_ebook_ext(ext)) {
        auto ta = library___infer_title_author(library___stem(name));
        (void)(db__upsert_work_and_asset(dbh, ben::get_idx<0>(ta), ben::get_idx<1>(ta), static_cast<int64_t>(0LL), ben::String(""), ben::String("ebook"), ext, full, static_cast<int64_t>(512000LL), static_cast<int64_t>(0LL), ben::String("scan")));
        rep.ebooks += static_cast<int64_t>(1LL);
        rep.scanned_files += static_cast<int64_t>(1LL);
      } else {
        if (library___is_audio_ext(ext)) {
          auto ta = library___infer_title_author(library___stem(name));
          (void)(db__upsert_work_and_asset(dbh, ben::get_idx<0>(ta), ben::get_idx<1>(ta), static_cast<int64_t>(0LL), ben::String(""), ben::String("audiobook"), ext, full, static_cast<int64_t>(64000000LL), static_cast<int64_t>(18000LL), ben::String("scan")));
          rep.audiobooks += static_cast<int64_t>(1LL);
          rep.scanned_files += static_cast<int64_t>(1LL);
        }
      }
    }
  } }
}

ScanReport library__scan_folders(const Db& dbh, const ben::Array<ben::String>& dirs) {
  BEN_TRACE_FN("library__scan_folders", "src/library.ben", 82);
  BEN_TRACE_LINE(83);
  auto rep = ScanReport{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(84);
  { auto __ben_iter = dirs;
  for (const auto& d : __ben_iter) {
    auto t = d.trim();
    if ((!t.empty())) {
      library___scan_dir_rec(dbh, t, rep, static_cast<int64_t>(0LL));
    }
  } }
  BEN_TRACE_LINE(88);
  auto all = db__list_works(dbh);
  BEN_TRACE_LINE(89);
  rep.works = __ben_field_or_len(all);
  BEN_TRACE_LINE(90);
  return rep;
}

ben::Array<ben::String> library__chapter_titles_for(const WorkDetail& work) {
  BEN_TRACE_FN("library__chapter_titles_for", "src/library.ben", 94);
  BEN_TRACE_LINE(95);
  auto t = models__to_lower(work.summary.title);
  BEN_TRACE_LINE(96);
  if (ben::contains_any(t, ben::String("moby"))) {
    return ben::make_arr_or_tup(ben::String("Chapter 1 · Loomings"), ben::String("Chapter 2 · The Carpet-Bag"), ben::String("Chapter 3 · The Spouter-Inn"), ben::String("Chapter 4 · The Counterpane"));
  }
  BEN_TRACE_LINE(98);
  if (ben::contains_any(t, ben::String("pride"))) {
    return ben::make_arr_or_tup(ben::String("Chapter 1 · First Impressions"), ben::String("Chapter 2 · Mr. Bennet Visits"), ben::String("Chapter 3 · The Assembly Ball"), ben::String("Chapter 4 · Jane and Elizabeth"));
  }
  BEN_TRACE_LINE(100);
  if (ben::contains_any(t, ben::String("frankenstein"))) {
    return ben::make_arr_or_tup(ben::String("Letter I · To Mrs. Saville"), ben::String("Letter II · Archangel"), ben::String("Chapter 1 · Early Days"), ben::String("Chapter 4 · The Creation"));
  }
  BEN_TRACE_LINE(102);
  if (ben::contains_any(t, ben::String("odyssey"))) {
    return ben::make_arr_or_tup(ben::String("Book I · Athena Visits Telemachus"), ben::String("Book V · Calypso's Island"), ben::String("Book IX · The Cyclops"));
  }
  BEN_TRACE_LINE(104);
  return ben::make_arr_or_tup(ben::String("Chapter 1 · Opening"), ben::String("Chapter 2 · Continuation"));
}

ben::String library__chapter_text_for(const WorkDetail& work, int64_t chapter_idx) {
  BEN_TRACE_FN("library__chapter_text_for", "src/library.ben", 106);
  BEN_TRACE_LINE(108);
  { auto __ben_iter = work.assets;
  for (const auto& a : __ben_iter) {
    if ((((a.kind == ben::String("ebook")) && ((a.format == ben::String("txt")) || (a.format == ben::String("md")))) && fs__path_exists(a.path))) {
      auto raw = ben::or_else(fs__read_text(a.path), ben::String(""));
      if ((!raw.empty())) {
        return raw;
      }
    }
  } }
  BEN_TRACE_LINE(114);
  auto t = models__to_lower(work.summary.title);
  BEN_TRACE_LINE(115);
  if (ben::contains_any(t, ben::String("moby"))) {
    if ((chapter_idx == static_cast<int64_t>(0LL))) {
      return ben::String("Call me Ishmael. Some years ago — never mind how long precisely — having little or no money in my purse, and nothing particular to interest me on shore, I thought I would sail about a little and see the watery part of the world. It is a way I have of driving off the spleen and regulating the circulation. Whenever I find myself growing grim about the mouth; whenever it is a damp, drizzly November in my soul; whenever I find myself involuntarily pausing before coffin warehouses, and bringing up the rear of every funeral I meet; then, I account it high time to get to sea as soon as I can. This is my substitute for pistol and ball. With a philosophical flourish Cato throws himself upon his sword; I quietly take to the ship. There is nothing surprising in this. If they but knew it, almost all men in their degree, some time or other, cherish very nearly the same feelings towards the ocean with me. Circumambulate the city of a dreamy Sabbath afternoon. Go from Corlears Hook to Coenties Slip, and from thence, by Whitehall, northward. What do you see? Posted like silent sentinels all around the town, stand thousands upon thousands of mortal men fixed in ocean reveries.");
    }
    return ben::String("I stuffed a shirt or two into my old carpet-bag, tucked it under my arm, and started for Cape Horn and the Pacific. Quitting the good city of old Manhatto, I duly arrived in New Bedford. It was a Saturday night in December. Much was I disappointed upon learning that the little packet for Nantucket had already sailed, and that no way of reaching that place would offer, till the following Monday.");
  }
  BEN_TRACE_LINE(119);
  if (ben::contains_any(t, ben::String("pride"))) {
    if ((chapter_idx == static_cast<int64_t>(0LL))) {
      return ben::String("It is a truth universally acknowledged, that a single man in possession of a good fortune, must be in want of a wife. However little known the feelings or views of such a man may be on his first entering a neighbourhood, this truth is so well fixed in the minds of the surrounding families, that he is considered the rightful property of some one or other of their daughters. \"My dear Mr. Bennet,\" said his lady to him one day, \"have you heard that Netherfield Park is let at last?\" Mr. Bennet replied that he had not. \"But it is,\" returned she; \"for Mrs. Long has just been here, and she told me all about it.\" Mr. Bennet made no answer. \"Do you not want to know who has taken it?\" cried his wife impatiently. \"You want to tell me, and I have no objection to hearing it.\" This was invitation enough.");
    }
    return ben::String("Mr. Bennet was among the earliest of those who waited on Mr. Bingley. He had always intended to visit him, though to the last always assuring his wife that he should not go; and till the evening after the visit was paid she had no knowledge of it.");
  }
  BEN_TRACE_LINE(123);
  if (ben::contains_any(t, ben::String("frankenstein"))) {
    return ben::String("You will rejoice to hear that no disaster has accompanied the commencement of an enterprise which you have regarded with such evil forebodings. I arrived here yesterday, and my first task is to assure my dear sister of my welfare and increasing confidence in the success of my undertaking. I am already far north of London, and as I walk in the streets of Petersburgh, I feel a cold northern breeze play upon my cheeks, which braces my nerves and fills me with delight.");
  }
  BEN_TRACE_LINE(125);
  if (ben::contains_any(t, ben::String("odyssey"))) {
    return ben::String("Tell me, Muse, of the man of many ways, who was driven far journeys, after he had sacked Troy's sacred citadel. Many were they whose cities he saw, whose minds he learned of, many the pains he suffered in his spirit on the wide sea, struggling for his own life and the homecoming of his companions.");
  }
  BEN_TRACE_LINE(127);
  if (ben::contains_any(t, ben::String("meditations"))) {
    return ben::String("From my grandfather Verus I learned good morals and the government of my temper. From the reputation and remembrance of my father, modesty and a manly character. From my mother, piety and beneficence, and abstinence, not only from evil deeds, but even from evil thoughts; and further, simplicity in my way of living, far removed from the habits of the rich.");
  }
  BEN_TRACE_LINE(129);
  return (ben::String("Opening chapter of ") + ben::to_str(work.summary.title) + ben::String(" by ") + ben::to_str(work.summary.author) + ben::String(". Select any sentence below to jump the synced audiobook narration to that exact moment."));
}

ben::Array<SearchHit> library__discover_catalog(const ben::String& query, const DuetSettings& s) {
  BEN_TRACE_FN("library__discover_catalog", "src/library.ben", 131);
  BEN_TRACE_LINE(132);
  auto q = models__to_lower(query.trim());
  BEN_TRACE_LINE(133);
  ben::Array<SearchHit> pool = ben::make_arr_or_tup(SearchHit{ben::String("g1"), ben::String("The Count of Monte Cristo"), ben::String("Alexandre Dumas"), ben::String("ebook"), ben::String("Standard Ebooks"), ben::String("epub"), static_cast<int64_t>(1920000LL), static_cast<int64_t>(0LL), ben::String("https://standardebooks.org"), false}, SearchHit{ben::String("g2"), ben::String("The Count of Monte Cristo"), ben::String("Alexandre Dumas"), ben::String("audiobook"), ben::String("LibriVox"), ben::String("mp3"), static_cast<int64_t>(780000000LL), static_cast<int64_t>(0LL), ben::String("https://librivox.org"), false}, SearchHit{ben::String("g3"), ben::String("Jane Eyre"), ben::String("Charlotte Bronte"), ben::String("ebook"), ben::String("Project Gutenberg"), ben::String("epub"), static_cast<int64_t>(840000LL), static_cast<int64_t>(0LL), ben::String("https://gutenberg.org"), false}, SearchHit{ben::String("g4"), ben::String("Jane Eyre"), ben::String("Charlotte Bronte"), ben::String("audiobook"), ben::String("LibriVox"), ben::String("m4b"), static_cast<int64_t>(420000000LL), static_cast<int64_t>(0LL), ben::String("https://librivox.org"), false}, SearchHit{ben::String("g5"), ben::String("Middlemarch"), ben::String("George Eliot"), ben::String("ebook"), ben::String("Standard Ebooks"), ben::String("epub"), static_cast<int64_t>(1450000LL), static_cast<int64_t>(0LL), ben::String("https://standardebooks.org"), false}, SearchHit{ben::String("g6"), ben::String("The Brothers Karamazov"), ben::String("Fyodor Dostoevsky"), ben::String("ebook"), ben::String("Internet Archive"), ben::String("epub"), static_cast<int64_t>(1680000LL), static_cast<int64_t>(0LL), ben::String("https://archive.org"), false}, SearchHit{ben::String("g7"), ben::String("The Brothers Karamazov"), ben::String("Fyodor Dostoevsky"), ben::String("audiobook"), ben::String("LibriVox"), ben::String("mp3"), static_cast<int64_t>(910000000LL), static_cast<int64_t>(0LL), ben::String("https://librivox.org"), false}, SearchHit{ben::String("g8"), ben::String("Dracula"), ben::String("Bram Stoker"), ben::String("ebook"), ben::String("Project Gutenberg"), ben::String("epub"), static_cast<int64_t>(720000LL), static_cast<int64_t>(0LL), ben::String("https://gutenberg.org"), false}, SearchHit{ben::String("g9"), ben::String("Treasure Island"), ben::String("Robert Louis Stevenson"), ben::String("audiobook"), ben::String("LibriVox"), ben::String("m4b"), static_cast<int64_t>(215000000LL), static_cast<int64_t>(0LL), ben::String("https://librivox.org"), false}, SearchHit{ben::String("g10"), ben::String("Dune"), ben::String("Frank Herbert"), ben::String("ebook"), ben::String("Anna's Archive"), ben::String("epub"), static_cast<int64_t>(1120000LL), static_cast<int64_t>(0LL), ben::String("https://annas-archive.org"), false}, SearchHit{ben::String("g11"), ben::String("Dune"), ben::String("Frank Herbert"), ben::String("audiobook"), ben::String("Audiobook Bay"), ben::String("m4b"), static_cast<int64_t>(590000000LL), static_cast<int64_t>(42LL), ben::String("https://audiobookbay.lu"), false});
  BEN_TRACE_LINE(146);
  ben::Array<SearchHit> out;
  BEN_TRACE_LINE(147);
  { auto __ben_iter = pool;
  for (const auto& hit : __ben_iter) {
    auto enabled = true;
    if (((hit.source == ben::String("Project Gutenberg")) && (!s.src_gutenberg))) {
      enabled = false;
    } else {
      if (((hit.source == ben::String("Standard Ebooks")) && (!s.src_standard_ebooks))) {
        enabled = false;
      } else {
        if (((hit.source == ben::String("Internet Archive")) && (!s.src_internet_archive))) {
          enabled = false;
        } else {
          if (((hit.source == ben::String("LibriVox")) && (!s.src_librivox))) {
            enabled = false;
          } else {
            if (((hit.source == ben::String("Anna's Archive")) && (!s.src_annas_archive))) {
              enabled = false;
            } else {
              if (((hit.source == ben::String("LibGen")) && (!s.src_libgen))) {
                enabled = false;
              } else {
                if (((hit.source == ben::String("Audiobook Bay")) && (!s.src_audiobookbay))) {
                  enabled = false;
                }
              }
            }
          }
        }
      }
    }
    if (enabled) {
      if ((((q.empty() || ben::contains_any(models__to_lower(hit.title), q)) || ben::contains_any(models__to_lower(hit.author), q)) || ben::contains_any(models__to_lower(hit.source), q))) {
        out.push_back(hit);
      }
    }
  } }
  BEN_TRACE_LINE(166);
  return out;
}

ben::Array<BriefingSegment> library__daily_briefing_segments() {
  BEN_TRACE_FN("library__daily_briefing_segments", "src/library.ben", 168);
  BEN_TRACE_LINE(169);
  return ben::make_arr_or_tup(BriefingSegment{static_cast<int64_t>(0LL), ben::String("AI & Compilers"), ben::String("Local open-weights TTS reaches expressive multi-speaker dialogue"), ben::String("Simon Willison"), static_cast<int64_t>(0LL), static_cast<int64_t>(245LL), ben::String("Host Clara")}, BriefingSegment{static_cast<int64_t>(1LL), ben::String("Literature"), ben::String("Standard Ebooks passes 1,000 meticulously typeset public-domain editions"), ben::String("Standard Ebooks"), static_cast<int64_t>(245LL), static_cast<int64_t>(190LL), ben::String("Host Julian")}, BriefingSegment{static_cast<int64_t>(2LL), ben::String("Systems"), ben::String("Wayland compositor rendering latency drops below 4ms in software fallback"), ben::String("LWN"), static_cast<int64_t>(435LL), static_cast<int64_t>(280LL), ben::String("Host Clara")}, BriefingSegment{static_cast<int64_t>(3LL), ben::String("History"), ben::String("New multispectral scans reveal lost commentary on Herculaneum papyri"), ben::String("Reactor"), static_cast<int64_t>(715LL), static_cast<int64_t>(215LL), ben::String("Host Julian")});
}

