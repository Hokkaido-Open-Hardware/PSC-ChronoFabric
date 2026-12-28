#!/usr/bin/env bash
# Build hooks write generated files, so install from an isolated source copy.
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p tmp/fab/{src,home}
python3 -m venv tmp/fab/bootstrap
tmp/fab/bootstrap/bin/python -m pip install --no-cache-dir --disable-pip-version-check uv==0.14.0
cp -r ASIC/FABulous/{fabulous,build_hooks.py,pyproject.toml,uv.lock,nix,flake.nix,flake.lock,README.md,LICENSE} tmp/fab/src/
cd tmp/fab
export UV_CACHE_DIR=$PWD/cache
bootstrap/bin/uv sync --project src --frozen --no-dev --no-install-package sdf-timing
# Fetch exactly the uv.lock revision without creating another Git working tree.
curl --fail --location https://codeload.github.com/FPGA-Research/f4pga-sdf-timing/tar.gz/5df8fd077daeb42682842f93f9c2860f9eaa0350 -o sdf.tar.gz
echo 'da4f8d57f7e4deaf445737450a7d524b054c08cc9459f22216f8fa1d47fc9a8f  sdf.tar.gz' | sha256sum -c -
SETUPTOOLS_SCM_PRETEND_VERSION_FOR_SDF_TIMING=0.0.post136 bootstrap/bin/uv pip install --python src/.venv/bin/python --no-deps sdf.tar.gz
