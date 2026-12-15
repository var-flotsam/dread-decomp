#!/usr/bin/env bash
# Merge one pull request of var-flotsam/dread-decomp when CLAUDE.md ("Pushing and merging") allows it: policy,
# compile and check finished on its current head and `gh pr view --json mergeStateStatus` says CLEAN; then
# `gh pr merge <n> --merge --match-head-commit <sha>`, and the main checkout fast-forwarded when that is safe.
# Behind main, or in conflict with it by GitHub's line merge, on a claude/* branch of this repository: main merged
# into the branch here with the table driver and pushed (tools/merge_main.py update), then wait again. Stops on
# anything else.
#
# The decision is tools/merge_ready.py as origin/main has it (tested in tools/tests/test_merge_ready.py), and the
# update and the fast-forward are origin/main's tools/merge_main.py (tools/tests/test_merge_main.py), never the
# current checkout's copies, so a branch cannot change the rule that merges it. This script only polls and acts;
# when a skip needs the pull request's changed files (verdict FILES), it fetches GitHub's list once per head and asks
# again. One run at a time per clone: a lock folder in the git common directory.
#
# usage: bash merge.sh <pr number> [allowskip]
#   allowskip  accepted and ignored: a skipped compile or check counts by merge_ready.py's rule alone ("Skips");
#              the word is kept so an older command line still runs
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
if [ -n "$allow" ]; then
  echo "merge.sh: allowskip changes nothing now: a skip counts by merge_ready.py's rule alone" >&2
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
# (merge_main.py is needed only to update a branch or move the main checkout: until main has it, an update stops)
if git cat-file -e origin/main:tools/merge_main.py 2>/dev/null; then
  git show origin/main:tools/merge_main.py > "$tmp/merge_main.py" || { echo "merge.sh: git show failed" >&2; exit 2; }
fi
decide() { "$py" -I "$tmp/merge_ready.py" "$@"; }
main_tool() {
  if [ ! -f "$tmp/merge_main.py" ]; then echo "merge.sh: origin/main has no tools/merge_main.py yet" >&2; return 1; fi
  "$py" -I "$tmp/merge_main.py" "$@"
}
fields=$(decide --fields) || { echo "merge.sh: merge_ready.py --fields failed" >&2; exit 2; }

max_wait=$(( ${MERGE_MAX_WAIT_MIN:-360} * 60 ))
unknown_cap=600
poll=${MERGE_POLL_SEC:-60}
start=$(date +%s)
unknown_since=""
last=""
failing=""
files_for=""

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
  line=$(printf '%s' "$json" | decide) || { echo "merge.sh: merge_ready.py failed" >&2; exit 2; }
  verdict=${line%% *}
  rest=${line#* }
  sha=${rest%% *}
  if [ "$verdict" = FILES ]; then
    # A skipped compile or check counts only by the pull request's changed files (merge_ready.py, "Skips"): GitHub's
    # list from the paginated files API (it stops at 3000; merge_ready.py checks the count), fetched once per head.
    if [ "$files_for" != "$sha" ]; then
      if ! gh api --paginate "repos/$REPO/pulls/$n/files" -q '.[] | [.filename, .previous_filename] | tojson' \
          > "$tmp/files" 2>"$tmp/err"; then
        step_failed "gh api pulls/$n/files failed"; sleep "$poll"; continue
      fi
      files_for=$sha
    fi
    line=$(printf '%s' "$json" | decide --files "$tmp/files") || { echo "merge.sh: merge_ready.py failed" >&2; exit 2; }
    verdict=${line%% *}
    rest=${line#* }
    sha=${rest%% *}
  fi
  failing=""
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
      again=$(gh pr view "$n" -R "$REPO" --json mergeStateStatus,headRefOid -q '.mergeStateStatus + " " + .headRefOid') || {
        echo "NOT MERGED: could not re-read the state before merging"; exit 1; }
      if [ "$again" != "CLEAN $sha" ]; then
        echo "NOT MERGED: the state changed after the decision ($again, decided on CLEAN $sha); run again"; exit 1
      fi
      if gh pr merge "$n" -R "$REPO" --merge --match-head-commit "$sha"; then
        echo "MERGED #$n at $sha"
        # Informational: the merge is done whatever this says (it moves the main checkout only when that is safe).
        main_tool fast-forward || true
        exit 0
      fi
      echo "NOT MERGED: gh pr merge refused (the head may have moved; run again)"; exit 1 ;;
    UPDATE)
      # main merged into the branch here, with the table driver, and pushed; never forced, hooks run.
      main_tool update "$n" --expect "$sha" || { echo "NOT MERGED: main could not be merged into #$n here (above)"; exit 1; }
      sleep 90 ;;
    WAIT)
      sleep "$poll" ;;
    *)
      echo "NOT MERGED: $line"; exit 1 ;;
  esac
done
