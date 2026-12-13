#include "ben_common.hpp"

int64_t client___libc(const ben::String& sym) {
  BEN_TRACE_FN("client___libc", "src/client.ben", 16);
  BEN_TRACE_LINE(17);
  auto h = ben::ffi_dlopen(ben::String(""));
  return ben::ffi_dlsym(h, sym);
}

int64_t client___i32_sext(int64_t v) {
  BEN_TRACE_FN("client___i32_sext", "src/client.ben", 21);
  BEN_TRACE_LINE(22);
  auto u = (v & static_cast<int64_t>(4294967295LL));
  BEN_TRACE_LINE(23);
  if ((u >= static_cast<int64_t>(2147483648LL))) {
    return (u - static_cast<int64_t>(4294967296LL));
  }
  BEN_TRACE_LINE(25);
  return u;
}

ben::Result<int64_t, IoError> client__tcp_connect(const ben::String& host, int64_t port) {
  BEN_TRACE_FN("client__tcp_connect", "src/client.ben", 27);
  BEN_TRACE_LINE(28);
  auto fn_socket = client___libc(ben::String("socket"));
  auto fn_inet_pton = client___libc(ben::String("inet_pton"));
  auto fn_connect = client___libc(ben::String("connect"));
  auto fn_close = client___libc(ben::String("close"));
  auto fd = client___i32_sext(ben::ffi_call3(fn_socket, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL)));
  if ((fd < static_cast<int64_t>(0LL))) {
    return __ben_try_err(ben::String("socket() failed"));
  }
  auto addr = ben::ffi_alloc(static_cast<int64_t>(16LL));
  ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(2LL), ((port >> static_cast<int64_t>(8LL)) & static_cast<int64_t>(255LL)));
  ben::ffi_write_u8(addr, static_cast<int64_t>(3LL), (port & static_cast<int64_t>(255LL)));
  auto hptr = ben::ffi_cstr(host);
  (void)(ben::ffi_call3(fn_inet_pton, static_cast<int64_t>(2LL), hptr, (addr + static_cast<int64_t>(4LL))));
  auto cr = client___i32_sext(ben::ffi_call3(fn_connect, fd, addr, static_cast<int64_t>(16LL)));
  ben::ffi_free(addr);
  if ((cr < static_cast<int64_t>(0LL))) {
    (void)(ben::ffi_call1(fn_close, fd));
    return __ben_try_err(ben::String("connect() failed"));
  }
  return fd;
}

bool client___fd_write_all(int64_t fd, const ben::String& data) {
  BEN_TRACE_FN("client___fd_write_all", "src/client.ben", 51);
  BEN_TRACE_LINE(52);
  auto fn_write = client___libc(ben::String("write"));
  auto n = __ben_field_or_len(data);
  if ((n == static_cast<int64_t>(0LL))) {
    return true;
  }
  auto buf = ben::ffi_alloc(n);
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < n)) {
    ben::ffi_write_u8(buf, i, ben::str_byte_at(data, i));
    i += static_cast<int64_t>(1LL);
  }
  int64_t sent = static_cast<int64_t>(0LL);
  while ((sent < n)) {
    auto w = ben::ffi_call3(fn_write, fd, (buf + sent), (n - sent));
    if ((w <= static_cast<int64_t>(0LL))) {
      ben::ffi_free(buf);
      return false;
    }
    sent += w;
  }
  ben::ffi_free(buf);
  return true;
}

ben::String client___fd_read_all(int64_t fd) {
  BEN_TRACE_FN("client___fd_read_all", "src/client.ben", 72);
  BEN_TRACE_LINE(73);
  auto fn_read = client___libc(ben::String("read"));
  auto buf = ben::ffi_alloc(static_cast<int64_t>(65536LL));
  auto out = ben::String("");
  int64_t total = static_cast<int64_t>(0LL);
  while ((total < static_cast<int64_t>(1048576LL))) {
    auto n = ben::ffi_call3(fn_read, fd, buf, static_cast<int64_t>(65536LL));
    if ((n <= static_cast<int64_t>(0LL))) {
      break;
    }
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      out += ben::str_from_byte(ben::ffi_read_u8(buf, i));
      i += static_cast<int64_t>(1LL);
    }
    total += n;
  }
  ben::ffi_free(buf);
  return out;
}

void client___fd_close(int64_t fd) {
  BEN_TRACE_FN("client___fd_close", "src/client.ben", 90);
  BEN_TRACE_LINE(91);
  if ((fd >= static_cast<int64_t>(0LL))) {
    {
      auto fn_close = client___libc(ben::String("close"));
      (void)(ben::ffi_call1(fn_close, fd));
    }
  }
}

