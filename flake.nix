{
  description = "Exercism development environment for C and Rust exercises";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
    rust-overlay = {
      url = "github:oxalica/rust-overlay";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = { self, nixpkgs, flake-utils, rust-overlay }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        overlays = [ (import rust-overlay) ];
        pkgs = import nixpkgs {
          inherit system overlays;
        };

        # Rust toolchain
        rustToolchain = pkgs.rust-bin.stable.latest.default.override {
          extensions = [ "rust-src" "rust-analyzer" "clippy" ];
        };

        # Common build inputs
        commonBuildInputs = with pkgs; [
          # Exercism tool
          exercism
          # Version control
          git

          # Documentation and helpers
          man-pages
        ];

        # C-specific tools
        cTools = with pkgs; [
          # Compiler and build tools
          gcc
          gnumake
          
          # Debugging and analysis
          lldb
          
          # Code formatting and linting
          clang-tools # includes clang-format
          cppcheck
        ] ++ pkgs.lib.optionals pkgs.stdenv.isLinux [
          # Linux-only tools (broken or unavailable on macOS)
          gdb
          valgrind
        ];

        # Rust-specific tools
        rustTools = with pkgs; [
          rustToolchain
          cargo-watch
          cargo-edit
          cargo-outdated
          bacon
        ];

      in
      {
        # Default development shell with both C and Rust tools
        devShells.default = pkgs.mkShell {
          buildInputs = commonBuildInputs ++ cTools ++ rustTools;

          shellHook = ''
            echo "🎯 Exercism Development Environment"
            echo ""
            echo "Available tools:"
            echo "  C: gcc $(gcc --version | head -n1 | cut -d' ' -f4), make, lldb, clang-format"
            echo "  Rust: $(rustc --version), cargo, rust-analyzer, clippy"
            echo ""
            echo "Quick commands:"
            echo "  C projects: cd c/<exercise> && make test"
            echo "  Rust projects: cd rust/<exercise> && cargo test"
            echo ""
          '';

          # Environment variables
          RUST_BACKTRACE = "1";
          RUST_SRC_PATH = "${rustToolchain}/lib/rustlib/src/rust/library";
        };

        # C-only development shell
        devShells.c = pkgs.mkShell {
          buildInputs = commonBuildInputs ++ cTools;

          shellHook = ''
            echo "🔧 C Development Environment"
            echo "  Compiler: gcc $(gcc --version | head -n1 | cut -d' ' -f4)"
            echo "  Make: $(make --version | head -n1)"
            echo "  Debugger: lldb${pkgs.lib.optionalString pkgs.stdenv.isLinux ", gdb, valgrind"}"
            echo ""
            echo "Usage: cd c/<exercise> && make test"
            echo ""
          '';
        };

        # Rust-only development shell
        devShells.rust = pkgs.mkShell {
          buildInputs = commonBuildInputs ++ rustTools;

          shellHook = ''
            echo "🦀 Rust Development Environment"
            echo "  Rust: $(rustc --version)"
            echo "  Cargo: $(cargo --version)"
            echo ""
            echo "Usage: cd rust/<exercise> && cargo test"
            echo ""
          '';

          RUST_BACKTRACE = "1";
          RUST_SRC_PATH = "${rustToolchain}/lib/rustlib/src/rust/library";
        };

        # Formatter for nix files
        formatter = pkgs.nixpkgs-fmt;
      }
    );
}
