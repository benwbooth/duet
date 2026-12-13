#include "ben_common.hpp"

ben::String reader_api___strip_punct(const ben::String& w) {
  BEN_TRACE_FN("reader_api___strip_punct", "src/reader_api.ben", 21);
  BEN_TRACE_LINE(22);
  auto s = models__to_lower(w.trim());
  BEN_TRACE_LINE(23);
  int64_t start = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(24);
  auto end = __ben_field_or_len(s);
  BEN_TRACE_LINE(25);
  while ((start < end)) {
    auto b = ben::str_byte_at(s, start);
    if (models__is_ascii_alnum(b)) {
      break;
    }
    start += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(30);
  while ((end > start)) {
    auto b = ben::str_byte_at(s, (end - static_cast<int64_t>(1LL)));
    if (models__is_ascii_alnum(b)) {
      break;
    }
    end -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(35);
  return ben::ben_slice(s, start, end);
}

DictEntry reader_api___lookup_exact(const ben::String& w) {
  BEN_TRACE_FN("reader_api___lookup_exact", "src/reader_api.ben", 37);
  BEN_TRACE_LINE(38);
  if ((w == ben::String("ishmael"))) {
    return DictEntry{ben::String("ishmael"), ben::String("proper noun"), ben::String("The wandering narrator of Herman Melville's Moby-Dick; biblical outcast figure."), ben::String("Hebrew Yishma'el ('God will hear').")};
  } else {
    if ((w == ben::String("spleen"))) {
      return DictEntry{ben::String("spleen"), ben::String("noun"), ben::String("Melancholy, irritability, or low spirits (19th-century literary usage)."), ben::String("Greek splen, formerly considered the seat of melancholy.")};
    } else {
      if ((w == ben::String("hypos"))) {
        return DictEntry{ben::String("hypos"), ben::String("noun"), ben::String("Hypochondria; morbid depression of spirits."), ben::String("19th-century colloquial abbreviation of hypochondria.")};
      } else {
        if ((w == ben::String("circumambulate"))) {
          return DictEntry{ben::String("circumambulate"), ben::String("verb"), ben::String("To walk all the way around, especially thoughtfully or ritualistically."), ben::String("Latin circum ('around') + ambulare ('to walk').")};
        } else {
          if (((w == ben::String("reveries")) || (w == ben::String("reverie")))) {
            return DictEntry{ben::String("reverie"), ben::String("noun"), ben::String("A state of being pleasantly lost in one's thoughts; a daydream."), ben::String("Old French reverie ('wildness, daydreaming').")};
          } else {
            if ((w == ben::String("universally"))) {
              return DictEntry{ben::String("universally"), ben::String("adverb"), ben::String("By everyone; in every case or place without exception."), ben::String("Latin universalis ('of the whole').")};
            } else {
              if (((w == ben::String("acknowledged")) || (w == ben::String("acknowledge")))) {
                return DictEntry{ben::String("acknowledge"), ben::String("verb"), ben::String("To accept or admit the existence, truth, or authority of something."), ben::String("Old English oncnawan ('to know, recognize').")};
              } else {
                if ((w == ben::String("fortune"))) {
                  return DictEntry{ben::String("fortune"), ben::String("noun"), ben::String("Substantial wealth and property; or chance and destiny."), ben::String("Latin fortuna ('chance, luck').")};
                } else {
                  if (((w == ben::String("neighbourhood")) || (w == ben::String("neighborhood")))) {
                    return DictEntry{ben::String("neighbourhood"), ben::String("noun"), ben::String("A surrounding district or community of nearby families."), ben::String("Old English neahgebur ('near-dweller').")};
                  } else {
                    if ((w == ben::String("philosophical"))) {
                      return DictEntry{ben::String("philosophical"), ben::String("adjective"), ben::String("Calm, rational, and stoical in the face of difficulty; relating to philosophy."), ben::String("Greek philosophia ('love of wisdom').")};
                    } else {
                      if ((w == ben::String("enterprise"))) {
                        return DictEntry{ben::String("enterprise"), ben::String("noun"), ben::String("A bold, difficult, or important project or undertaking."), ben::String("Old French enterprise ('undertaken').")};
                      } else {
                        if (((w == ben::String("forebodings")) || (w == ben::String("foreboding")))) {
                          return DictEntry{ben::String("foreboding"), ben::String("noun"), ben::String("A fearful apprehension; a feeling that something bad will happen."), ben::String("Old English forebodian ('to announce beforehand').")};
                        } else {
                          if (((w == ben::String("whaling")) || (w == ben::String("whale")))) {
                            return DictEntry{ben::String("whale"), ben::String("noun"), ben::String("A large marine mammal of the order Cetacea, hunted in 19th-century maritime trade."), ben::String("Old English hwael.")};
                          } else {
                            if (((w == ben::String("sentinels")) || (w == ben::String("sentinel")))) {
                              return DictEntry{ben::String("sentinel"), ben::String("noun"), ben::String("A guard or watcher stationed to keep lookout."), ben::String("Italian sentinella ('guard, watch').")};
                            } else {
                              if ((w == ben::String("beneficence"))) {
                                return DictEntry{ben::String("beneficence"), ben::String("noun"), ben::String("The quality or practice of doing good and showing active kindness."), ben::String("Latin beneficentia ('well-doing').")};
                              } else {
                                if ((w == ben::String("abstinence"))) {
                                  return DictEntry{ben::String("abstinence"), ben::String("noun"), ben::String("Voluntary restraint from indulging an appetite or desire."), ben::String("Latin abstinere ('to hold back from').")};
                                } else {
                                  if ((w == ben::String("homecoming"))) {
                                    return DictEntry{ben::String("homecoming"), ben::String("noun"), ben::String("An arrival or return home after a long absence or voyage."), ben::String("Old English ham ('home') + cuman ('to come').")};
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
  BEN_TRACE_LINE(72);
  return DictEntry{w, ben::String(""), ben::String(""), ben::String("")};
}

DictEntry reader_api__define_word(const ben::String& raw_word) {
  BEN_TRACE_FN("reader_api__define_word", "src/reader_api.ben", 74);
  BEN_TRACE_LINE(75);
  auto w = reader_api___strip_punct(raw_word);
  BEN_TRACE_LINE(76);
  if (w.empty()) {
    return DictEntry{ben::String(""), ben::String("unknown"), ben::String("Provide a word to look up its literary definition."), ben::String("")};
  }
  BEN_TRACE_LINE(78);
  auto hit = reader_api___lookup_exact(w);
  BEN_TRACE_LINE(79);
  if ((!hit.definition.empty())) {
    return hit;
  }
  BEN_TRACE_LINE(82);
  if ((ben::str_ends_with(w, ben::String("s")) && (__ben_field_or_len(w) > static_cast<int64_t>(3LL)))) {
    auto s1 = reader_api___lookup_exact(ben::ben_slice(w, static_cast<int64_t>(0LL), (__ben_field_or_len(w) - static_cast<int64_t>(1LL))));
    if ((!s1.definition.empty())) {
      return s1;
    }
  }
  BEN_TRACE_LINE(86);
  if ((ben::str_ends_with(w, ben::String("es")) && (__ben_field_or_len(w) > static_cast<int64_t>(4LL)))) {
    auto s2 = reader_api___lookup_exact(ben::ben_slice(w, static_cast<int64_t>(0LL), (__ben_field_or_len(w) - static_cast<int64_t>(2LL))));
    if ((!s2.definition.empty())) {
      return s2;
    }
  }
  BEN_TRACE_LINE(90);
  if ((ben::str_ends_with(w, ben::String("ed")) && (__ben_field_or_len(w) > static_cast<int64_t>(4LL)))) {
    auto s3 = reader_api___lookup_exact(ben::ben_slice(w, static_cast<int64_t>(0LL), (__ben_field_or_len(w) - static_cast<int64_t>(2LL))));
    if ((!s3.definition.empty())) {
      return s3;
    }
  }
  BEN_TRACE_LINE(94);
  if ((ben::str_ends_with(w, ben::String("ing")) && (__ben_field_or_len(w) > static_cast<int64_t>(5LL)))) {
    auto s4 = reader_api___lookup_exact(ben::ben_slice(w, static_cast<int64_t>(0LL), (__ben_field_or_len(w) - static_cast<int64_t>(3LL))));
    if ((!s4.definition.empty())) {
      return s4;
    }
  }
  BEN_TRACE_LINE(98);
  return DictEntry{w, ben::String("lexical entry"), (ben::String("Literary vocabulary term '") + ben::to_str(w) + ben::String("' (") + ben::to_str(__ben_field_or_len(w)) + ben::String(" letters) — offline dictionary fallback active; connect Wiktionary or local LLM for extended etymology.")), ben::String("English literary corpus")};
}

ben::String reader_api__dict_entry_json(const DictEntry& e) {
  BEN_TRACE_FN("reader_api__dict_entry_json", "src/reader_api.ben", 105);
  BEN_TRACE_LINE(106);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("word"), e.word), json__kv(ben::String("part_of_speech"), e.pos), json__kv(ben::String("definition"), e.definition), json__kv(ben::String("etymology"), e.etymology)));
}

ComicInfo reader_api__detect_comic_info(const WorkDetail& work) {
  BEN_TRACE_FN("reader_api__detect_comic_info", "src/reader_api.ben", 113);
  BEN_TRACE_LINE(114);
  { auto __ben_iter = work.assets;
  for (const auto& a : __ben_iter) {
    auto fmt = models__to_lower(a.format);
    if (((((fmt == ben::String("cbz")) || (fmt == ben::String("cbr"))) || (fmt == ben::String("cb7"))) || (fmt == ben::String("cbt")))) {
      auto tl = models__to_lower(work.summary.title);
      auto is_rtl = ((ben::contains_any(tl, ben::String("manga")) || ben::contains_any(tl, ben::String("akira"))) || ben::contains_any(tl, ben::String("vol.")));
      auto pg = work.pages;
      if ((pg <= static_cast<int64_t>(0LL))) {
        pg = static_cast<int64_t>(24LL);
      }
      return ComicInfo{true, fmt, pg, is_rtl, true};
    }
  } }
  BEN_TRACE_LINE(123);
  auto pg2 = work.pages;
  BEN_TRACE_LINE(124);
  if ((pg2 <= static_cast<int64_t>(0LL))) {
    pg2 = static_cast<int64_t>(12LL);
  }
  BEN_TRACE_LINE(126);
  return ComicInfo{false, ben::String("epub"), ben::move(pg2), false, false};
}

ben::String reader_api__comic_info_json(const WorkDetail& work) {
  BEN_TRACE_FN("reader_api__comic_info_json", "src/reader_api.ben", 128);
  BEN_TRACE_LINE(129);
  auto ci = reader_api__detect_comic_info(work);
  BEN_TRACE_LINE(130);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("is_comic"), ci.is_comic), json__kv(ben::String("format"), ci.format), json__kv_int(ben::String("pages"), ci.pages), json__kv_bool(ben::String("rtl"), ci.rtl), json__kv_bool(ben::String("double_page_spread"), ci.spread)));
}

ben::String reader_api__chapter_layout_json(const WorkDetail& work, int64_t ch_idx) {
  BEN_TRACE_FN("reader_api__chapter_layout_json", "src/reader_api.ben", 138);
  BEN_TRACE_LINE(139);
  auto chapters = library__chapter_titles_for(work);
  BEN_TRACE_LINE(140);
  auto ci = ch_idx;
  BEN_TRACE_LINE(141);
  if ((ci < static_cast<int64_t>(0LL))) {
    ci = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(143);
  if ((ci >= __ben_field_or_len(chapters))) {
    ci = (__ben_field_or_len(chapters) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(145);
  auto ch_title = chapters[ci];
  BEN_TRACE_LINE(146);
  auto raw_text = library__chapter_text_for(work, ci);
  BEN_TRACE_LINE(147);
  auto sents = models__split_sentences(raw_text);
  BEN_TRACE_LINE(148);
  ben::Array<ben::String> s_items;
  BEN_TRACE_LINE(149);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(150);
  { auto __ben_iter = sents;
  for (const auto& sent : __ben_iter) {
    auto sp = models__sync_time_for_sentence(work.sync_spans, ci, idx);
    s_items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("index"), idx), json__kv(ben::String("text"), sent), json__kv_int(ben::String("start_sec"), sp.start_sec), json__kv_int(ben::String("end_sec"), sp.end_sec))));
    idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(159);
  return json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("work_id"), work.summary.id), json__kv(ben::String("title"), work.summary.title), json__kv_int(ben::String("chapter"), ci), json__kv_int(ben::String("chapter_count"), __ben_field_or_len(chapters)), json__kv(ben::String("chapter_title"), ch_title), json__kv_int(ben::String("sentence_count"), __ben_field_or_len(sents)), (ben::String("\"sentences\":") + ben::to_str(json__arr(s_items)))));
}

ben::Array<SyncSpan> reader_api__align_sentences_to_duration(const ben::Array<ben::String>& sents, int64_t chapter, int64_t track, int64_t total_secs) {
  BEN_TRACE_FN("reader_api__align_sentences_to_duration", "src/reader_api.ben", 170);
  BEN_TRACE_LINE(171);
  ben::Array<SyncSpan> out;
  BEN_TRACE_LINE(172);
  if (sents.empty()) {
    return out;
  }
  BEN_TRACE_LINE(174);
  int64_t total_chars = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(175);
  { auto __ben_iter = sents;
  for (const auto& s : __ben_iter) {
    auto w = __ben_field_or_len(s.trim());
    if ((w < static_cast<int64_t>(8LL))) {
      w = static_cast<int64_t>(8LL);
    }
    total_chars += w;
  } }
  BEN_TRACE_LINE(180);
  if ((total_chars <= static_cast<int64_t>(0LL))) {
    total_chars = (__ben_field_or_len(sents) * static_cast<int64_t>(10LL));
  }
  BEN_TRACE_LINE(182);
  auto dur = total_secs;
  BEN_TRACE_LINE(183);
  if ((dur < (__ben_field_or_len(sents) * static_cast<int64_t>(2LL)))) {
    dur = (__ben_field_or_len(sents) * static_cast<int64_t>(5LL));
  }
  BEN_TRACE_LINE(185);
  int64_t cur_sec = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(186);
  int64_t acc_chars = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(187);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(188);
  while ((i < __ben_field_or_len(sents))) {
    auto w = __ben_field_or_len(sents[i].trim());
    if ((w < static_cast<int64_t>(8LL))) {
      w = static_cast<int64_t>(8LL);
    }
    acc_chars += w;
    auto end_sec = ((acc_chars * dur) / total_chars);
    if (((i + static_cast<int64_t>(1LL)) == __ben_field_or_len(sents))) {
      end_sec = dur;
    }
    if ((end_sec <= cur_sec)) {
      end_sec = (cur_sec + static_cast<int64_t>(1LL));
    }
    out.push_back(SyncSpan{chapter, i, track, ben::move(cur_sec), end_sec});
    cur_sec = end_sec;
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(207);
  return out;
}

ben::Array<ben::String> reader_api__resegment_text(const ben::String& text, int64_t max_chars) {
  BEN_TRACE_FN("reader_api__resegment_text", "src/reader_api.ben", 210);
  BEN_TRACE_LINE(211);
  auto base = models__split_sentences(text);
  BEN_TRACE_LINE(212);
  if ((max_chars <= static_cast<int64_t>(20LL))) {
    return base;
  }
  BEN_TRACE_LINE(214);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(215);
  { auto __ben_iter = base;
  for (const auto& s : __ben_iter) {
    if ((__ben_field_or_len(s) <= max_chars)) {
      out.push_back(s);
    } else {
      auto parts = ben::str_split(s, ben::String("; "));
      if ((__ben_field_or_len(parts) > static_cast<int64_t>(1LL))) {
        int64_t pi = static_cast<int64_t>(0LL);
        { auto __ben_iter = parts;
        for (const auto& p : __ben_iter) {
          auto t = p.trim();
          if ((!t.empty())) {
            if (((pi + static_cast<int64_t>(1LL)) < __ben_field_or_len(parts))) {
              out.push_back((ben::to_str(t) + ben::String(";")));
            } else {
              out.push_back(t);
            }
          }
          pi += static_cast<int64_t>(1LL);
        } }
      } else {
        out.push_back(s);
      }
    }
  } }
  BEN_TRACE_LINE(232);
  return out;
}

ben::Array<ben::String> reader_api__assign_cast_speakers(const ben::Array<ben::String>& sents, const ben::Array<CastMember>& cast) {
  BEN_TRACE_FN("reader_api__assign_cast_speakers", "src/reader_api.ben", 235);
  BEN_TRACE_LINE(236);
  auto narrator = ben::String("Narrator");
  BEN_TRACE_LINE(237);
  ben::Array<ben::String> char_names;
  BEN_TRACE_LINE(238);
  { auto __ben_iter = cast;
  for (const auto& c : __ben_iter) {
    if (c.is_narrator) {
      narrator = c.name;
    } else {
      char_names.push_back(c.name);
    }
  } }
  BEN_TRACE_LINE(243);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(244);
  int64_t char_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(245);
  { auto __ben_iter = sents;
  for (const auto& s : __ben_iter) {
    if ((ben::contains_any(s, ben::String("\"")) && (!char_names.empty()))) {
      auto chosen = char_names[(char_idx % __ben_field_or_len(char_names))];
      out.push_back(chosen);
      char_idx += static_cast<int64_t>(1LL);
    } else {
      out.push_back(narrator);
    }
  } }
  BEN_TRACE_LINE(252);
  return out;
}

