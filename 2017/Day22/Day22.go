package main

import (
	"fmt"
	"os"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

// Part 2: nodes go clean -> weakened -> infected -> flagged -> clean
const (
	clean = iota
	weakened
	infectedNode
	flagged
)

func main() {
	lines := strings.Split(readInput(), "\n")
	startRow, startCol := len(lines)/2, len(lines[0])/2

	part1Res := 0
	part2Res := 0

	infected := map[[2]int]bool{}
	nodes := map[[2]int]int{}
	for row, line := range lines {
		for col, node := range line {
			if node == '#' {
				infected[[2]int{row, col}] = true
				nodes[[2]int{row, col}] = infectedNode
			}
		}
	}

	row, col := startRow, startCol
	dRow, dCol := -1, 0
	for i := 0; i < 10_000; i++ {
		if infected[[2]int{row, col}] {
			dRow, dCol = dCol, -dRow // right
			delete(infected, [2]int{row, col})
		} else {
			dRow, dCol = -dCol, dRow // left
			infected[[2]int{row, col}] = true
			part1Res++
		}
		row += dRow
		col += dCol
	}

	row, col = startRow, startCol
	dRow, dCol = -1, 0
	for i := 0; i < 10_000_000; i++ {
		state := nodes[[2]int{row, col}]
		switch state {
		case clean:
			dRow, dCol = -dCol, dRow // left
		case infectedNode:
			dRow, dCol = dCol, -dRow // right
		case flagged:
			dRow, dCol = -dRow, -dCol // back
		default:
			part2Res++ // a weakened node becomes infected
		}
		nodes[[2]int{row, col}] = (state + 1) % 4
		row += dRow
		col += dCol
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
