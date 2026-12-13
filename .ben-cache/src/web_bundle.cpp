#include "ben_common.hpp"

ben::String web_bundle__generate_css() {
  BEN_TRACE_FN("web_bundle__generate_css", "src/web_bundle.ben", 6);
  BEN_TRACE_LINE(7);
  return ben::String(":root{--bg:#15120f;--bg2:#1b1713;--surface:#211c17;--surface2:#2c2620;--text:#efe6da;--muted:#a5978a;--line:#362e26;--accent:#e3a26a;--accent-soft:#3a2a1d;--good:#7cc497;}*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--text);font:15px/1.5 system-ui,sans-serif;display:flex;min-height:100vh}.app{display:flex;width:100%}.tabs{width:216px;background:var(--bg2);border-right:1px solid var(--line);padding:1.2rem .9rem;display:flex;flex-direction:column;gap:.3rem}.brand{font:600 1.4rem Georgia,serif;margin:0 0 1.2rem .5rem}.tabs button{background:none;border:0;color:var(--muted);text-align:left;padding:.55rem .8rem;border-radius:10px;cursor:pointer;font:inherit}.tabs button.active,.tabs button:hover{background:var(--surface);color:var(--text)}main{flex:1;padding:2rem;max-width:1180px}.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(175px,1fr));gap:1.4rem}.card{background:var(--surface);border:1px solid var(--line);border-radius:14px;padding:.95rem;margin-bottom:.9rem}.cover{aspect-ratio:2/3;border-radius:8px;display:flex;align-items:center;justify-content:center;padding:.8rem;text-align:center;font:600 1rem Georgia,serif;margin-bottom:.6rem;background:linear-gradient(155deg,#5a3d2b,#2a1d15);cursor:pointer}.pill{display:inline-block;font-size:.72rem;padding:.15rem .5rem;border-radius:99px;background:var(--accent-soft);color:var(--accent);margin-right:.25rem}.pill.sync{color:var(--good);background:#1f3327}input,button.pri{border-radius:10px;border:1px solid var(--line);background:var(--surface);color:var(--text);padding:.5rem .9rem}button.pri{background:var(--accent);color:#1d140d;border-color:transparent;font-weight:600;cursor:pointer}.sent{padding:.45rem .65rem;border-radius:8px;cursor:pointer}.sent.now{background:#4d3c14}");
}

