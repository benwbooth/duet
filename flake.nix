{
  description = "duet: read and listen to your books in sync";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { self, nixpkgs, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f (import nixpkgs { inherit system; }));
    in
    {
      packages = forAllSystems (
        pkgs:
        let
          cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; };

          # Build in a persistent target directory (/var/tmp/cargo-nix, exposed to the sandbox by
          # the system flake) so rebuilds only recompile what changed, like nixos-update-checker
          # and Kog. Falls back to a throwaway directory when the sandbox doesn't expose it.
          # kache stays out of these builds: CARGO_HOME is the build's own.
          persistentCargo = name: cargoArgs: ''
            runHook preBuild
            workDir=$TMPDIR/cargo-nix
            if [ -w /var/tmp/cargo-nix ]; then
              workDir=/var/tmp/cargo-nix/${name}
            fi
            # The store vendor copy only changes with Cargo.lock; the per-build
            # copy gets new mtimes, which would rebuild every dependency.
            # A fixed path for the vendored crates (a symlink, set under the lock
            # below): cargo fingerprints each dependency by its path, so a new
            # vendor folder in the store (any Cargo.lock change) rebuilt them all.
            sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
            (
              # Writable by everyone: each build may run as a different nixbld
              # user. Kept to this subshell so the outputs get normal modes.
              umask 000
              mkdir -p "$workDir/src" "$workDir/target"
              touch "$workDir"
              # One build at a time in this directory: devloop's builds of the
              # working tree (home-services devloop/nix-dev-build) run these
              # same steps, and two syncs into src/ would mix their files.
              exec {lock}>>"$workDir/.lock"
              flock "$lock"
              ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
              # Nix seeds GCC with the output's hash (-frandom-seed), which
              # differs per commit and in devloop's builds; bindgen reruns on
              # any change to its clang flags, and everything above it with
              # it. A fixed seed keeps builds deterministic and reusable.
              for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
                case ''${!v} in *-frandom-seed=*)
                  export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
                esac
              done
              # Only rewrite files whose content changed (cargo checks mtimes).
              rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
              # mold links several times faster than the default linker.
              # (Not for the web app: wasm has its own linker.)
              case "${cargoArgs}" in *wasm32*) ;; *)
                export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold" ;;
              esac
              # The linker wrapper rejects output paths outside the build dir.
              export NIX_ENFORCE_PURITY=0
              cd "$workDir/src"
              # cxx-qt copies its QML exports with fs::copy, which also
              # chmods the destination: that fails on a file left by another
              # nixbld user. The exports are regenerated every build anyway.
              rm -rf "$workDir/target/cxxqt"
              # Build scripts that copy files out of the read-only store
              # (fs::copy keeps the mode): libsqlite3-sys its bindings,
              # libssh2-sys and lzfse-sys their headers. A copy left by
              # another nixbld user is read-only to this one and the script
              # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
              # holds a file this user can't write goes, fingerprint
              # included: with only out/ removed cargo still thinks the
              # script ran and the crate then fails to find its outputs.
              for d in "$workDir"/target/*/build/*; do
                [ -d "$d/out" ] || continue
                if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                  rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                  continue
                fi
              done
              # fs::copy also chmods its destination, which only the owner
              # may: a writable file another nixbld user left in a build
              # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
              # 2026-11-30). Copy such files over themselves (mode and times
              # kept) so this user owns them; cheaper than rerunning scripts.
              find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
                while IFS= read -r -d "" f; do
                  cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
                done
              # A build script that copies a read-only file out of the store
              # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
              # run can't copy over it: make such files writable first.
              find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
                -exec chmod a+rwX {} + 2>/dev/null || true
              # The dev profile for incremental builds, but optimized as for
              # everyday use (it's the installed app): -O3, no debug info, no
              # debug assertions or overflow checks, whatever Cargo.toml's
              # dev profile says (it's for quick test builds).
              CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
              CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
              CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
                cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
              find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
            )
            ln -sfn "$workDir/target" target
            runHook postBuild
          '';
        in
        rec {
          # The Leptos UI, compiled to WebAssembly.
          # wasm-bindgen-cli at the version Cargo.lock's wasm-bindgen is (they must
          # match; the system's nixpkgs has an older one).
          wasmBindgenCli = pkgs.buildWasmBindgenCli rec {
            src = pkgs.fetchCrate { pname = "wasm-bindgen-cli"; version = "0.2.129"; hash = "sha256-pcecKQd7E8Opw6bkFoE569epUi7gh5qpQF1e5PJY6V8="; };
            cargoDeps = pkgs.rustPlatform.fetchCargoVendor { inherit src; inherit (src) pname version; hash = "sha256-vmUrWVU7kPJJxO5qIVeAkwQyWDELO1Z4Z5gitz2kco8="; };
          };
          web = pkgs.rustPlatform.buildRustPackage {
            pname = "duet-web";
            version = "0.1.0";
            src = pkgs.lib.cleanSource ./.;
            inherit cargoDeps;
            nativeBuildInputs = [ wasmBindgenCli pkgs.lld pkgs.rsync pkgs.flock ];
            buildPhase = persistentCargo "duet-web"
              "--profile wasm-release --target wasm32-unknown-unknown -p duet-web";
            installPhase = ''
              runHook preInstall
              mkdir -p $out
              wasm-bindgen --target web --no-typescript --out-dir $out \
                target/wasm32-unknown-unknown/wasm-release/duet_web.wasm
              cp crates/web/static/* $out/
              runHook postInstall
            '';
            doCheck = false;
          };

          default = pkgs.rustPlatform.buildRustPackage {
            pname = "duet";
            version = "0.1.0";
            src = pkgs.lib.cleanSource ./.;
            inherit cargoDeps;
            nativeBuildInputs = [ pkgs.mold pkgs.flock pkgs.rsync pkgs.makeWrapper ];
            CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_RUSTFLAGS = "-C link-arg=-fuse-ld=mold";
            buildPhase = persistentCargo "duet" "--profile dev -p duet-server";
            installPhase = ''
              runHook preInstall
              install -Dm755 target/debug/duet $out/bin/duet
              mkdir -p $out/share/duet
              ln -s ${web} $out/share/duet/web
              cp -r workers $out/share/duet/workers
              # Calibre converts MOBI/AZW3/FB2/DOCX; ffmpeg encodes generated audio; poppler renders
              # PDF pages; libarchive's bsdtar opens CBR/CB7/CBT comics.
              wrapProgram $out/bin/duet \
                --set-default DUET_WEB_DIR $out/share/duet/web \
                --prefix PATH : ${pkgs.lib.makeBinPath [ pkgs.calibre pkgs.ffmpeg pkgs.poppler-utils pkgs.libarchive pkgs.yt-dlp ]}
              runHook postInstall
            '';
            doCheck = false;
          };
        }
      );

      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [ rustc cargo clippy rustfmt rust-analyzer wasm-bindgen-cli lld ffmpeg watchexec poppler-utils libarchive calibre yt-dlp ];
        };
      });
    };
}
