package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func decompressedLength(text string, recursive bool) int {
	// Only the length is needed: the decompressed text itself would be too big
	length := 0
	i := 0
	for i < len(text) {
		if text[i] == '(' {
			end := i + strings.Index(text[i:], ")")
			numbers := strings.Split(text[i+1:end], "x")
			count, _ := strconv.Atoi(numbers[0])
			times, _ := strconv.Atoi(numbers[1])
			if recursive {
				last := min(end+1+count, len(text))
				length += times * decompressedLength(text[end+1:last], true)
			} else {
				length += times * count
			}
			i = end + 1 + count
		} else {
			length++
			i++
		}
	}
	return length
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	text := strings.Join(strings.Fields(string(data)), "") // whitespace is ignored
	part1Res := decompressedLength(text, false)
	part2Res := decompressedLength(text, true)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
