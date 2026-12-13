#include "ben_common.hpp"

WebApp web__web_app_new() {
  BEN_TRACE_FN("web__web_app_new", "/home/ben/src/benos/benlang/stdlib/web.ben", 26);
  BEN_TRACE_LINE(27);
  return WebApp{{}, {}};
}

int64_t web__web_signal(WebApp& app, const ben::String& init) {
  BEN_TRACE_FN("web__web_signal", "/home/ben/src/benos/benlang/stdlib/web.ben", 31);
  BEN_TRACE_LINE(32);
  auto sid = __ben_field_or_len(app.signals);
  BEN_TRACE_LINE(33);
  app.signals.push_back(WebSignal{sid, init, static_cast<int64_t>(1LL)});
  BEN_TRACE_LINE(34);
  return sid;
}

ben::String web__web_signal_get(const WebApp& app, int64_t sid) {
  BEN_TRACE_FN("web__web_signal_get", "/home/ben/src/benos/benlang/stdlib/web.ben", 36);
  BEN_TRACE_LINE(37);
  if (((sid >= static_cast<int64_t>(0LL)) && (sid < __ben_field_or_len(app.signals)))) {
    return app.signals[sid].value;
  }
  BEN_TRACE_LINE(39);
  return ben::String("");
}

bool web__web_signal_set(WebApp& app, int64_t sid, const ben::String& val) {
  BEN_TRACE_FN("web__web_signal_set", "/home/ben/src/benos/benlang/stdlib/web.ben", 41);
  BEN_TRACE_LINE(42);
  if (((sid < static_cast<int64_t>(0LL)) || (sid >= __ben_field_or_len(app.signals)))) {
    return false;
  }
  BEN_TRACE_LINE(44);
  auto s = app.signals[sid];
  BEN_TRACE_LINE(45);
  if ((s.value == val)) {
    return false;
  }
  BEN_TRACE_LINE(47);
  s.value = val;
  BEN_TRACE_LINE(48);
  s.version += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(49);
  app.signals.set(sid, s);
  BEN_TRACE_LINE(50);
  return true;
}

int64_t web__web_el(WebApp& app, const ben::String& tag, const ben::String& text) {
  BEN_TRACE_FN("web__web_el", "/home/ben/src/benos/benlang/stdlib/web.ben", 52);
  BEN_TRACE_LINE(53);
  auto nid = __ben_field_or_len(app.nodes);
  BEN_TRACE_LINE(54);
  app.nodes.push_back(WebDomNode{nid, tag, {}, text, (-static_cast<int64_t>(1LL)), ben::String(""), {}});
  BEN_TRACE_LINE(55);
  return nid;
}

int64_t web__web_text_bound(WebApp& app, const ben::String& tag, int64_t sid) {
  BEN_TRACE_FN("web__web_text_bound", "/home/ben/src/benos/benlang/stdlib/web.ben", 57);
  BEN_TRACE_LINE(58);
  auto nid = __ben_field_or_len(app.nodes);
  BEN_TRACE_LINE(59);
  app.nodes.push_back(WebDomNode{nid, tag, {}, web__web_signal_get(app, sid), sid, ben::String(""), {}});
  BEN_TRACE_LINE(60);
  return nid;
}

void web__web_attr(WebApp& app, int64_t nid, const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("web__web_attr", "/home/ben/src/benos/benlang/stdlib/web.ben", 62);
  BEN_TRACE_LINE(63);
  if (((nid < static_cast<int64_t>(0LL)) || (nid >= __ben_field_or_len(app.nodes)))) {
    return;
  }
  BEN_TRACE_LINE(65);
  auto n = app.nodes[nid];
  BEN_TRACE_LINE(66);
  n.attrs.push_back((ben::to_str(key) + ben::String("=\"") + ben::to_str(val) + ben::String("\"")));
  BEN_TRACE_LINE(67);
  app.nodes.set(nid, n);
}

void web__web_on_click(WebApp& app, int64_t nid, const ben::String& action) {
  BEN_TRACE_FN("web__web_on_click", "/home/ben/src/benos/benlang/stdlib/web.ben", 69);
  BEN_TRACE_LINE(70);
  if (((nid < static_cast<int64_t>(0LL)) || (nid >= __ben_field_or_len(app.nodes)))) {
    return;
  }
  BEN_TRACE_LINE(72);
  auto n = app.nodes[nid];
  BEN_TRACE_LINE(73);
  n.on_click = action;
  BEN_TRACE_LINE(74);
  app.nodes.set(nid, n);
}

