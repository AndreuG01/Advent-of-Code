package main

import (
	"fmt"
	"os"
	"strings"
)

type Pos struct {
	row, col int
}

func abs(num int) int {
	if num < 0 {
		return -num
	}
	return num
}

func countBetween(values []int, a, b int) int {
	res := 0
	for _, value := range values {
		if min(a, b) <= value && value <= max(a, b) {
			res++
		}
	}
	return res
}

func solve(positions []Pos, increase int, doubleRows, doubleCols []int) int {
	res := 0
	for i := range positions {
		for j := i + 1; j < len(positions); j++ {
			a, b := positions[i], positions[j]
			length := countBetween(doubleRows, a.row, b.row) + countBetween(doubleCols, a.col, b.col)

			// Manhattan distance between the pair of galaxies
			res += abs(a.row-b.row) + abs(a.col-b.col) + length*increase
		}
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	// First, expand the input
	doubleRows := []int{}
	doubleCols := []int{}

	for i, line := range fileContent {
		if !strings.Contains(line, "#") {
			doubleRows = append(doubleRows, i)
		}
	}

	for j := range fileContent[0] {
		empty := true
		for _, line := range fileContent {
			empty = empty && line[j] != '#'
		}
		if empty {
			doubleCols = append(doubleCols, j)
		}
	}

	// Store positions where galaxies are included
	positions := []Pos{}
	for i, line := range fileContent {
		for j := range line {
			if line[j] == '#' {
				positions = append(positions, Pos{i, j})
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", solve(positions, 1, doubleRows, doubleCols))
	fmt.Printf("Part 2 res: %d\n", solve(positions, 999999, doubleRows, doubleCols))
}