HttpClientResp client__http_request(const ben::String& host, int64_t port, const ben::String& method, const ben::String& path, const ben::String& body) {
  BEN_TRACE_FN("client__http_request", "src/client.ben", 96);
  BEN_TRACE_LINE(97);
  auto cres = client__tcp_connect(host, port);
  BEN_TRACE_LINE(98);
  if ((!static_cast<bool>(cres))) {
    return HttpClientResp{false, static_cast<int64_t>(0LL), ben::String(""), ben::String("offline: connect failed")};
  }
  BEN_TRACE_LINE(100);
  auto fd = cres.unwrap();
  BEN_TRACE_LINE(101);
  auto req = (ben::to_str(method) + ben::String(" ") + ben::to_str(path) + ben::String(" HTTP/1.1\r\nHost: ") + ben::to_str(host) + ben::String(":") + ben::to_str(port) + ben::String("\r\nConnection: close\r\n"));
  BEN_TRACE_LINE(102);
  if ((!body.empty())) {
    req += (ben::String("Content-Type: application/json\r\nContent-Length: ") + ben::to_str(__ben_field_or_len(body)) + ben::String("\r\n"));
  }
  BEN_TRACE_LINE(104);
  req += (ben::String("\r\n") + ben::to_str(body));
  BEN_TRACE_LINE(105);
  auto wrote = client___fd_write_all(fd, req);
  BEN_TRACE_LINE(106);
  if ((!wrote)) {
    client___fd_close(fd);
    return HttpClientResp{false, static_cast<int64_t>(0LL), ben::String(""), ben::String("write failed")};
  }
  BEN_TRACE_LINE(109);
  auto raw = client___fd_read_all(fd);
  BEN_TRACE_LINE(110);
  client___fd_close(fd);
  BEN_TRACE_LINE(111);
  if (raw.empty()) {
    return HttpClientResp{false, static_cast<int64_t>(0LL), ben::String(""), ben::String("empty response")};
  }
  BEN_TRACE_LINE(113);
  auto sep = string__index_of(raw, ben::String("\r\n\r\n"));
  BEN_TRACE_LINE(114);
  auto head = raw;
  BEN_TRACE_LINE(115);
  auto rbody = ben::String("");
  BEN_TRACE_LINE(116);
  if ((sep >= static_cast<int64_t>(0LL))) {
    head = ben::ben_slice(raw, static_cast<int64_t>(0LL), sep);
    rbody = ben::ben_slice(raw, (sep + static_cast<int64_t>(4LL)), static_cast<int64_t>(raw.size()));
  }
  BEN_TRACE_LINE(119);
  auto lines = ben::str_split(head, ben::String("\r\n"));
  BEN_TRACE_LINE(120);
  int64_t status = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(121);
  if ((!lines.empty())) {
    auto words = ben::str_split(ben::get_idx<0>(lines), ben::String(" "));
    if ((__ben_field_or_len(words) >= static_cast<int64_t>(2LL))) {
      status = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(words))), static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(125);
  return HttpClientResp{((status >= static_cast<int64_t>(200LL)) && (status < static_cast<int64_t>(400LL))), status, ben::move(rbody), ben::String("")};
}

HttpClientResp client__fetch_version(const ben::String& host, int64_t port) {
  BEN_TRACE_FN("client__fetch_version", "src/client.ben", 127);
  BEN_TRACE_LINE(128);
  return client__http_request(host, port, ben::String("GET"), ben::String("/api/version"), ben::String(""));
}

HttpClientResp client__fetch_library(const ben::String& host, int64_t port) {
  BEN_TRACE_FN("client__fetch_library", "src/client.ben", 130);
  BEN_TRACE_LINE(131);
  return client__http_request(host, port, ben::String("GET"), ben::String("/api/library"), ben::String(""));
}

HttpClientResp client__fetch_work(const ben::String& host, int64_t port, int64_t work_id) {
  BEN_TRACE_FN("client__fetch_work", "src/client.ben", 133);
  BEN_TRACE_LINE(134);
  return client__http_request(host, port, ben::String("GET"), (ben::String("/api/works/") + ben::to_str(work_id)), ben::String(""));
}

HttpClientResp client__save_remote_position(const ben::String& host, int64_t port, int64_t work_id, const Position& pos) {
  BEN_TRACE_FN("client__save_remote_position", "src/client.ben", 136);
  BEN_TRACE_LINE(137);
  auto payload = json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("chapter"), pos.chapter), json__kv_int(ben::String("sentence"), pos.sentence), json__kv_int(ben::String("track"), pos.track), json__kv_int(ben::String("seconds"), pos.seconds), json__kv_int(ben::String("fraction_pct"), pos.fraction_pct)));
  BEN_TRACE_LINE(144);
  return client__http_request(host, port, ben::String("PUT"), (ben::String("/api/works/") + ben::to_str(work_id) + ben::String("/position")), payload);
}

HttpClientResp client__search_discover(const ben::String& host, int64_t port, const ben::String& query) {
  BEN_TRACE_FN("client__search_discover", "src/client.ben", 146);
  BEN_TRACE_LINE(147);
  auto qt = query.trim();
  BEN_TRACE_LINE(148);
  auto q = string__replace(qt, ben::make_arr_or_tup(ben::String(" "), ben::String("%20")));
  BEN_TRACE_LINE(149);
  return client__http_request(host, port, ben::String("GET"), (ben::String("/api/discover?q=") + ben::to_str(q)), ben::String(""));
}

bool client__keep_book_manifest(const ben::String& cache_dir, int64_t work_id, const ben::String& title, const ben::String& author) {
  BEN_TRACE_FN("client__keep_book_manifest", "src/client.ben", 152);
  BEN_TRACE_LINE(153);
  (void)(fs__mkdir_p((ben::to_str(cache_dir) + ben::String("/kept"))));
  BEN_TRACE_LINE(154);
  auto p = (ben::to_str(cache_dir) + ben::String("/kept/") + ben::to_str(work_id) + ben::String(".json"));
  BEN_TRACE_LINE(155);
  auto body = json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), work_id), json__kv(ben::String("title"), title), json__kv(ben::String("author"), author), json__kv_bool(ben::String("kept"), true)));
  BEN_TRACE_LINE(161);
  auto res = fs__write_text(p, body);
  BEN_TRACE_LINE(162);
  return static_cast<bool>(res);
}

bool client__is_book_kept(const ben::String& cache_dir, int64_t work_id) {
  BEN_TRACE_FN("client__is_book_kept", "src/client.ben", 164);
  BEN_TRACE_LINE(165);
  return fs__path_exists((ben::to_str(cache_dir) + ben::String("/kept/") + ben::to_str(work_id) + ben::String(".json")));
}

