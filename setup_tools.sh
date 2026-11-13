#!/usr/bin/env bash
# Install Rust, a JDK, Go and GHC inside this repo (.tools/), nothing global.
# C, C++ and Swift use the compilers from the Apple Command Line Tools.
# To remove everything: rm -rf .tools .build
# Usage: ./setup_tools.sh

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
tools="$root/.tools"
mkdir -p "$tools"

if [[ "$(uname -s)-$(uname -m)" != "Darwin-arm64" ]]; then
    echo "Error: this script only knows the downloads for Apple Silicon Macs" >&2
    exit 1
fi

# Rust
if [[ -x "$tools/cargo/bin/rustc" ]]; then
    echo "Rust already installed, skipping."
else
    echo "Installing Rust into .tools/ ..."
    curl -fsSL -o "$tools/rustup-init" \
        "https://static.rust-lang.org/rustup/dist/aarch64-apple-darwin/rustup-init"
    chmod +x "$tools/rustup-init"
    RUSTUP_HOME="$tools/rustup" CARGO_HOME="$tools/cargo" \
        "$tools/rustup-init" -y --no-modify-path --profile minimal
    rm "$tools/rustup-init"
fi

# Java
if [[ -x "$tools/jdk/Contents/Home/bin/javac" ]]; then
    echo "JDK already installed, skipping."
else
    echo "Installing JDK into .tools/ ..."
    curl -fsSL -o "$tools/jdk.tar.gz" \
        "https://api.adoptium.net/v3/binary/latest/21/ga/mac/aarch64/jdk/hotspot/normal/eclipse"
    mkdir -p "$tools/jdk"
    tar -xzf "$tools/jdk.tar.gz" -C "$tools/jdk" --strip-components=1
    rm "$tools/jdk.tar.gz"
fi

# Go
go_version=1.27.3
go_sha256=dd3908cf20959d798c1e06ebe5b72213f0505ce01373b40ce3110975a6cd99c2
if [[ -x "$tools/go/bin/go" ]]; then
    echo "Go already installed, skipping."
else
    echo "Installing Go into .tools/ ..."
    curl -fsSL -o "$tools/go.tar.gz" "https://go.dev/dl/go$go_version.darwin-arm64.tar.gz"
    echo "$go_sha256  $tools/go.tar.gz" | shasum -a 256 -c -
    tar -xzf "$tools/go.tar.gz" -C "$tools"
    rm "$tools/go.tar.gz"
fi

# Haskell: ghcup keeps everything under its base prefix, and only GHC is installed
ghcup_version=0.2.7.0
ghcup_sha256=db523f6d3ceba5a2e390f2f1cfe4c58ce216756dc8c3fd187df303b39e46b2c3
export GHCUP_INSTALL_BASE_PREFIX="$tools/ghcup"
if [[ -x "$tools/ghcup/.ghcup/bin/ghc" ]]; then
    echo "GHC already installed, skipping."
else
    echo "Installing GHC into .tools/ ..."
    mkdir -p "$tools/ghcup"
    curl -fsSL -o "$tools/ghcup/ghcup" \
        "https://downloads.haskell.org/~ghcup/$ghcup_version/aarch64-apple-darwin-ghcup-$ghcup_version"
    echo "$ghcup_sha256  $tools/ghcup/ghcup" | shasum -a 256 -c -
    chmod +x "$tools/ghcup/ghcup"
    "$tools/ghcup/ghcup" install ghc recommended --set
fi

echo "Done."
