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

var rules = map[string][]string{}

func rotate(pattern []string) []string {
	size := len(pattern)
	rotated := make([]string, size)
	for row := 0; row < size; row++ {
		line := make([]byte, size)
		for col := 0; col < size; col++ {
			line[col] = pattern[size-1-col][row]
		}
		rotated[row] = string(line)
	}
	return rotated
}

func flip(pattern []string) []string {
	flipped := make([]string, len(pattern))
	for i, row := range pattern {
		flipped[len(pattern)-1-i] = row
	}
	return flipped
}

func enhance(grid []string) []string {
	block := 3
	if len(grid)%2 == 0 {
		block = 2
	}
	newGrid := []string{}
	for top := 0; top < len(grid); top += block {
		newRows := make([]strings.Builder, block+1)
		for left := 0; left < len(grid); left += block {
			square := []string{}
			for _, row := range grid[top : top+block] {
				square = append(square, row[left:left+block])
			}
			for i, row := range rules[strings.Join(square, "/")] {
				newRows[i].WriteString(row)
			}
		}
		for i := range newRows {
			newGrid = append(newGrid, newRows[i].String())
		}
	}
	return newGrid
}

func pixelsOn(grid []string) int {
	total := 0
	for _, row := range grid {
		total += strings.Count(row, "#")
	}
	return total
}

func main() {
	fileContent := readInput()

	// Store every rotation and flip of each rule, so a lookup is enough
	for _, line := range strings.Split(fileContent, "\n") {
		sides := strings.Split(line, " => ")
		pattern := strings.Split(sides[0], "/")
		for i := 0; i < 4; i++ {
			pattern = rotate(pattern)
			rules[strings.Join(pattern, "/")] = strings.Split(sides[1], "/")
			rules[strings.Join(flip(pattern), "/")] = strings.Split(sides[1], "/")
		}
	}

	// The example only has rules for two enhancements
	part1Iterations := 5
	part2Iterations := 18
	if strings.Contains(os.Args[1], "example") {
		part1Iterations = 2
		part2Iterations = 2
	}

	part1Res := 0
	grid := []string{".#.", "..#", "###"}
	for iteration := 1; iteration <= part2Iterations; iteration++ {
		grid = enhance(grid)
		if iteration == part1Iterations {
			part1Res = pixelsOn(grid)
		}
	}
	part2Res := pixelsOn(grid)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
