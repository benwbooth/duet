#include "ben_common.hpp"

DuetSettings models__default_settings() {
  BEN_TRACE_FN("models__default_settings", "src/models.ben", 156);
  BEN_TRACE_LINE(157);
  return DuetSettings{[&]() { auto _v0 = ben::String("/home/ben/Books"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), ben::String("data/imports"), ben::String(""), ben::String(""), true, true, true, true, true, false, false, false, false, ben::String("http://127.0.0.1:8080"), false, ben::String("http://127.0.0.1:11434/v1/chat/completions"), ben::String("qwen3:8b"), ben::String("http://127.0.0.1:8880/v1/audio/speech"), ben::String("dark"), static_cast<int64_t>(16LL), ben::String("pages"), true, true, false, true};
}

int64_t models__hue_of(const ben::String& s) {
  BEN_TRACE_FN("models__hue_of", "src/models.ben", 185);
  BEN_TRACE_LINE(186);
  int64_t h = static_cast<int64_t>(7LL);
  BEN_TRACE_LINE(187);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(188);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(189);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b < static_cast<int64_t>(0LL))) {
      h = (((h * static_cast<int64_t>(31LL)) + (b + static_cast<int64_t>(256LL))) % static_cast<int64_t>(360LL));
    } else {
      h = (((h * static_cast<int64_t>(31LL)) + b) % static_cast<int64_t>(360LL));
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(196);
  if ((h < static_cast<int64_t>(0LL))) {
    return (static_cast<int64_t>(0LL) - h);
  }
  BEN_TRACE_LINE(198);
  return h;
}

bool models__is_ascii_alnum(int64_t b) {
  BEN_TRACE_FN("models__is_ascii_alnum", "src/models.ben", 200);
  BEN_TRACE_LINE(201);
  return ((((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL))) || ((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL)))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL))));
}

int64_t models__ascii_lower_byte(int64_t b) {
  BEN_TRACE_FN("models__ascii_lower_byte", "src/models.ben", 203);
  BEN_TRACE_LINE(204);
  if (((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL)))) {
    return (b + static_cast<int64_t>(32LL));
  }
  BEN_TRACE_LINE(206);
  return b;
}

