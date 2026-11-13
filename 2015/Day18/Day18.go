package main

import (
	"fmt"
	"os"
	"strings"
)

func turnOnCorners(grid [][]byte) {
	maxI, maxJ := len(grid)-1, len(grid[0])-1
	grid[0][0], grid[0][maxJ], grid[maxI][0], grid[maxI][maxJ] = '#', '#', '#', '#'
}

func neighborsOn(grid [][]byte, i, j int) int {
	on := 0
	for ni := i - 1; ni <= i+1; ni++ {
		for nj := j - 1; nj <= j+1; nj++ {
			if ni < 0 || nj < 0 || ni >= len(grid) || nj >= len(grid[0]) || (ni == i && nj == j) {
				continue
			}
			if grid[ni][nj] == '#' {
				on++
			}
		}
	}
	return on
}

func simulate(start []string, N int, stuckCorners bool) int {
	grid := make([][]byte, len(start)) // Work on a copy so each part starts from the input
	for i, row := range start {
		grid[i] = []byte(row)
	}
	if stuckCorners {
		turnOnCorners(grid)
	}

	for turn := 0; turn < N; turn++ {
		// All lights change at the same time, so build the next grid apart
		next := make([][]byte, len(grid))
		for i := range grid {
			next[i] = append([]byte{}, grid[i]...)
			for j := range grid[i] {
				on := neighborsOn(grid, i, j)
				if grid[i][j] == '#' && on != 2 && on != 3 {
					next[i][j] = '.'
				} else if grid[i][j] == '.' && on == 3 {
					next[i][j] = '#'
				}
			}
		}
		grid = next

		if stuckCorners {
			turnOnCorners(grid)
		}
	}

	total := 0
	for _, row := range grid {
		for _, light := range row {
			if light == '#' {
				total++
			}
		}
	}
	return total
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Fields(string(data))

	turns1, turns2 := 100, 100
	if strings.Contains(os.Args[1], "example") {
		turns1, turns2 = 4, 5
	}

	fmt.Printf("Part 1 res: %d\n", simulate(fileContent, turns1, false))
	fmt.Printf("Part 2 res: %d\n", simulate(fileContent, turns2, true))
}
