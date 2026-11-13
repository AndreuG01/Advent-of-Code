package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	entries := []int{}
	seen := map[int]bool{}
	for _, line := range strings.Split(fileContent, "\n") {
		entry, _ := strconv.Atoi(line)
		entries = append(entries, entry)
		seen[entry] = true
	}

	// For each entry, the one that completes 2020 is known: just check if it exists
	for i, a := range entries {
		if seen[2020-a] {
			part1Res = a * (2020 - a)
		}
		for _, b := range entries[i+1:] {
			if seen[2020-a-b] {
				part2Res = a * b * (2020 - a - b)
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
