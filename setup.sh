#! /bin/sh
# Setup Python environment for IFC.

python3 -m venv .venv

source .venv/bin/activate

pip install coverage pytest
