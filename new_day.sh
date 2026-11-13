#!/usr/bin/env bash
# Create the directory structure for an Advent of Code day.
# Usage: ./new_day.sh <year> <day> [py|java]   (default: py)
# Example: ./new_day.sh 2015 4  ->  2015/Day4/{Day4.py,data.txt,example.txt}

set -euo pipefail

if [[ $# -lt 2 || $# -gt 3 ]]; then
    echo "Usage: $0 <year> <day> [py|java]" >&2
    exit 1
fi

year="$1"
day="$2"
lang="${3:-py}"

if ! [[ "$year" =~ ^[0-9]{4}$ ]]; then
    echo "Error: year must be a 4-digit number (got '$year')" >&2
    exit 1
fi
if ! [[ "$day" =~ ^[0-9]+$ ]] || (( 10#$day < 1 || 10#$day > 25 )); then
    echo "Error: day must be a number between 1 and 25 (got '$day')" >&2
    exit 1
fi

if [[ "$lang" != "py" && "$lang" != "java" ]]; then
    echo "Error: language must be py or java (got '$lang')" >&2
    exit 1
fi

day=$((10#$day))  # strip leading zeros, e.g. 04 -> 4
root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
dir="$root/$year/Day$day"
script="$dir/Day$day.$lang"

mkdir -p "$dir"
touch "$dir/data.txt" "$dir/example.txt"

if [[ -e "$script" ]]; then
    echo "$script already exists, leaving it untouched."
elif [[ "$lang" == "java" ]]; then
    cat > "$script" <<EOF
import java.util.*;

import java.io.*;

public class Day$day {

    static int partA(Scanner fileReader) {
        return 0;
    }

    static int partB(Scanner fileReader) {
        return 0;
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));

            System.out.println("Part 1 res: " + partA(fileReaderA));
            fileReaderA.close();
            System.out.println("Part 2 res: " + partB(fileReaderB));
            fileReaderB.close();

        } catch (FileNotFoundException e) {
            System.out.println("The file could not be found");
            e.printStackTrace();
        }
    }
}
EOF
else
    cat > "$script" <<'EOF'
import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
EOF
fi

echo "Created $year/Day$day:"
ls "$dir"
