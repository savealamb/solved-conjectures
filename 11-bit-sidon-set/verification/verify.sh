#!/bin/sh
set -eu
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
python3 check_data.py
python3 check_orbits.py
lean Sidon11.lean
lean SectionBounds.lean
lean Layers.lean
lean Geometry.lean
lean Class24.lean
# The verifier reports both a witness and an exhausted search with exit code 0.
# Require its full exhaustion message as well as successful process completion.
runlog=$(mktemp)
trap 'rm -f "$runlog"' EXIT
if ! python3 verify_sidon_eleven.py --jobs 1 --cases sidon_eleven_cases.tsv >"$runlog"; then
    tail -n 20 "$runlog"
    exit 1
fi
tail -n 12 "$runlog"
test "$(tail -n 1 "$runlog")" = 'All section classes exhausted; maximum size 48.'
