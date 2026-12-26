#!/bin/sh
# Install or uninstall prebuilt win10style releases.
#
# Install (latest release):
#   curl -fsSL https://raw.githubusercontent.com/butter-fly04/win10style/main/install.sh | sh
#
# Uninstall:
#   curl -fsSL https://raw.githubusercontent.com/butter-fly04/win10style/main/install.sh | sh -s -- --uninstall
set -eu

REPO="butter-fly04/win10style"
TAG="${WIN10STYLE_VERSION:-latest}"

say() { printf 'win10style: %s\n' "$*"; }
warn() { printf 'win10style: warning: %s\n' "$*" >&2; }
die() { printf 'win10style: error: %s\n' "$*" >&2; exit 1; }

usage() {
    cat <<'EOF'
Usage: install.sh [--uninstall]

Installs the matching prebuilt win10style archive from GitHub Releases.
Set WIN10STYLE_VERSION=vX.Y.Z to install a specific release instead of latest.
EOF
}

MODE=install
case "${1:-}" in
    "") ;;
    --uninstall) MODE=uninstall ;;
    -h|--help) usage; exit 0 ;;
    *) usage >&2; exit 2 ;;
esac
[ "$#" -le 1 ] || { usage >&2; exit 2; }

run_root() {
    if [ "$(id -u)" -eq 0 ]; then
        "$@"
    elif command -v sudo >/dev/null 2>&1; then
        sudo "$@"
    elif command -v pkexec >/dev/null 2>&1; then
        if [ -z "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ]; then
            die "sudo is not installed and pkexec needs a graphical session; install sudo or run as root"
        fi
        pkexec "$@"
    else
        die "administrator rights are required; install sudo or pkexec and try again"
    fi
}

uninstall_files() {
    run_root sh -c '
        rm -f /usr/lib/qt6/plugins/styles/windows10.so \
              /usr/lib64/qt6/plugins/styles/windows10.so \
              /usr/lib/*/qt6/plugins/styles/windows10.so \
              /usr/bin/win10style-settings \
              /usr/share/applications/win10style-settings.desktop \
              /usr/share/color-schemes/Windows10.colors \
              /usr/share/color-schemes/Windows10Dark.colors
    '
    say "Removed win10style system files."
    say "Your settings in ~/.config/win10style/win10style.conf were kept."
    say "Restart applications or log out and back in."
}

if [ "$MODE" = uninstall ]; then
    uninstall_files
    exit 0
fi

case "$(uname -m)" in
    x86_64|amd64) ;;
    *) die "prebuilt packages are only available for x86_64 (this machine is $(uname -m)); build from source instead: https://github.com/$REPO#build-from-source" ;;
esac

detect_target() {
    [ -r /etc/os-release ] || die "/etc/os-release not found; cannot detect distribution"
    # shellcheck disable=SC1091
    . /etc/os-release
    id="${ID:-}"
    ver="${VERSION_ID:-}"
    case "$id" in
        fedora)
            if [ "$ver" = "44" ]; then printf '%s' fedora44; return 0; fi
            ;;
        debian)
            if [ "$ver" = "13" ]; then printf '%s' debian13; return 0; fi
            ;;
        ubuntu)
            if [ "$ver" = "26.04" ]; then printf '%s' ubuntu2604; return 0; fi
            ;;
        arch)
            printf '%s' arch
            return 0
            ;;
        opensuse-tumbleweed)
            printf '%s' opensuse-tumbleweed
            return 0
            ;;
    esac
    die "unsupported distribution: ${PRETTY_NAME:-${id:-unknown} ${ver}}. Prebuilt binaries exist for Fedora 44, Debian 13, Ubuntu 26.04, Arch Linux and openSUSE Tumbleweed; build from source: https://github.com/$REPO#build-from-source"
}

detect_qt_minor() {
    v=""
    for cmd in qmake6 qmake-qt6; do
        if command -v "$cmd" >/dev/null 2>&1; then
            v=$("$cmd" -query QT_VERSION 2>/dev/null || true)
            case "$v" in
                6.*) break ;;
                *) v="" ;;
            esac
        fi
    done
    if [ -z "$v" ]; then
        for cmd in qtpaths6 qtpaths; do
            if command -v "$cmd" >/dev/null 2>&1; then
                v=$("$cmd" --qt-version 2>/dev/null || true)
                case "$v" in
                    6.*) break ;;
                    *) v="" ;;
                esac
            fi
        done
    fi
    if [ -z "$v" ]; then
        if command -v rpm >/dev/null 2>&1; then
            for pkg in qt6-qtbase libQt6Core6; do
                v=$(rpm -q --qf '%{VERSION}' "$pkg" 2>/dev/null || true)
                case "$v" in
                    6.*) break ;;
                    *) v="" ;;
                esac
            done
        elif command -v dpkg-query >/dev/null 2>&1; then
            for pkg in libqt6core6t64 libqt6core6 libqt6core6a; do
                v=$(dpkg-query -W -f='${Version}' "$pkg" 2>/dev/null || true)
                case "$v" in
                    *:*) v=${v#*:} ;;
                esac
                case "$v" in
                    6.*) break ;;
                    *) v="" ;;
                esac
            done
        elif command -v pacman >/dev/null 2>&1; then
            v=$(pacman -Q qt6-base 2>/dev/null | awk '{print $2}' || true)
            case "$v" in
                6.*) ;;
                *) v="" ;;
            esac
        fi
    fi
    minor=$(printf '%s\n' "$v" | sed -n 's/^\(6\.[0-9][0-9]*\).*$/\1/p' | head -n 1)
    printf '%s' "${minor:-}"
}

download() {
    dest="$1"
    url="$2"
    if command -v curl >/dev/null 2>&1; then
        curl -fsSL --retry 3 --connect-timeout 15 -o "$dest" "$url"
    elif command -v wget >/dev/null 2>&1; then
        wget -q -O "$dest" "$url"
    else
        die "curl or wget is required to download the release"
    fi
}

if [ -n "${WIN10STYLE_BASE_URL:-}" ]; then
    BASE_URL="${WIN10STYLE_BASE_URL%/}"
elif [ "$TAG" = "latest" ]; then
    BASE_URL="https://github.com/$REPO/releases/latest/download"
else
    BASE_URL="https://github.com/$REPO/releases/download/$TAG"
fi

tmp=$(mktemp -d "${TMPDIR:-/tmp}/win10style.XXXXXX")
cleanup() { rm -rf "$tmp"; }
trap cleanup 0
trap 'exit 1' HUP INT TERM

verify_checksum() {
    archive="$1"
    name="$2"
    if ! command -v sha256sum >/dev/null 2>&1; then
        warn "sha256sum not found; skipping checksum verification"
        return 0
    fi
    sums="$tmp/SHA256SUMS"
    if ! download "$sums" "$BASE_URL/SHA256SUMS" 2>/dev/null; then
        warn "release checksums not available; skipping verification"
        return 0
    fi
    expected=$(awk -v f="$name" '{ n=$2; sub(/^\*/, "", n); if (n == f) { print $1; exit } }' "$sums")
    if [ -z "$expected" ]; then
        warn "no checksum entry for $name; skipping verification"
        return 0
    fi
    actual=$(sha256sum "$archive" | awk '{ print $1 }')
    if [ "$actual" != "$expected" ]; then
        die "checksum mismatch for $name (expected $expected, got $actual)"
    fi
    say "Checksum verified."
}

