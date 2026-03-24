#!/usr/bin/env bash
# hpwl_log.sh ─ produce 3 files with "seed : area" lines

set -euo pipefail

# ── build once (quiet) ───────────────────────────────────────────────────────
make -s all

# ── parameters ───────────────────────────────────────────────────────────────
indices=(2 3)
seeds=$(seq 301 600)  # Seeds from 1 to 200 inclusive

# ── sweep & log ──────────────────────────────────────────────────────────────
for idx in "${indices[@]}"; do
  out="../findSeed/area_${idx}.txt"
  : > "$out"  # truncate/create file

  for s in $seeds; do
    # Run and capture last line of output
    area=$(make -s run "$idx" "$s" | tail -n 1)
    echo "$s : $area" >> "$out"
  done

  echo "$out created"
done