ben::String models__normalize(const ben::String& s) {
  BEN_TRACE_FN("models__normalize", "src/models.ben", 209);
  BEN_TRACE_LINE(210);
  auto out = ben::String("");
  BEN_TRACE_LINE(211);
  auto prev_space = true;
  BEN_TRACE_LINE(212);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(213);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(214);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b < static_cast<int64_t>(0LL))) {
      b += static_cast<int64_t>(256LL);
    }
    if (models__is_ascii_alnum(b)) {
      auto lb = models__ascii_lower_byte(b);
      out += ben::str_from_byte(lb);
      prev_space = false;
    } else {
      if ((!prev_space)) {
        out += ben::String(" ");
        prev_space = true;
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(227);
  return out.trim();
}

ben::String models__strip_paren(const ben::String& s) {
  BEN_TRACE_FN("models__strip_paren", "src/models.ben", 229);
  BEN_TRACE_LINE(230);
  auto out = ben::String("");
  BEN_TRACE_LINE(231);
  int64_t depth = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(232);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(233);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(234);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((b == static_cast<int64_t>(40LL)) || (b == static_cast<int64_t>(91LL)))) {
      depth += static_cast<int64_t>(1LL);
    } else {
      if (((b == static_cast<int64_t>(41LL)) || (b == static_cast<int64_t>(93LL)))) {
        if ((depth > static_cast<int64_t>(0LL))) {
          depth -= static_cast<int64_t>(1LL);
        }
      } else {
        if ((depth == static_cast<int64_t>(0LL))) {
          out += ben::str_from_byte(b);
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(244);
  return out;
}

ben::String models__title_key(const ben::String& s) {
  BEN_TRACE_FN("models__title_key", "src/models.ben", 246);
  BEN_TRACE_LINE(247);
  auto base = models__normalize(models__strip_paren(s));
  BEN_TRACE_LINE(248);
  if (ben::str_starts_with(base, ben::String("the "))) {
    return ben::ben_slice(base, static_cast<int64_t>(4LL), static_cast<int64_t>(base.size())).trim();
  }
  BEN_TRACE_LINE(250);
  if (ben::str_starts_with(base, ben::String("a "))) {
    return ben::ben_slice(base, static_cast<int64_t>(2LL), static_cast<int64_t>(base.size())).trim();
  }
  BEN_TRACE_LINE(252);
  if (ben::str_starts_with(base, ben::String("an "))) {
    return ben::ben_slice(base, static_cast<int64_t>(3LL), static_cast<int64_t>(base.size())).trim();
  }
  BEN_TRACE_LINE(254);
  return base;
}

ben::String models__match_key(const ben::String& title, const ben::String& author) {
  BEN_TRACE_FN("models__match_key", "src/models.ben", 256);
  BEN_TRACE_LINE(257);
  auto tk = models__title_key(title);
  BEN_TRACE_LINE(258);
  auto ak = models__normalize(author);
  BEN_TRACE_LINE(259);
  if (ak.empty()) {
    return tk;
  }
  BEN_TRACE_LINE(261);
  return (ben::to_str(tk) + ben::String("|") + ben::to_str(ak));
}

ben::String models__to_lower(const ben::String& s) {
  BEN_TRACE_FN("models__to_lower", "src/models.ben", 263);
  BEN_TRACE_LINE(264);
  return string__to_ascii_lower(s);
}

ben::String models__to_upper(const ben::String& s) {
  BEN_TRACE_FN("models__to_upper", "src/models.ben", 266);
  BEN_TRACE_LINE(267);
  auto out = ben::String("");
  BEN_TRACE_LINE(268);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(269);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(270);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) {
      b -= static_cast<int64_t>(32LL);
    }
    out += ben::str_from_byte(b);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(276);
  return out;
}

bool models__is_abbrev(const ben::String& w) {
  BEN_TRACE_FN("models__is_abbrev", "src/models.ben", 278);
  BEN_TRACE_LINE(279);
  auto lw = models__to_lower(w);
  BEN_TRACE_LINE(280);
  return ((((((((((((((((lw == ben::String("mr.")) || (lw == ben::String("mrs."))) || (lw == ben::String("ms."))) || (lw == ben::String("dr."))) || (lw == ben::String("prof."))) || (lw == ben::String("sr."))) || (lw == ben::String("jr."))) || (lw == ben::String("st."))) || (lw == ben::String("vs."))) || (lw == ben::String("etc."))) || (lw == ben::String("e.g."))) || (lw == ben::String("i.e."))) || (lw == ben::String("ch."))) || (lw == ben::String("vol."))) || (lw == ben::String("no."))) || (lw == ben::String("pp.")));
}

ben::Array<ben::String> models__split_sentences(const ben::String& text) {
  BEN_TRACE_FN("models__split_sentences", "src/models.ben", 283);
  BEN_TRACE_LINE(284);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(285);
  auto cleaned = string__replace(text, ben::make_arr_or_tup(ben::String("\r\n"), ben::String("\n")));
  BEN_TRACE_LINE(286);
  auto cur = ben::String("");
  BEN_TRACE_LINE(287);
  auto last_word = ben::String("");
  BEN_TRACE_LINE(288);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(289);
  auto n = __ben_field_or_len(cleaned);
  BEN_TRACE_LINE(290);
  while ((i < n)) {
    auto ch = ben::ben_slice(cleaned, i, (i + static_cast<int64_t>(1LL)));
    cur += ch;
    if ((((ch == ben::String(" ")) || (ch == ben::String("\n"))) || (ch == ben::String("\t")))) {
      last_word = ben::String("");
    } else {
      last_word += ch;
    }
    auto is_end = false;
    if ((((ch == ben::String(".")) || (ch == ben::String("!"))) || (ch == ben::String("?")))) {
      if (((ch == ben::String(".")) && models__is_abbrev(last_word))) {
        is_end = false;
      } else {
        if (((i + static_cast<int64_t>(1LL)) >= n)) {
          is_end = true;
        } else {
          auto nxt = ben::ben_slice(cleaned, (i + static_cast<int64_t>(1LL)), (i + static_cast<int64_t>(2LL)));
          if ((((nxt == ben::String(" ")) || (nxt == ben::String("\n"))) || (nxt == ben::String("\t")))) {
            is_end = true;
          } else {
            if ((((nxt == ben::String("\"")) || (nxt == ben::String("'"))) || (nxt == ben::String(")")))) {
              cur += nxt;
              i += static_cast<int64_t>(1LL);
              if (((i + static_cast<int64_t>(1LL)) >= n)) {
                is_end = true;
              } else {
                auto after_q = ben::ben_slice(cleaned, (i + static_cast<int64_t>(1LL)), (i + static_cast<int64_t>(2LL)));
                if (((after_q == ben::String("\n")) || (after_q == ben::String("\t")))) {
                  is_end = true;
                } else {
                  if ((after_q == ben::String(" "))) {
                    if (((i + static_cast<int64_t>(2LL)) < n)) {
                      auto nb = ben::str_byte_at(cleaned, (i + static_cast<int64_t>(2LL)));
                      if (((nb >= static_cast<int64_t>(97LL)) && (nb <= static_cast<int64_t>(122LL)))) {
                        is_end = false;
                      } else {
                        is_end = true;
                      }
                    } else {
                      is_end = true;
                    }
                  }
                }
              }
            }
          }
        }
      }
    } else {
      if ((((ch == ben::String("\n")) && ((i + static_cast<int64_t>(1LL)) < n)) && (ben::ben_slice(cleaned, (i + static_cast<int64_t>(1LL)), (i + static_cast<int64_t>(2LL))) == ben::String("\n")))) {
        is_end = true;
      }
    }
    if (is_end) {
      auto trimmed = cur.trim();
      if ((!trimmed.empty())) {
        out.push_back(trimmed);
      }
      cur = ben::String("");
      last_word = ben::String("");
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(334);
  auto rem = cur.trim();
  BEN_TRACE_LINE(335);
  if ((!rem.empty())) {
    out.push_back(ben::move(rem));
  }
  BEN_TRACE_LINE(337);
  return out;
}

int64_t models__sync_sentence_at(const ben::Array<SyncSpan>& spans, int64_t track, int64_t sec) {
  BEN_TRACE_FN("models__sync_sentence_at", "src/models.ben", 340);
  BEN_TRACE_LINE(341);
  { auto __ben_iter = spans;
  for (const auto& sp : __ben_iter) {
    if ((((sp.track == track) && (sec >= sp.start_sec)) && (sec <= sp.end_sec))) {
      return sp.sentence;
    }
  } }
  BEN_TRACE_LINE(344);
  if (spans.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(346);
  int64_t best_sent = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(347);
  { auto __ben_iter = spans;
  for (const auto& sp : __ben_iter) {
    if (((sp.track == track) && (sp.start_sec <= sec))) {
      best_sent = sp.sentence;
    }
  } }
  BEN_TRACE_LINE(350);
  return best_sent;
}

SyncSpan models__sync_time_for_sentence(const ben::Array<SyncSpan>& spans, int64_t chapter, int64_t sentence) {
  BEN_TRACE_FN("models__sync_time_for_sentence", "src/models.ben", 352);
  BEN_TRACE_LINE(353);
  { auto __ben_iter = spans;
  for (const auto& sp : __ben_iter) {
    if (((sp.chapter == chapter) && (sp.sentence == sentence))) {
      return sp;
    }
  } }
  BEN_TRACE_LINE(356);
  if ((!spans.empty())) {
    return ben::get_idx<0>(spans);
  }
  BEN_TRACE_LINE(358);
  return SyncSpan{chapter, sentence, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
}

ben::String models__format_time(int64_t secs) {
  BEN_TRACE_FN("models__format_time", "src/models.ben", 360);
  BEN_TRACE_LINE(361);
  auto s = secs;
  BEN_TRACE_LINE(362);
  if ((s < static_cast<int64_t>(0LL))) {
    s = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(364);
  auto hrs = (s / static_cast<int64_t>(3600LL));
  BEN_TRACE_LINE(365);
  auto rem = (s % static_cast<int64_t>(3600LL));
  BEN_TRACE_LINE(366);
  auto mins = (rem / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(367);
  auto sec = (rem % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(368);
  auto ms = ben::to_str(mins);
  BEN_TRACE_LINE(369);
  auto ss = ben::to_str(sec);
  BEN_TRACE_LINE(370);
  if ((sec < static_cast<int64_t>(10LL))) {
    ss = (ben::String("0") + ben::to_str(sec));
  }
  BEN_TRACE_LINE(372);
  if ((hrs > static_cast<int64_t>(0LL))) {
    if ((mins < static_cast<int64_t>(10LL))) {
      ms = (ben::String("0") + ben::to_str(mins));
    }
    return (ben::to_str(hrs) + ben::String(":") + ben::to_str(ms) + ben::String(":") + ben::to_str(ss));
  }
  BEN_TRACE_LINE(376);
  return (ben::to_str(mins) + ben::String(":") + ben::to_str(ss));
}

ben::String models__size_label(int64_t bytes) {
  BEN_TRACE_FN("models__size_label", "src/models.ben", 378);
  BEN_TRACE_LINE(379);
  if ((bytes >= static_cast<int64_t>(1073741824LL))) {
    auto gb = (bytes / static_cast<int64_t>(1073741824LL));
    auto dec = (((bytes % static_cast<int64_t>(1073741824LL)) * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1073741824LL));
    return (ben::to_str(gb) + ben::String(".") + ben::to_str(dec) + ben::String(" GB"));
  }
  BEN_TRACE_LINE(383);
  if ((bytes >= static_cast<int64_t>(1048576LL))) {
    auto mb = (bytes / static_cast<int64_t>(1048576LL));
    return (ben::to_str(mb) + ben::String(" MB"));
  }
  BEN_TRACE_LINE(386);
  if ((bytes >= static_cast<int64_t>(1024LL))) {
    auto kb = (bytes / static_cast<int64_t>(1024LL));
    return (ben::to_str(kb) + ben::String(" KB"));
  }
  BEN_TRACE_LINE(389);
  return (ben::to_str(bytes) + ben::String(" B"));
}

