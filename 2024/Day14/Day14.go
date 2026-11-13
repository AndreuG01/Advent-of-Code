package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

type Pos [2]int

var numRows, numCols int

func printGrid(positions []Pos) {
	posDict := map[Pos]int{}
	for _, pos := range positions {
		posDict[pos]++
	}
	for x := 0; x < numRows; x++ {
		var row strings.Builder
		for y := 0; y < numCols; y++ {
			if count, found := posDict[Pos{x, y}]; found {
				row.WriteString(strconv.Itoa(count))
			} else {
				row.WriteString(".")
			}
		}
		fmt.Println(row.String())
	}
}

func part1(finalPositions []Pos) int {
	first, second, third, fourth := 0, 0, 0, 0
	for _, pos := range finalPositions {
		x, y := pos[0], pos[1]
		if x < numRows/2 && y < numCols/2 {
			first++
		}
		if x > numRows/2 && y < numCols/2 {
			second++
		}
		if x < numRows/2 && y > numCols/2 {
			third++
		}
		if x > numRows/2 && y > numCols/2 {
			fourth++
		}
	}
	return first * second * third * fourth
}

func getConnectedComponents(positions []Pos) int {
	grid := make([][]int, numRows)
	for r := range grid {
		grid[r] = make([]int, numCols)
	}
	for _, pos := range positions {
		grid[pos[0]][pos[1]] = 1
	}

	count := 0
	for _, start := range positions {
		if grid[start[0]][start[1]] != 1 {
			continue
		}
		count++
		// Visited cells are marked with a 2
		queue := []Pos{start}
		grid[start[0]][start[1]] = 2
		for len(queue) > 0 {
			curr := queue[len(queue)-1]
			queue = queue[:len(queue)-1]
			for _, offset := range []Pos{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
				nr, nc := curr[0]+offset[0], curr[1]+offset[1]
				if nr >= 0 && nr < numRows && nc >= 0 && nc < numCols && grid[nr][nc] == 1 {
					grid[nr][nc] = 2
					queue = append(queue, Pos{nr, nc})
				}
			}
		}
	}
	return count
}

func main() {
	fileContent := readLines(os.Args[1])

	var positions, velocities []Pos
	for _, line := range fileContent {
		var x, y, vx, vy int
		fmt.Sscanf(line, "p=%d,%d v=%d,%d", &y, &x, &vy, &vx)
		positions = append(positions, Pos{x, y})
		velocities = append(velocities, Pos{vx, vy})
		numRows = max(numRows, x+1)
		numCols = max(numCols, y+1)
	}

	numSteps := 10000
	part1Res := 0
	part2Res := 0
	var part2Positions []Pos
	for i := 0; i < numSteps; i++ {
		for robot := range positions {
			positions[robot][0] = ((positions[robot][0]+velocities[robot][0])%numRows + numRows) % numRows
			positions[robot][1] = ((positions[robot][1]+velocities[robot][1])%numCols + numCols) % numCols
		}
		if i == 99 {
			part1Res = part1(positions)
		}
		if getConnectedComponents(positions) <= 300 { // 300 found by trial and error
			part2Res = i + 1
			part2Positions = positions
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	printGrid(part2Positions)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
