package main

import (
	"bytes"
	"fmt"
	"os"
	"strings"
)

func tiltNorth(grid [][]byte) {
	for col := range grid[0] {
		free := 0 // First row a rock rolling north can reach
		for row := range grid {
			if grid[row][col] == '#' {
				free = row + 1
			} else if grid[row][col] == 'O' {
				grid[row][col] = '.'
				grid[free][col] = 'O'
				free++
			}
		}
	}
}

// Clockwise: after this, the old west side is the new north side
func rotate(grid [][]byte) [][]byte {
	res := make([][]byte, len(grid[0]))
	for j := range res {
		res[j] = make([]byte, len(grid))
		for i := range grid {
			res[j][i] = grid[len(grid)-1-i][j]
		}
	}
	return res
}

func totalLoad(grid [][]byte) int {
	res := 0
	for i, row := range grid {
		res += bytes.Count(row, []byte("O")) * (len(grid) - i)
	}
	return res
}

func spinCycle(grid [][]byte) [][]byte {
	for i := 0; i < 4; i++ {
		// North, west, south and east
		tiltNorth(grid)
		grid = rotate(grid)
	}
	return grid
}

func readGrid(lines []string) [][]byte {
	grid := [][]byte{}
	for _, line := range lines {
		grid = append(grid, []byte(line))
	}
	return grid
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	grid := readGrid(fileContent)
	tiltNorth(grid)
	part1Res := totalLoad(grid)

	// The platform ends up repeating itself, so only the position in the loop matters
	totalCycles := 1000000000
	grid = readGrid(fileContent)
	seen := map[string]int{}
	loads := []int{}
	part2Res := 0
	for cycle := 0; ; cycle++ {
		key := string(bytes.Join(grid, nil))
		if start, exists := seen[key]; exists {
			loopLength := cycle - start
			part2Res = loads[start+(totalCycles-start)%loopLength]
			break
		}
		seen[key] = cycle
		loads = append(loads, totalLoad(grid))
		grid = spinCycle(grid)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
