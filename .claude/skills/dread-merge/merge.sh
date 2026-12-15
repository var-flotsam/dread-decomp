#!/usr/bin/env bash
# Merge one pull request of var-flotsam/dread-decomp when CLAUDE.md ("Pushing and merging") allows it: policy,
# compile and check finished on its current head and `gh pr view --json mergeStateStatus` says CLEAN; then
# `gh pr merge <n> --merge --match-head-commit <sha>`. Behind main, on a claude/* branch of this repository:
# `gh pr update-branch` (a merge commit on that branch), then wait again. Stops on anything else.
#
# The decision is tools/merge_ready.py as origin/main has it (tested in tools/tests/test_merge_ready.py), never the
# current checkout's copy, so a branch cannot change the rule that merges it. This script only polls and acts.
# One run at a time per clone: a lock folder in the git common directory.
#
# usage: bash merge.sh <pr number> [allowskip]
#   allowskip  count a SKIPPED check, and a SKIPPED compile on a docs-only change, after the operator has read
#              the reason (SKILL.md beside this file)
# env:   MERGE_MAX_WAIT_MIN (default 360), MERGE_POLL_SEC (default 60)
# exit:  0 merged, 1 not merged, 2 usage, setup or lock error
set -u

REPO=var-flotsam/dread-decomp
n=${1:-}
allow=${2:-}
case "$n" in ''|*[!0-9]*) echo "usage: bash merge.sh <pr number> [allowskip]" >&2; exit 2 ;; esac
if [ -n "$allow" ] && [ "$allow" != allowskip ]; then
  echo "usage: bash merge.sh <pr number> [allowskip]  (the second word may only be allowskip)" >&2; exit 2
fi

common=$(git rev-parse --path-format=absolute --git-common-dir 2>/dev/null) || {
  echo "merge.sh: run it inside a checkout of $REPO" >&2; exit 2; }
repo=$(gh repo view --json nameWithOwner -q .nameWithOwner) || { echo "merge.sh: gh cannot name the repository" >&2; exit 2; }
if [ "$repo" != "$REPO" ]; then
  echo "merge.sh: this checkout's repository is $repo, not $REPO; refused" >&2; exit 2
fi
py=$(command -v python || command -v python3) || { echo "merge.sh: no python on PATH" >&2; exit 2; }

lock="$common/dread-merge.lock"
if ! mkdir "$lock" 2>/dev/null; then
  holder=$(cat "$lock/pid" 2>/dev/null || echo unknown)
  if [ "$holder" != unknown ] && kill -0 "$holder" 2>/dev/null; then
    echo "merge.sh: another merge run holds $lock (pid $holder, $(cat "$lock/what" 2>/dev/null)); one at a time" >&2
  else
    echo "merge.sh: a stale lock $lock (pid $holder, $(cat "$lock/what" 2>/dev/null), not running): if no merge" \
         "run is alive, remove that folder and run again" >&2
  fi
  exit 2
fi
tmp=$(mktemp -d)
trap 'rm -rf "$lock" "$tmp"' EXIT
echo $$ > "$lock/pid"
echo "#$n since $(date '+%Y-%m-%d %H:%M')" > "$lock/what"

git fetch -q origin main || { echo "merge.sh: git fetch origin main failed" >&2; exit 2; }
if ! git cat-file -e origin/main:tools/merge_ready.py 2>/dev/null; then
  echo "merge.sh: origin/main has no tools/merge_ready.py yet; refused (the decision comes from main only)" >&2; exit 2
fi
git show origin/main:tools/merge_ready.py > "$tmp/merge_ready.py" || { echo "merge.sh: git show failed" >&2; exit 2; }
decide() { "$py" -I "$tmp/merge_ready.py" "$@"; }
fields=$(decide --fields) || { echo "merge.sh: merge_ready.py --fields failed" >&2; exit 2; }

flag=()
[ "$allow" = allowskip ] && flag=(--allow-skip)
max_wait=$(( ${MERGE_MAX_WAIT_MIN:-360} * 60 ))
unknown_cap=600
poll=${MERGE_POLL_SEC:-60}
start=$(date +%s)
unknown_since=""
last=""
failing=""

# A poll step failed: say why the first time it fails (and when the reason changes), so a stuck run is visible.
step_failed() {
  last="$1"
  msg="$1: $(tr '\n' ' ' < "$tmp/err" | cut -c1-300)"
  if [ "$msg" != "$failing" ]; then echo "$(date +%H:%M) #$n $msg" >&2; fi
  failing=$msg
}

while :; do
  now=$(date +%s)
  if [ $(( now - start )) -ge "$max_wait" ]; then
    echo "NOT MERGED: still waiting after ${MERGE_MAX_WAIT_MIN:-360} minutes (last: $last)"; exit 1
  fi
  if ! json=$(gh pr view "$n" -R "$REPO" --json "$fields" 2>"$tmp/err"); then
    step_failed "gh pr view failed"; sleep "$poll"; continue
  fi
  # The changed files, read before the decision, so what is printed is what was decided on. The paginated files
  # API, not the pull request diff: the diff answers HTTP 406 above 300 files. The API stops at 3000 files, so a list that
  # long may be cut short and is refused.
  if ! files=$(gh api --paginate "repos/$REPO/pulls/$n/files" -q '.[].filename' 2>"$tmp/err"); then
    step_failed "gh api pulls/$n/files failed"; sleep "$poll"; continue
  fi
  if [ "$(printf '%s\n' "$files" | grep -c .)" -ge 3000 ]; then
    echo "NOT MERGED: the pull request lists 3000 files or more, where the files API stops; split it"; exit 1
  fi
  failing=""
  line=$(printf '%s' "$json" | decide ${flag[@]+"${flag[@]}"}) || { echo "merge.sh: merge_ready.py failed" >&2; exit 2; }
  verdict=${line%% *}
  rest=${line#* }
  sha=${rest%% *}
  reason=${rest#* }
  if [ "$line" != "$last" ]; then echo "$(date +%H:%M) #$n $line"; fi
  last=$line
  case "$reason" in
    UNKNOWN:*) unknown_since=${unknown_since:-$now}
               if [ $(( now - unknown_since )) -ge "$unknown_cap" ]; then
                 echo "NOT MERGED: the merge state stayed UNKNOWN for 10 minutes"; exit 1
               fi ;;
    *) unknown_since="" ;;
  esac
  case "$verdict" in
    MERGE)
      echo "files: $(printf '%s' "$files" | tr '\n' ' ')"
      again=$(gh pr view "$n" -R "$REPO" --json mergeStateStatus,headRefOid -q '.mergeStateStatus + " " + .headRefOid') || {
        echo "NOT MERGED: could not re-read the state before merging"; exit 1; }
      if [ "$again" != "CLEAN $sha" ]; then
        echo "NOT MERGED: the state changed after the decision ($again, decided on CLEAN $sha); run again"; exit 1
      fi
      if gh pr merge "$n" -R "$REPO" --merge --match-head-commit "$sha"; then
        echo "MERGED #$n at $sha"; exit 0
      fi
      echo "NOT MERGED: gh pr merge refused (the head may have moved; run again)"; exit 1 ;;
    UPDATE)
      gh pr update-branch "$n" -R "$REPO" || { echo "NOT MERGED: gh pr update-branch failed"; exit 1; }
      sleep 90 ;;
    WAIT)
      sleep "$poll" ;;
    *)
      echo "NOT MERGED: $line"; exit 1 ;;
  esac
done
