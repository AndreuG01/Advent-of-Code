package main

import (
	"fmt"
	"os"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

func sign(value int) int {
	if value > 0 {
		return 1
	}
	if value < 0 {
		return -1
	}
	return 0
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func countOverlaps(fileContent []string, diagonals bool) int {
	allPointsCounter := map[[2]int]int{}
	for _, line := range fileContent {
		var x1, y1, x2, y2 int
		fmt.Sscanf(line, "%d,%d -> %d,%d", &x1, &y1, &x2, &y2)

		if x1 != x2 && y1 != y2 && !diagonals {
			continue
		}

		// Each step moves x and y by -1, 0 or 1
		stepX := sign(x2 - x1)
		stepY := sign(y2 - y1)
		for i := 0; i <= max(abs(x2-x1), abs(y2-y1)); i++ {
			allPointsCounter[[2]int{x1 + i*stepX, y1 + i*stepY}]++
		}
	}

	overlaps := 0
	for _, count := range allPointsCounter {
		if count > 1 {
			overlaps++
		}
	}
	return overlaps
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := countOverlaps(fileContent, false)
	part2Res := countOverlaps(fileContent, true)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
