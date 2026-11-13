#!/usr/bin/env bash
# Compare every ported solution of a year against its reference language:
# the one the year was first solved in (Java for 2021, C++ for 2022, otherwise Python).
# Usage: ./verify.sh <year> [lang ...]   (default: every language but the reference)
# Each cell shows the run time in ms, FAIL for a different result, - if not ported.

set -uo pipefail

if [[ $# -lt 1 ]]; then
    echo "Usage: $0 <year> [lang ...]" >&2
    exit 1
fi

year="$1"
shift
case "$year" in
    2021) reference=java ;;
    2022) reference=cpp ;;
    *) reference=py ;;
esac

langs=("$@")
if [[ ${#langs[@]} -eq 0 ]]; then
    for lang in py cpp rust swift java go c haskell; do
        [[ "$lang" != "$reference" ]] && langs+=("$lang")
    done
fi

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cache="$root/.build/$year/expected"
mkdir -p "$cache"

extension() {
    case "$1" in
        py) echo py ;; cpp) echo cpp ;; rust) echo rs ;; swift) echo swift ;; java) echo java ;;
        go) echo go ;; c) echo c ;; haskell) echo hs ;;
    esac
}
now_ms() { perl -MTime::HiRes=time -e 'printf "%d", time * 1000'; }
results() { grep -E '^Part [12] res: ' || true; }

failed=0
printf "%-6s" "day"
printf "%10s" "${langs[@]}"
echo

for day in $(seq 1 25); do
    reference_file="$root/$year/Day$day/Day$day.$(extension "$reference")"
    [[ -f "$reference_file" ]] || continue

    # Run the reference once and keep the result
    expected="$cache/Day$day.txt"
    if [[ ! -s "$expected" || "$reference_file" -nt "$expected" ]]; then
        "$root/run.sh" "$year" "$day" "$reference" 2>/dev/null | results > "$expected"
    fi

    printf "%-6s" "$day"
    for lang in "${langs[@]}"; do
        if [[ ! -f "$root/$year/Day$day/Day$day.$(extension "$lang")" ]]; then
            printf "%10s" "-"
            continue
        fi
        if ! BUILD_ONLY=1 "$root/run.sh" "$year" "$day" "$lang" >/dev/null 2>&1; then
            printf "%10s" "NOBUILD"
            failed=$((failed + 1))
            continue
        fi
        start=$(now_ms)
        output=$("$root/run.sh" "$year" "$day" "$lang" 2>/dev/null | results)
        elapsed=$(( $(now_ms) - start ))
        if [[ -n "$output" && "$output" == "$(cat "$expected")" ]]; then
            printf "%10s" "${elapsed}ms"
        else
            printf "%10s" "FAIL"
            failed=$((failed + 1))
        fi
    done
    echo
done

echo
if [[ $failed -eq 0 ]]; then echo "All results match $reference."; else echo "$failed failures."; fi
exit $(( failed > 0 ))
