#!/usr/bin/env python3
"""LED Switch (zaher.led): an ON / OFF switch that lights an LED on the screen.
    python apps/zaher_led/build.py  -> build/zaher_led/ledswitch.papp + icon.png
                                     and community/ledswitch/ (the Store's Community list)"""
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
COMMON = os.path.join(ROOT, "apps", "education", "common")
sys.path.insert(0, os.path.join(ROOT, "papp-sdk", "tools"))
import papp_build  # noqa: E402

NAME = "ledswitch"
out = os.path.join(ROOT, "build", "zaher_led")
papp_build.build(NAME, [os.path.join(HERE, "main.c"), os.path.join(COMMON, "edu_ui.c")],
                 out_dir=out, includes=[COMMON], libc=True)

dest = os.path.join(ROOT, "community", NAME)
os.makedirs(dest, exist_ok=True)
shutil.copyfile(os.path.join(out, NAME + ".papp"), os.path.join(dest, NAME + ".papp"))
shutil.copyfile(os.path.join(HERE, "icon.png"), os.path.join(dest, "icon.png"))
print(f"{NAME}: copied to {os.path.relpath(dest, ROOT)}")
