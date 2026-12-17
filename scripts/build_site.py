#!/usr/bin/env python3
"""Build the static website in _site/.

  _site/
    *.html, assets/                 copied from website/
    data/index.json                 table rows and collections (scripts/indexer.py)
    data/instances.json             per-instance details (files, uncertainty sets)
    data/downloads.json             archive sizes
    downloads/<collection>.tar.xz   one archive per collection
    downloads/robust.tar.xz         every collection

Archives are deterministic (sorted entries, fixed timestamps), so rebuilding from the same commit
gives the same bytes.

Usage: python3 scripts/build_site.py [--out _site] [--no-archives]
Environment: GITHUB_REPOSITORY (owner/repo), GITHUB_SHA (commit), used for links to the sources.
"""

from __future__ import annotations

import argparse
import lzma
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


def write_tar_xz(target: Path, folders: list[tuple[Path, str]]) -> None:
    """folders: (folder, name of the folder inside the archive). The tar stream is compressed on the fly with
    xz -9, whose 64 MiB dictionary exploits the redundancy between the instances of a collection."""
    target.parent.mkdir(parents=True, exist_ok=True)
    with lzma.open(target, "wb", format=lzma.FORMAT_XZ, check=lzma.CHECK_CRC64, preset=9) as xz, \
            tarfile.open(fileobj=xz, mode="w", format=tarfile.PAX_FORMAT) as tar:
        for folder, arcname in folders:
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
    parser.add_argument("--no-archives", action="store_true", help="skip building the archives (faster, for development)")
    args = parser.parse_args(argv)

    out: Path = args.out
    if out.exists():
        shutil.rmtree(out)
    shutil.copytree(ROOT / "website", out)

    index = indexer.build_index(ROOT)
    for error in index["errors"]:
        print(f"warning: {error}", file=sys.stderr)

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

    downloads = {"collections": {}, "all": None}
    if not args.no_archives:
        collection_root = ROOT / "robust" / "collection"
        folders = sorted(p for p in collection_root.iterdir() if p.is_dir())
        for coll in folders:
            target = out / "downloads" / f"{coll.name}.tar.xz"
            write_tar_xz(target, [(coll, coll.name)])
            downloads["collections"][coll.name] = target.stat().st_size
            print(f"archived {coll.name}", file=sys.stderr)
        target = out / "downloads" / "robust.tar.xz"
        write_tar_xz(target, [(coll, f"robust/{coll.name}") for coll in folders])
        downloads["all"] = target.stat().st_size
    with (data / "downloads.json").open("w") as f:
        json.dump(downloads, f)

    (out / ".nojekyll").write_text("")
    print(f"site written to {out} ({len(index['rows'])} rows)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