ben::String web_bundle__generate_index_html() {
  BEN_TRACE_FN("web_bundle__generate_index_html", "src/web_bundle.ben", 9);
  BEN_TRACE_LINE(10);
  auto app = web__web_app_new();
  BEN_TRACE_LINE(11);
  auto root = web__web_el(app, ben::String("div"), ben::String(""));
  BEN_TRACE_LINE(12);
  web__web_attr(app, root, ben::String("class"), ben::String("app"));
  BEN_TRACE_LINE(14);
  auto nav = web__web_el(app, ben::String("nav"), ben::String(""));
  BEN_TRACE_LINE(15);
  web__web_attr(app, nav, ben::String("class"), ben::String("tabs"));
  BEN_TRACE_LINE(16);
  auto brand = web__web_el(app, ben::String("div"), ben::String("duet"));
  BEN_TRACE_LINE(17);
  web__web_attr(app, brand, ben::String("class"), ben::String("brand"));
  BEN_TRACE_LINE(18);
  web__web_append(app, nav, brand);
  BEN_TRACE_LINE(20);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("Library"), ben::String("Reader"), ben::String("Discover"), ben::String("Podcasts"), ben::String("Briefing"), ben::String("Jobs"), ben::String("Settings"));
  for (const auto& tab : __ben_iter) {
    auto btn = web__web_el(app, ben::String("button"), tab);
    auto tkey = models__to_lower(tab);
    web__web_attr(app, btn, ben::String("data-tab"), tkey);
    web__web_on_click(app, btn, (ben::String("tab:") + ben::to_str(tkey)));
    web__web_append(app, nav, btn);
  } }
  BEN_TRACE_LINE(27);
  auto main_el = web__web_el(app, ben::String("main"), ben::String(""));
  BEN_TRACE_LINE(28);
  web__web_attr(app, main_el, ben::String("id"), ben::String("duet-main"));
  BEN_TRACE_LINE(29);
  auto hdr = web__web_el(app, ben::String("h1"), ben::String("Library"));
  BEN_TRACE_LINE(30);
  web__web_attr(app, hdr, ben::String("id"), ben::String("duet-heading"));
  BEN_TRACE_LINE(31);
  web__web_append(app, main_el, hdr);
  BEN_TRACE_LINE(32);
  auto sub = web__web_el(app, ben::String("p"), ben::String("Loading your ebooks and audiobooks..."));
  BEN_TRACE_LINE(33);
  web__web_attr(app, sub, ben::String("id"), ben::String("duet-status"));
  BEN_TRACE_LINE(34);
  web__web_append(app, main_el, sub);
  BEN_TRACE_LINE(35);
  auto grid = web__web_el(app, ben::String("div"), ben::String(""));
  BEN_TRACE_LINE(36);
  web__web_attr(app, grid, ben::String("class"), ben::String("grid"));
  BEN_TRACE_LINE(37);
  web__web_attr(app, grid, ben::String("id"), ben::String("duet-grid"));
  BEN_TRACE_LINE(38);
  web__web_append(app, main_el, grid);
  BEN_TRACE_LINE(40);
  web__web_append(app, root, nav);
  BEN_TRACE_LINE(41);
  web__web_append(app, root, main_el);
  BEN_TRACE_LINE(43);
  auto raw = web__web_render_page(app, root, ben::String("duet"), ben::String(""));
  BEN_TRACE_LINE(44);
  auto head_inject = ben::String("<link rel=\"stylesheet\" href=\"/styles.css\">");
  BEN_TRACE_LINE(45);
  auto js = ben::String("<script>const H=document.getElementById('duet-heading'),S=document.getElementById('duet-status'),G=document.getElementById('duet-grid');let curWork=1;function esc(s){return String(s||'').replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]));}function openReader(id){curWork=id;G.className='';H.textContent='Reader';fetch('/api/works/'+id+'/chapters/0').then(r=>r.json()).then(c=>{S.textContent=c.title+' — '+c.chapter_title;G.innerHTML='<div class=\"card\">'+c.sentences.map(s=>'<div class=\"sent'+(s.index===0?' now':'')+'\">['+(s.index+1)+'] '+esc(s.text)+'</div>').join('')+'</div>';});}function showTab(t){document.querySelectorAll('.tabs button').forEach(b=>b.classList.toggle('active',b.dataset.tab===t));if(t==='library'){G.className='grid';H.textContent='Library';fetch('/api/library').then(r=>r.json()).then(w=>{S.textContent=w.length+' books';G.innerHTML=w.map(b=>'<div class=\"card\"><div class=\"cover\" onclick=\"openReader('+b.id+')\">'+esc(b.title)+'</div><strong>'+esc(b.title)+'</strong><div style=\"color:var(--muted);font-size:.85rem\">'+esc(b.author)+'</div><div style=\"margin-top:.4rem\">'+(b.has_ebook?'<span class=\"pill\">Ebook</span>':'')+(b.has_audiobook?'<span class=\"pill\">Audiobook</span>':'')+(b.has_sync?'<span class=\"pill sync\">Synced</span>':'')+'</div></div>').join('');});}else if(t==='reader'){openReader(curWork);}else if(t==='discover'){G.className='';H.textContent='Discover';fetch('/api/discover').then(r=>r.json()).then(h=>{S.textContent=h.length+' editions available';G.innerHTML=h.map(x=>'<div class=\"card\"><strong>'+esc(x.title)+'</strong> — '+esc(x.author)+' <span class=\"pill\">'+esc(x.source)+'</span></div>').join('');});}else if(t==='podcasts'){G.className='';H.textContent='Podcasts';fetch('/api/episodes').then(r=>r.json()).then(e=>{S.textContent=e.length+' episodes';G.innerHTML=e.map(x=>'<div class=\"card\"><strong>'+esc(x.title)+'</strong><div style=\"color:var(--muted)\">'+esc(x.show_title)+' · '+esc(x.summary)+'</div></div>').join('');});}else if(t==='briefing'){G.className='';H.textContent='Daily Briefing';fetch('/api/briefing').then(r=>r.json()).then(b=>{S.textContent=b.length+' segments';G.innerHTML=b.map(x=>'<div class=\"card\"><span class=\"pill\">'+esc(x.topic)+'</span><strong>'+esc(x.headline)+'</strong><div style=\"color:var(--muted)\">'+esc(x.source)+' · '+esc(x.speaker)+'</div></div>').join('');});}else if(t==='jobs'){G.className='';H.textContent='Jobs & Downloads';Promise.all([fetch('/api/jobs').then(r=>r.json()),fetch('/api/downloads').then(r=>r.json())]).then(([j,d])=>{S.textContent=j.length+' jobs, '+d.length+' downloads';G.innerHTML=j.map(x=>'<div class=\"card\"><strong>'+esc(x.kind)+' · '+esc(x.title)+'</strong> — '+esc(x.status)+' ('+x.progress_pct+'%)</div>').join('')+d.map(x=>'<div class=\"card\"><strong>'+esc(x.name)+'</strong> — '+esc(x.state)+'</div>').join('');});}else if(t==='settings'){G.className='';H.textContent='Settings';fetch('/api/settings').then(r=>r.json()).then(cfg=>{S.textContent='Saved in SQLite';G.innerHTML='<div class=\"card\"><div><strong>Theme:</strong> '+esc(cfg.reader_theme)+'</div><div><strong>Model:</strong> '+esc(cfg.chat_model)+'</div><div><strong>Folders:</strong> '+esc(cfg.library_dirs_raw)+'</div></div>';});}}document.querySelectorAll('.tabs button').forEach(b=>b.addEventListener('click',()=>showTab(b.dataset.tab)));showTab('library');</script>");
  BEN_TRACE_LINE(46);
  auto out = string__replace(raw, ben::make_arr_or_tup(ben::String("</head>"), (ben::to_str(head_inject) + ben::String("</head>"))));
  BEN_TRACE_LINE(47);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("</body>"), (ben::to_str(js) + ben::String("</body>"))));
  BEN_TRACE_LINE(48);
  return out;
}

void web_bundle__ensure_bundle(const ben::String& web_dir) {
  BEN_TRACE_FN("web_bundle__ensure_bundle", "src/web_bundle.ben", 50);
  BEN_TRACE_LINE(51);
  (void)(fs__mkdir_p(web_dir));
  BEN_TRACE_LINE(52);
  auto idx_p = (ben::to_str(web_dir) + ben::String("/index.html"));
  BEN_TRACE_LINE(53);
  auto css_p = (ben::to_str(web_dir) + ben::String("/styles.css"));
  BEN_TRACE_LINE(54);
  (void)(fs__write_text(idx_p, web_bundle__generate_index_html()));
  BEN_TRACE_LINE(55);
  (void)(fs__write_text(css_p, web_bundle__generate_css()));
}