void web__web_append(WebApp& app, int64_t parent, int64_t child) {
  BEN_TRACE_FN("web__web_append", "/home/ben/src/benos/benlang/stdlib/web.ben", 76);
  BEN_TRACE_LINE(77);
  if (((parent < static_cast<int64_t>(0LL)) || (parent >= __ben_field_or_len(app.nodes)))) {
    return;
  }
  BEN_TRACE_LINE(79);
  auto p = app.nodes[parent];
  BEN_TRACE_LINE(80);
  p.children.push_back(child);
  BEN_TRACE_LINE(81);
  app.nodes.set(parent, p);
}

ben::String web__web_html_escape(const ben::String& s) {
  BEN_TRACE_FN("web__web_html_escape", "/home/ben/src/benos/benlang/stdlib/web.ben", 83);
  BEN_TRACE_LINE(84);
  auto r = string__replace(s, ben::make_arr_or_tup(ben::String("&"), ben::String("&amp;")));
  BEN_TRACE_LINE(85);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("<"), ben::String("&lt;")));
  BEN_TRACE_LINE(86);
  r = string__replace(r, ben::make_arr_or_tup(ben::String(">"), ben::String("&gt;")));
  BEN_TRACE_LINE(87);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("\""), ben::String("&quot;")));
  BEN_TRACE_LINE(88);
  return r;
}

ben::String web__render_node_html(const WebApp& app, int64_t nid) {
  BEN_TRACE_FN("web__render_node_html", "/home/ben/src/benos/benlang/stdlib/web.ben", 90);
  BEN_TRACE_LINE(91);
  if (((nid < static_cast<int64_t>(0LL)) || (nid >= __ben_field_or_len(app.nodes)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(93);
  auto n = app.nodes[nid];
  BEN_TRACE_LINE(94);
  auto attr_s = ben::String("");
  BEN_TRACE_LINE(95);
  if ((!n.attrs.empty())) {
    attr_s = (ben::String(" ") + string__join(n.attrs, ben::String(" ")));
  }
  BEN_TRACE_LINE(97);
  if ((n.signal_id >= static_cast<int64_t>(0LL))) {
    attr_s += (ben::String(" data-ben-sig=\"") + ben::to_str(n.signal_id) + ben::String("\""));
  }
  BEN_TRACE_LINE(99);
  if ((!n.on_click.empty())) {
    attr_s += (ben::String(" data-ben-click=\"") + ben::to_str(web__web_html_escape(n.on_click)) + ben::String("\""));
  }
  BEN_TRACE_LINE(101);
  auto txt = n.text;
  BEN_TRACE_LINE(102);
  if ((n.signal_id >= static_cast<int64_t>(0LL))) {
    txt = web__web_signal_get(app, n.signal_id);
  }
  BEN_TRACE_LINE(104);
  auto inner = web__web_html_escape(txt);
  BEN_TRACE_LINE(105);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    inner += web__render_node_html(app, cid);
  } }
  BEN_TRACE_LINE(107);
  return (ben::String("<") + ben::to_str(n.tag) + ben::to_str(attr_s) + ben::String(">") + ben::to_str(inner) + ben::String("</") + ben::to_str(n.tag) + ben::String(">"));
}

ben::String web__web_render_page(const WebApp& app, int64_t root_id, const ben::String& title, const ben::String& wasm_url) {
  BEN_TRACE_FN("web__web_render_page", "/home/ben/src/benos/benlang/stdlib/web.ben", 110);
  BEN_TRACE_LINE(111);
  auto body = web__render_node_html(app, root_id);
  BEN_TRACE_LINE(112);
  auto wasm_boot = ben::String("");
  BEN_TRACE_LINE(113);
  if ((!wasm_url.empty())) {
    wasm_boot = (ben::String("<script type=\"module\">WebAssembly.instantiateStreaming(fetch(") + ben::to_str(json__quote(wasm_url)) + ben::String("),{ben:{dom_set_text:(id,p,n)=>{},log:(v)=>console.log('[ben-wasm]',v)}}).then(r=>r.instance.exports._start&&r.instance.exports._start());</script>"));
  }
  BEN_TRACE_LINE(115);
  return (ben::String("<!doctype html><html><head><meta charset=\"utf-8\"><title>") + ben::to_str(web__web_html_escape(title)) + ben::String("</title></head><body>") + ben::to_str(body) + ben::to_str(wasm_boot) + ben::String("</body></html>"));
}

