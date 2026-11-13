package main

import (
	"fmt"
	"os"
	"strings"
)

// look walks away from a tree. It returns how many trees are seen and if the view reaches the edge
func look(trees []string, i, j, di, dj int) (int, bool) {
	score := 0
	row, column := i+di, j+dj
	for row >= 0 && row < len(trees) && column >= 0 && column < len(trees[0]) {
		score++
		if trees[row][column] >= trees[i][j] {
			return score, false
		}
		row += di
		column += dj
	}
	return score, true
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	trees := strings.Fields(string(data))

	part1Res := 0
	part2Res := 0

	for i := range trees {
		for j := range trees[i] {
			left, leftEdge := look(trees, i, j, 0, -1)
			right, rightEdge := look(trees, i, j, 0, 1)
			top, topEdge := look(trees, i, j, -1, 0)
			bottom, bottomEdge := look(trees, i, j, 1, 0)

			part2Res = max(part2Res, left*right*top*bottom)
			if leftEdge || rightEdge || topEdge || bottomEdge {
				part1Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
