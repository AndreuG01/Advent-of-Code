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

// The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
func wordAt(content []string, i, j, di, dj, length int) string {
	word := ""
	for tmp := 0; tmp < length; tmp++ {
		x, y := i+di*tmp, j+dj*tmp
		if x < 0 || y < 0 || x >= len(content) || y >= len(content[0]) {
			return ""
		}
		word += string(content[x][y])
	}
	return word
}

func part1(content []string) int {
	directions := [][2]int{{0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}}
	res := 0
	for i := range content {
		for j := range content[0] {
			for _, d := range directions {
				if wordAt(content, i, j, d[0], d[1], 4) == "XMAS" {
					res++
				}
			}
		}
	}
	return res
}

func part2(content []string) int {
	res := 0
	for i := 1; i+1 < len(content); i++ {
		for j := 1; j+1 < len(content[0]); j++ {
			// Both diagonals through the middle A have to read MAS or SAM
			first := wordAt(content, i-1, j-1, 1, 1, 3)
			second := wordAt(content, i-1, j+1, 1, -1, 3)
			if (first == "MAS" || first == "SAM") && (second == "MAS" || second == "SAM") {
				res++
			}
		}
	}
	return res
}

func main() {
	fileContent := readLines(os.Args[1])

	fmt.Printf("Part 1 res: %d\n", part1(fileContent))
	fmt.Printf("Part 2 res: %d\n", part2(fileContent))
}
