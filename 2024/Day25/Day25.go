package main

import (
	"fmt"
	"os"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

func main() {
	fileContent := append(readLines(os.Args[1]), "")

	var locks, keys [][]int
	var schematic []string
	space := 0
	for _, line := range fileContent {
		if line != "" {
			schematic = append(schematic, line)
			continue
		}
		// Height of each column, not counting the full row at the top (locks) or
		// at the bottom (keys)
		heights := make([]int, len(schematic[0]))
		for col := range heights {
			heights[col] = -1
		}
		for _, row := range schematic {
			for col := range row {
				if row[col] == '#' {
					heights[col]++
				}
			}
		}
		if schematic[0][0] == '#' {
			locks = append(locks, heights)
		} else {
			keys = append(keys, heights)
		}
		// The space a pin and a key can share is everything between the top and bottom rows
		space = len(schematic) - 2
		schematic = nil
	}

	part1Res := 0
	for _, lock := range locks {
		for _, key := range keys {
			fits := true
			for col := range lock {
				if lock[col]+key[col] > space {
					fits = false
				}
			}
			if fits {
				part1Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
}
