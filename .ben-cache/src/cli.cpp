#include "ben_common.hpp"

void cli__print_help() {
  BEN_TRACE_FN("cli__print_help", "src/cli.ben", 15);
  BEN_TRACE_LINE(16);
  ben::print(ben::String("duet library server & desktop reader: scanning, reading, sync, downloads and AI jobs"));
  BEN_TRACE_LINE(17);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(18);
  ben::print(ben::String("Usage: duet_ben [OPTIONS]"));
  BEN_TRACE_LINE(19);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(20);
  ben::print(ben::String("Options:"));
  BEN_TRACE_LINE(21);
  ben::print(ben::String("      --listen <LISTEN>      Address to listen on and run HTTP server [env: DUET_LISTEN=] [default: 127.0.0.1:8484]"));
  BEN_TRACE_LINE(22);
  ben::print(ben::String("      --data-dir <DATA_DIR>  Database, caches, sync maps and generated files [env: DUET_DATA_DIR=] [default: data]"));
  BEN_TRACE_LINE(23);
  ben::print(ben::String("      --web-dir <WEB_DIR>    The built web UI directory [env: DUET_WEB_DIR=] [default: out/web]"));
  BEN_TRACE_LINE(24);
  ben::print(ben::String("      --ui                   Launch BenUI desktop window (default when no --listen is given)"));
  BEN_TRACE_LINE(25);
  ben::print(ben::String("      --screenshot <PATH>    Render a headless BenUI P6 PPM frame and exit"));
  BEN_TRACE_LINE(26);
  ben::print(ben::String("  -h, --help                 Print help"));
  BEN_TRACE_LINE(27);
  ben::print(ben::String("  -V, --version              Print version"));
}

void cli__print_version() {
  BEN_TRACE_FN("cli__print_version", "src/cli.ben", 29);
  BEN_TRACE_LINE(30);
  ben::print(ben::String("duet-server 0.1.0 (duet-ben pure BenLang)"));
}

ben::String cli___default_data_dir() {
  BEN_TRACE_FN("cli___default_data_dir", "src/cli.ben", 32);
  BEN_TRACE_LINE(33);
  auto d = env__get_env_or(ben::String("DUET_DATA_DIR"), ben::String(""));
  BEN_TRACE_LINE(34);
  if ((!d.empty())) {
    return d;
  }
  BEN_TRACE_LINE(36);
  auto xdg = env__get_env_or(ben::String("XDG_DATA_HOME"), ben::String(""));
  BEN_TRACE_LINE(37);
  if ((!xdg.empty())) {
    return (ben::to_str(xdg) + ben::String("/duet-ben"));
  }
  BEN_TRACE_LINE(39);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(40);
  return (ben::to_str(home) + ben::String("/.local/share/duet-ben"));
}

