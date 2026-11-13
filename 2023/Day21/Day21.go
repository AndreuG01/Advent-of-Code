package main

import (
	"fmt"
	"os"
	"strings"
)

type Pos struct {
	row, col int
}

var directions = []Pos{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}

func euclid(value, size int) int {
	return (value%size + size) % size
}

// The map repeats forever, and the frontier grows in a regular way: the plots
// reachable every two map widths follow a quadratic. Walks until the second
// differences settle, then extends the sequence up to the target
func infiniteCounts(grid []string, start Pos, target int) int {
	numRows := len(grid)
	numCols := len(grid[0])
	period := 2 * numRows
	remainder := target % period

	visited := map[Pos]bool{start: true}
	frontier := []Pos{start}
	reached := [2]int{1, 0} // Plots first reached at an even and at an odd number of steps
	values := []int{}
	for step := 0; ; {
		if step%period == remainder {
			values = append(values, reached[step%2])
			if step == target {
				return values[len(values)-1]
			}
			if len(values) >= 5 {
				firstDiffs := make([]int, len(values)-1)
				for i := range firstDiffs {
					firstDiffs[i] = values[i+1] - values[i]
				}
				secondDiffs := make([]int, len(firstDiffs)-1)
				for i := range secondDiffs {
					secondDiffs[i] = firstDiffs[i+1] - firstDiffs[i]
				}
				last := len(secondDiffs) - 1
				if secondDiffs[last] == secondDiffs[last-1] && secondDiffs[last] == secondDiffs[last-2] {
					remaining := (target - step) / period
					return values[len(values)-1] + remaining*firstDiffs[len(firstDiffs)-1] +
						secondDiffs[last]*remaining*(remaining+1)/2
				}
			}
		}

		step++
		newFrontier := []Pos{}
		for _, pos := range frontier {
			for _, direction := range directions {
				newPos := Pos{pos.row + direction.row, pos.col + direction.col}
				tile := grid[euclid(newPos.row, numRows)][euclid(newPos.col, numCols)]
				if tile != '#' && !visited[newPos] {
					visited[newPos] = true
					newFrontier = append(newFrontier, newPos)
				}
			}
		}
		reached[step%2] += len(newFrontier)
		frontier = newFrontier
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	numRows := len(fileContent)
	numCols := len(fileContent[0])

	start := Pos{}
	for i, line := range fileContent {
		if col := strings.IndexByte(line, 'S'); col >= 0 {
			start = Pos{i, col}
		}
	}

	// The example asks for 6 steps instead of 64
	example := strings.Contains(os.Args[1], "example")
	steps := 64
	if example {
		steps = 6
	}

	reachable := map[Pos]bool{start: true}
	for i := 0; i < steps; i++ {
		newReachable := map[Pos]bool{}
		for pos := range reachable {
			for _, direction := range directions {
				newRow, newCol := pos.row+direction.row, pos.col+direction.col
				if 0 <= newRow && newRow < numRows && 0 <= newCol && newCol < numCols && fileContent[newRow][newCol] != '#' {
					newReachable[Pos{newRow, newCol}] = true
				}
			}
		}
		reachable = newReachable
	}

	part1Res := len(reachable)

	// The example gives the result for 5000 steps
	target := 26501365
	if example {
		target = 5000
	}
	part2Res := infiniteCounts(fileContent, start, target)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
