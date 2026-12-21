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
                 "studio/draft/inheritance.hpp"):
        if path not in files:
            raise ValueError(f"Use matching deep-time revisions. Missing {path}")
    for source in files.values():
        if not source.is_file() or source.is_symlink():
            raise ValueError(f"Missing or indirect source {source}")
    out.mkdir(parents=True)
    for path, source in files.items():
        (out/path).parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, out/path)
    # Only this local review copy carries the new chapter and edition labels.
    review = out / "studio/review.cjs"
    text = review.read_text()
    for old, new in (
        ("Release cut", "Deep time draft"), ("The Living Shore · III", "Deep time · Draft"),
        ("Names in the tide',15", "A single breath',15.15"), ("Salt & rain',23", "Salt & rain',20.24"),
        ("First seas',63", "First seas',68.17"), ("Landfall',88", "Fin to limb',86.4"),
        ("Age of giants',119", "Age of giants',119.5"), ("Impact',143.6", "Impact',143.73"),
        ("New life',157", "After the ash',157"), ("Ice age',182", "The last million years',178.4"),
        ("Wood & flame',210", "Wood & flame',211.04"), ("The branching tree',228", "The branching tree',233.4"),
        ("The present',246", "The present',245.4"), ("The meeting',273.9", "The meeting',274.57"),
    ):
        if text.count(old) != 1:
            raise ValueError(f"Unexpected review template near {old}")
        text = text.replace(old, new)
    review.write_text(text)
    print(f"{len(files)} distinct inputs. Build in {out/'studio/draft'}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("environment", "life", "recording", "destination"):
        parser.add_argument(key, type=Path)
    assemble(**vars(parser.parse_args()))
