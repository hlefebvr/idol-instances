#!/usr/bin/env python3
"""Build the static website in _site/.

  _site/
    *.html, assets/                 copied from website/
    data/index.json                 table rows and collections (scripts/indexer.py)
    data/instances.json             per-instance details (files, uncertainty sets)
    data/downloads.json             archive sizes
    downloads/<collection>.tar.gz   one archive per collection

Archives are deterministic (sorted entries, fixed timestamps), so rebuilding from the same commit
gives the same bytes.

Usage: python3 scripts/build_site.py [--out _site] [--strict] [--no-archives | --keep-archives]
Environment: GITHUB_REPOSITORY (owner/repo), GITHUB_SHA (commit), used for links to the sources.
"""

from __future__ import annotations

import argparse
import gzip
import json
import os
import shutil
import subprocess
import sys
import tarfile
from datetime import datetime, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import indexer  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
FIXED_MTIME = 315532800  # 1980-01-01, also the earliest date zip supports


def sorted_files(folder: Path):
    return sorted((p for p in folder.rglob("*") if p.is_file()), key=lambda p: p.as_posix())


def write_tar_gz(target: Path, folder: Path, arcname: str) -> None:
    """Archive folder as arcname/... in a gzip-compressed tar (level 6). The gzip header has no file name and a zero
    timestamp, so the bytes depend only on the files."""
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("wb") as raw, \
            gzip.GzipFile(filename="", mode="wb", fileobj=raw, compresslevel=6, mtime=0) as gz, \
            tarfile.open(fileobj=gz, mode="w", format=tarfile.PAX_FORMAT) as tar:
        for path in sorted_files(folder):
            info = tar.gettarinfo(str(path), arcname=f"{arcname}/{path.relative_to(folder).as_posix()}")
            info.mtime = FIXED_MTIME
            info.uid = info.gid = 0
            info.uname = info.gname = ""
            info.mode = 0o644
            with path.open("rb") as f:
                tar.addfile(info, f)


def git_commit() -> str:
    if os.environ.get("GITHUB_SHA"):
        return os.environ["GITHUB_SHA"]
    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        return "main"


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, default=ROOT / "_site")
    parser.add_argument("--strict", action="store_true", help="fail on indexing errors (as indexer.py --strict)")
    parser.add_argument("--no-archives", action="store_true", help="skip building the archives (faster, for development)")
    parser.add_argument("--keep-archives", action="store_true",
                        help="reuse the archives already in <out>/downloads instead of rebuilding them (they may be outdated)")
    args = parser.parse_args(argv)

    out: Path = args.out
    kept = None
    if args.keep_archives and (out / "downloads").is_dir():
        kept = out.parent / f".{out.name}-downloads"
        if kept.exists():
            shutil.rmtree(kept)
        (out / "downloads").rename(kept)
    elif args.keep_archives:
        print(f"warning: no archives in {out / 'downloads'} to keep; the site has no archives", file=sys.stderr)
    if out.exists():
        shutil.rmtree(out)
    shutil.copytree(ROOT / "website", out)
    if kept is not None:
        kept.rename(out / "downloads")

    index = indexer.build_index(ROOT)
    for error in index["errors"]:
        print(f"warning: {error}", file=sys.stderr)
    if args.strict and index["errors"]:
        print(f"error: {len(index['errors'])} indexing error(s)", file=sys.stderr)
        return 1

    repository = os.environ.get("GITHUB_REPOSITORY", "hlefebvr/idol-instances")
    commit = git_commit()
    meta = {
        "repository": f"https://github.com/{repository}",
        "commit": commit,
        "source_url": f"https://github.com/{repository}/blob/{commit}/robust/collection",
        "raw_url": f"https://raw.githubusercontent.com/{repository}/{commit}/robust/collection",
        "built": datetime.now(timezone.utc).strftime("%Y-%m-%d"),
    }

    data = out / "data"
    data.mkdir(parents=True, exist_ok=True)
    with (data / "index.json").open("w") as f:
        json.dump({"meta": meta, "columns": index["columns"], "rows": index["rows"],
                   "collections": index["collections"]}, f, separators=(",", ":"))
    with (data / "instances.json").open("w") as f:
        json.dump(index["instances"], f, separators=(",", ":"))

    # one archive per collection; there is no archive of the whole library, which would double the size of the
    # site (the GitHub Pages limit is 1 GB): the whole library is available from the Git repository
    downloads = {"collections": {}}
    if args.keep_archives:
        for archive in sorted((out / "downloads").glob("*.tar.gz")):
            downloads["collections"][archive.name[:-len(".tar.gz")]] = archive.stat().st_size
    elif not args.no_archives:
        collection_root = ROOT / "robust" / "collection"
        for coll in sorted(p for p in collection_root.iterdir() if p.is_dir()):
            target = out / "downloads" / f"{coll.name}.tar.gz"
            write_tar_gz(target, coll, coll.name)
            downloads["collections"][coll.name] = target.stat().st_size
            print(f"archived {coll.name}", file=sys.stderr)
    with (data / "downloads.json").open("w") as f:
        json.dump(downloads, f)

    (out / ".nojekyll").write_text("")
    print(f"site written to {out} ({len(index['rows'])} rows)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
