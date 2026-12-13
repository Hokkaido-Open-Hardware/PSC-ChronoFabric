"""Capture both image traces using a separate directory of baseline RTL."""
import json
import sys
from pathlib import Path
from image_processor import benchmark

work, baseline = map(Path, sys.argv[1:])
for version, rtl in [('new', None), ('before', baseline.resolve())]:
    folder = work.resolve()/version/'case_image'
    folder.mkdir(parents=True)
    rows = benchmark(folder, rtl)
    (folder/'rows.json').write_text(json.dumps(rows))
