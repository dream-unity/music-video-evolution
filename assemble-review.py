#!/usr/bin/env python3
"""Combine the three local visual checkouts in a disposable review directory."""
import argparse
import shutil
import subprocess
from pathlib import Path

EVOLUTION = Path(__file__).resolve().parent
INPUTS = (
    "assets/true-nature.mp3", "assets/parchment-texture.svg", "studio/review.cjs",
    "studio/test.cjs", "studio/draft/encode", "studio/draft/mux",
    "studio/timings/lyrics.tsv", "studio/timings/words.tsv",
)

def assemble(environment, life, recording, destination):
    layers = [environment.resolve(), life.resolve(), EVOLUTION]
    inputs = layers + [recording.resolve()]
    out = destination.resolve()
    if out.exists() or any(out == p or p in out.parents for p in inputs):
        raise ValueError("Choose a fresh destination outside all four source trees")
    files = {}
    for layer in layers:
        names = subprocess.check_output(["git", "-C", str(layer), "ls-files", "-z",
                                        "--", "studio", "assets"]).decode().split("\0")
        for path in filter(None, names):
            if path in files or path in INPUTS:
                raise ValueError(f"Conflicting visual source {path} in {layer}")
            files[path] = layer / path
    for path in INPUTS:
        files[path] = recording / path
    for path in ("studio/draft/salt.hpp", "studio/draft/succession.hpp",
                 "studio/draft/inheritance.hpp", "studio/draft/littoral.hpp",
                 "studio/draft/orogeny.hpp", "studio/draft/terrace.hpp",
                 "studio/draft/botany.hpp", "studio/draft/menagerie.hpp"):
        if path not in files:
            raise ValueError(f"Use matching Changing Shore revisions. Missing {path}")
    for source in files.values():
        if not source.is_file() or source.is_symlink():
            raise ValueError(f"Missing or indirect source {source}")
    out.mkdir(parents=True)
    for path, source in files.items():
        (out/path).parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, out/path)
    # Chapter data and the optional close-up controls belong to Evolution.
    review = out / "studio/review.cjs"
    if "require('./chapters.json')" not in review.read_text():
        raise ValueError("Use the matching Changing Shore release of music-video")
    subprocess.run(["node", str(out/"studio/inspect-time.cjs"), str(review)], check=True)
    print(f"{len(files)} distinct inputs. Build in {out/'studio/draft'}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("environment", "life", "recording", "destination"):
        parser.add_argument(key, type=Path)
    assemble(**vars(parser.parse_args()))
