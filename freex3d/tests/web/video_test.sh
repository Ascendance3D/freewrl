#!/bin/bash
set -euo pipefail
python -m venv venv
source venv/*/activate
pip install playwright pillow
python3 video_test.py
rm -r venv
