package main

import (
	"fmt"
	"os"
	"strings"
)

func safeTiles(firstRow string, numRows int) int {
	// All four rules of the puzzle say the same: a tile is a trap when its left
	// and right tiles differ. One extra safe tile on each side covers the walls
	width := len(firstRow)
	row := make([]bool, width+2)
	for i := 0; i < width; i++ {
		row[i+1] = firstRow[i] == '^'
	}
	next := make([]bool, width+2)

	safe := 0
	for i := 0; i < numRows; i++ {
		for col := 1; col <= width; col++ {
			if !row[col] {
				safe++
			}
			next[col] = row[col-1] != row[col+1]
		}
		row, next = next, row
	}
	return safe
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	// The example has fewer rows
	numRows := 40
	if strings.Contains(os.Args[1], "example") {
		numRows = 10
	}
	part1Res := safeTiles(fileContent, numRows)
	part2Res := safeTiles(fileContent, 400000)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
