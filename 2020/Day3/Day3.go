package main

import (
	"fmt"
	"os"
	"strings"
)

func countTrees(grid []string, right int, down int) int {
	trees := 0
	col := 0
	for row := 0; row < len(grid); row += down {
		if grid[row][col%len(grid[row])] == '#' { // the pattern repeats to the right
			trees++
		}
		col += right
	}
	return trees
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	grid := strings.Split(fileContent, "\n")

	part1Res := countTrees(grid, 3, 1)
	part2Res := 1

	for _, slope := range [][2]int{{1, 1}, {3, 1}, {5, 1}, {7, 1}, {1, 2}} {
		part2Res *= countTrees(grid, slope[0], slope[1])
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
