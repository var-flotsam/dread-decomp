#!/usr/bin/env bash
# Merge one pull request of this repository when CLAUDE.md ("Pushing and merging") allows it: policy, compile and
# check finished on its current head and `gh pr view --json mergeStateStatus` says CLEAN; then
# `gh pr merge <n> --merge --match-head-commit <sha>`. Behind main: `gh pr update-branch`, then wait again.
# Stops on conflicts, a failed check, a skip that is not allowed, or any other state. The decision is
# tools/merge_ready.py's (tested in tools/tests/test_merge_ready.py); this script only polls and acts.
#
# usage: bash merge.sh <pr number> [allowskip]
#   allowskip  count a SKIPPED check, and a SKIPPED compile on a docs-only change, after the operator has read
#              the reason (SKILL.md beside this file)
# env:   MERGE_MAX_WAIT_MIN (default 360), MERGE_POLL_SEC (default 60)
# exit:  0 merged, 1 not merged, 2 usage or setup error
set -u

n=${1:-}
allow=${2:-}
case "$n" in ''|*[!0-9]*) echo "usage: bash merge.sh <pr number> [allowskip]" >&2; exit 2 ;; esac
if [ -n "$allow" ] && [ "$allow" != allowskip ]; then
  echo "usage: bash merge.sh <pr number> [allowskip]  (the second word may only be allowskip)" >&2; exit 2
fi

root=$(git rev-parse --show-toplevel 2>/dev/null) || { echo "merge.sh: run it inside a checkout of the repository" >&2; exit 2; }
tool="$root/tools/merge_ready.py"
if [ ! -f "$tool" ]; then
  tool="$(cd "$(dirname "$0")/../../.." && pwd)/tools/merge_ready.py"
fi
[ -f "$tool" ] || { echo "merge.sh: tools/merge_ready.py not found in $root" >&2; exit 2; }
py=$(command -v python || command -v python3) || { echo "merge.sh: no python on PATH" >&2; exit 2; }
repo=$(gh repo view --json nameWithOwner -q .nameWithOwner) || { echo "merge.sh: gh cannot name the repository" >&2; exit 2; }

flag=()
[ "$allow" = allowskip ] && flag=(--allow-skip)
fields=state,isDraft,mergeStateStatus,headRefOid,statusCheckRollup,files,changedFiles
max_wait=$(( ${MERGE_MAX_WAIT_MIN:-360} * 60 ))
poll=${MERGE_POLL_SEC:-60}
start=$(date +%s)
last=""

while :; do
  if [ $(( $(date +%s) - start )) -ge "$max_wait" ]; then
    echo "NOT MERGED: still waiting after ${MERGE_MAX_WAIT_MIN:-360} minutes (last: $last)"; exit 1
  fi
  if ! json=$(gh pr view "$n" -R "$repo" --json "$fields"); then
    last="gh pr view failed"; sleep "$poll"; continue
  fi
  line=$(printf '%s' "$json" | "$py" "$tool" ${flag[@]+"${flag[@]}"}) || { echo "merge.sh: merge_ready.py failed" >&2; exit 2; }
  verdict=${line%% *}
  rest=${line#* }
  sha=${rest%% *}
  if [ "$line" != "$last" ]; then echo "$(date +%H:%M) #$n $line"; fi
  last=$line
  case "$verdict" in
    MERGE)
      echo "files: $(gh pr diff "$n" -R "$repo" --name-only | tr '\n' ' ')"
      if gh pr merge "$n" -R "$repo" --merge --match-head-commit "$sha"; then
        echo "MERGED #$n at $sha"; exit 0
      fi
      echo "NOT MERGED: gh pr merge refused (the head may have moved; run again)"; exit 1 ;;
    UPDATE)
      gh pr update-branch "$n" -R "$repo" || { echo "NOT MERGED: gh pr update-branch failed"; exit 1; }
      sleep 90 ;;
    WAIT)
      sleep "$poll" ;;
    *)
      echo "NOT MERGED: $line"; exit 1 ;;
  esac
done
