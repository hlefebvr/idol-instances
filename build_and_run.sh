#!/usr/bin/env bash
# Builds the website into _site/ and serves it locally.
#
# Usage: ./build_and_run.sh [--no-build] [port]   (default port: 8000)
#        PYTHON=/path/to/python3 ./build_and_run.sh
#
#   --no-build   do not rebuild the archives (downloads/*.tar.xz, slow): the pages and the index are rebuilt,
#                and the archives of the previous build in _site/downloads are kept as they are (possibly outdated)
#
# Requires Python 3.11 or later (standard library only). Can be run from any directory.

set -euo pipefail

ARCHIVES="build"
if [ "${1:-}" = "--no-build" ]; then
  ARCHIVES="keep"
  shift
fi
PORT="${1:-8000}"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# find a Python >= 3.11 (tomllib is needed by the indexer); set PYTHON=... to choose one
CANDIDATES="${PYTHON:-} python3 python3.15 python3.14 python3.13 python3.12 python3.11 python /opt/homebrew/bin/python3 /usr/local/bin/python3"
PYTHON=""
for candidate in $CANDIDATES; do
  if command -v "$candidate" > /dev/null 2>&1 &&
     "$candidate" -c 'import sys; sys.exit(sys.version_info < (3, 11))' 2> /dev/null; then
    PYTHON="$candidate"
    break
  fi
done
if [ -z "$PYTHON" ]; then
  echo "error: Python 3.11 or later is required." >&2
  exit 1
fi

cd "$ROOT"

echo "== Checking the collections"
"$PYTHON" scripts/indexer.py --strict

if [ "$ARCHIVES" = "keep" ]; then
  echo "== Building the site into _site/ (keeping the existing archives)"
  "$PYTHON" scripts/build_site.py --out _site --keep-archives
else
  echo "== Building the site into _site/"
  "$PYTHON" scripts/build_site.py --out _site
fi

echo "== Serving on http://127.0.0.1:$PORT (Ctrl-C to stop)"
exec "$PYTHON" -m http.server "$PORT" --bind 127.0.0.1 --directory _site