CliOpts cli__parse_cli(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli__parse_cli", "src/cli.ben", 42);
  BEN_TRACE_LINE(43);
  auto listen = env__get_env_or(ben::String("DUET_LISTEN"), ben::String(""));
  BEN_TRACE_LINE(44);
  auto data_dir = cli___default_data_dir();
  BEN_TRACE_LINE(45);
  auto web_dir = env__get_env_or(ben::String("DUET_WEB_DIR"), ben::String("/home/ben/src/duet-ben/out/web"));
  BEN_TRACE_LINE(46);
  auto screenshot_path = ben::String("");
  BEN_TRACE_LINE(47);
  auto self_test_name = ben::String("");
  BEN_TRACE_LINE(48);
  auto force_ui = false;
  BEN_TRACE_LINE(49);
  auto server_requested = (!listen.empty());
  BEN_TRACE_LINE(51);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(52);
  while ((i < __ben_field_or_len(args))) {
    auto a = args[i];
    if (((a == ben::String("--help")) || (a == ben::String("-h")))) {
      return CliOpts{ben::String("help"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
    } else {
      if (((a == ben::String("--version")) || (a == ben::String("-V")))) {
        return CliOpts{ben::String("version"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
      } else {
        if ((a == ben::String("--ui"))) {
          force_ui = true;
        } else {
          if ((a == ben::String("--listen"))) {
            if (((i + static_cast<int64_t>(1LL)) >= __ben_field_or_len(args))) {
              return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String("error: --listen requires a value"), static_cast<int64_t>(2LL)};
            }
            i += static_cast<int64_t>(1LL);
            listen = args[i];
            server_requested = true;
          } else {
            if (ben::str_starts_with(a, ben::String("--listen="))) {
              listen = ben::ben_slice(a, static_cast<int64_t>(9LL), static_cast<int64_t>(a.size()));
              server_requested = true;
            } else {
              if ((a == ben::String("--data-dir"))) {
                if (((i + static_cast<int64_t>(1LL)) >= __ben_field_or_len(args))) {
                  return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String("error: --data-dir requires a value"), static_cast<int64_t>(2LL)};
                }
                i += static_cast<int64_t>(1LL);
                data_dir = args[i];
              } else {
                if (ben::str_starts_with(a, ben::String("--data-dir="))) {
                  data_dir = ben::ben_slice(a, static_cast<int64_t>(11LL), static_cast<int64_t>(a.size()));
                } else {
                  if ((a == ben::String("--web-dir"))) {
                    if (((i + static_cast<int64_t>(1LL)) >= __ben_field_or_len(args))) {
                      return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String("error: --web-dir requires a value"), static_cast<int64_t>(2LL)};
                    }
                    i += static_cast<int64_t>(1LL);
                    web_dir = args[i];
                  } else {
                    if (ben::str_starts_with(a, ben::String("--web-dir="))) {
                      web_dir = ben::ben_slice(a, static_cast<int64_t>(10LL), static_cast<int64_t>(a.size()));
                    } else {
                      if ((a == ben::String("--screenshot"))) {
                        if (((i + static_cast<int64_t>(1LL)) >= __ben_field_or_len(args))) {
                          return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String("error: --screenshot requires a value"), static_cast<int64_t>(2LL)};
                        }
                        i += static_cast<int64_t>(1LL);
                        screenshot_path = args[i];
                      } else {
                        if (ben::str_starts_with(a, ben::String("--screenshot="))) {
                          screenshot_path = ben::ben_slice(a, static_cast<int64_t>(13LL), static_cast<int64_t>(a.size()));
                        } else {
                          if ((a == ben::String("--self-test"))) {
                            if (((i + static_cast<int64_t>(1LL)) >= __ben_field_or_len(args))) {
                              return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String("error: --self-test requires a suite name"), static_cast<int64_t>(2LL)};
                            }
                            i += static_cast<int64_t>(1LL);
                            self_test_name = args[i];
                          } else {
                            if (ben::str_starts_with(a, ben::String("--self-test="))) {
                              self_test_name = ben::ben_slice(a, static_cast<int64_t>(12LL), static_cast<int64_t>(a.size()));
                            } else {
                              if (ben::str_starts_with(a, ben::String("-"))) {
                                return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), (ben::String("error: unexpected argument '") + ben::to_str(a) + ben::String("' found\n\nUsage: duet_ben [OPTIONS]\nFor more information, try '--help'.")), static_cast<int64_t>(2LL)};
                              } else {
                                return CliOpts{ben::String("error"), listen, data_dir, web_dir, ben::String(""), ben::String(""), (ben::String("error: unexpected positional argument '") + ben::to_str(a) + ben::String("'")), static_cast<int64_t>(2LL)};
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
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(103);
  if ((!self_test_name.empty())) {
    return CliOpts{ben::String("self_test"), listen, data_dir, web_dir, ben::String(""), ben::move(self_test_name), ben::String(""), static_cast<int64_t>(0LL)};
  }
  BEN_TRACE_LINE(105);
  if ((!screenshot_path.empty())) {
    return CliOpts{ben::String("screenshot"), listen, data_dir, web_dir, ben::move(screenshot_path), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
  }
  BEN_TRACE_LINE(107);
  if ((server_requested && (!force_ui))) {
    if (listen.empty()) {
      listen = ben::String("127.0.0.1:8484");
    }
    return CliOpts{ben::String("server"), listen, data_dir, web_dir, ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
  }
  BEN_TRACE_LINE(111);
  return CliOpts{ben::String("gui"), ben::move(listen), ben::move(data_dir), ben::move(web_dir), ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
}

