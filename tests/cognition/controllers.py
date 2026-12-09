#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run separate behavioral controls on one external Pestinha checkout."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys

source = Path(sys.argv[1]).resolve()
revision = subprocess.check_output(["git", "-C", str(source), "rev-parse", "HEAD"], text=True).strip()
if revision not in {"9274909ddfdf8d7312c52a1692f443978f346407",
                    "8d5c67434e4b5925b6f132843e8c5fd62f8d4c10"}:
    raise SystemExit("use the pinned desktop or Android release checkout")
sys.path.insert(0, str(source))

from pestinha.config import PROFILES
from pestinha.core.conditioning import Conditioning
from pestinha.core.episodic import EpisodicMemory
from pestinha.core.homeostasis import Drives


def cue_episode(conditioning, now, delay):
    conditioning.set_cue("PRESS", True, now)
    conditioning.set_cue("PRESS", False, now + 0.25)
    if delay is not None:
        conditioning.outcome(now + delay)
    conditioning.tick(now + 3.0)


with TemporaryDirectory(prefix="kitty-controllers-") as scratch:
    temp = Path(scratch)
    paired = Conditioning(temp / "conditioning.json")
    delayed = Conditioning()
    for i in range(6):
        cue_episode(paired, i * 4, .5)
        cue_episode(delayed, i * 4, 2.5)
    learned = paired.V["PRESS"]
    assert learned > .5 and delayed.V["PRESS"] == 0
    paired.save()
    restored = Conditioning(paired.path)
    restored.load()
    assert restored.V == paired.V and not restored.active and not restored.ended
    for i in range(6):
        cue_episode(paired, 30 + i * 4, None)
    assert 0 < paired.V["PRESS"] < learned
    print(f"PASS conditioning paired={learned:.6f} delayed=0 extinct={paired.V['PRESS']:.6f}")

    profile = PROFILES["normal"]
    awake = Drives()
    resting = Drives()
    resting.energy = .5
    for _ in range(10):
        awake.update(1, profile, False, True, .5, False)
        resting.update(1, profile, True, False, 0, False)
    assert awake.energy < 1 and resting.energy > .5
    assert awake.stimulation < .6 and awake.contact > 0
    before = awake.contact
    awake.touched("caress")
    assert awake.contact < before
    assert all(0 <= value <= 1 for value in awake.channels().values())
    print("PASS homeostasis movement drains energy, rest restores, contact reduces need")

    memory = EpisodicMemory(temp / "episodes.jsonl", temp / "preferences.json")
    context = memory.context("DESKTOP", "calm")
    baseline = memory.estimate(context, "note")
    for _ in range(6):
        note = object()
        memory.start(context, "note", note)
        memory.on_dismiss(note, .05, 1.0)
    estimate = memory.estimate(context, "note")
    assert estimate < baseline and not memory.open
    memory.save()
    reopened = EpisodicMemory(memory.episodes_path, memory.prefs_path)
    reopened.load()
    assert reopened.estimate(context, "note") == estimate and not reopened.open
    print(f"PASS episodic dismiss preference baseline={baseline:.6f} learned={estimate:.6f} restored")