TARGET=$(detect_target)
QT_MINOR=$(detect_qt_minor)
say "Distribution target: $TARGET"
if [ -n "$QT_MINOR" ]; then
    say "Detected Qt $QT_MINOR.x"
else
    warn "could not detect a Qt 6 version; using the generic $TARGET build"
fi

ASSET=""
if [ -n "$QT_MINOR" ]; then
    candidate="win10style-${TARGET}-qt${QT_MINOR}.tar.gz"
    if download "$tmp/$candidate" "$BASE_URL/$candidate" 2>/dev/null; then
        ASSET="$candidate"
    else
        rm -f "$tmp/$candidate"
        warn "no prebuilt matching Qt $QT_MINOR; trying the generic $TARGET build"
    fi
fi
if [ -z "$ASSET" ]; then
    candidate="win10style-${TARGET}.tar.gz"
    download "$tmp/$candidate" "$BASE_URL/$candidate" || die "download failed: $BASE_URL/$candidate"
    ASSET="$candidate"
fi
say "Downloaded $ASSET"

verify_checksum "$tmp/$ASSET" "$ASSET"

if ! tar -tzf "$tmp/$ASSET" >"$tmp/files" 2>/dev/null; then
    die "downloaded archive is not a valid tar.gz file"
fi
if grep -Eq '(^/|(^|/)\.\.(/|$))' "$tmp/files"; then
    die "archive contains unsafe paths; refusing to install"
fi
if ! grep -q '^usr/' "$tmp/files"; then
    die "archive does not contain the expected usr/ tree"
fi

say "Installing to / (administrator permission required)..."
run_root tar -xzf "$tmp/$ASSET" -C / --no-same-owner || die "installation failed"

say "Installed win10style ($ASSET)."
say "Restart applications or log out and back in to see the style."
say "KDE: System Settings -> Appearance -> Application Style -> Windows10 or Windows10dark."
say "Settings: run win10style-settings."
