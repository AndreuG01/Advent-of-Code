package main

import (
	"fmt"
	"os"
	"strings"
)

var grid []string
var rows, cols int
var directions = [][2]int{{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}}

func inside(row int, col int) bool {
	return 0 <= row && row < rows && 0 <= col && col < cols
}

func adjacentSeats(row int, col int) []int {
	res := []int{}
	for _, d := range directions {
		r, c := row+d[0], col+d[1]
		if inside(r, c) && grid[r][c] != '.' {
			res = append(res, r*cols+c)
		}
	}
	return res
}

func visibleSeats(row int, col int) []int {
	res := []int{}
	for _, d := range directions {
		r, c := row+d[0], col+d[1]
		for inside(r, c) {
			if grid[r][c] != '.' {
				res = append(res, r*cols+c)
				break
			}
			r += d[0]
			c += d[1]
		}
	}
	return res
}

func simulate(neighboursOf func(int, int) []int, tolerance int) int {
	// The neighbours of a seat never change, so they are found only once
	seats := []int{}
	neighbours := make([][]int, rows*cols)
	for row := 0; row < rows; row++ {
		for col := 0; col < cols; col++ {
			if grid[row][col] != '.' {
				seats = append(seats, row*cols+col)
				neighbours[row*cols+col] = neighboursOf(row, col)
			}
		}
	}

	occupied := make([]bool, rows*cols)
	for {
		newOccupied := make([]bool, rows*cols)
		changed := false
		total := 0
		for _, seat := range seats {
			count := 0
			for _, other := range neighbours[seat] {
				if occupied[other] {
					count++
				}
			}
			newOccupied[seat] = (!occupied[seat] && count == 0) || (occupied[seat] && count < tolerance)
			if newOccupied[seat] != occupied[seat] {
				changed = true
			}
			if newOccupied[seat] {
				total++
			}
		}
		if !changed {
			return total
		}
		occupied = newOccupied
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	grid = strings.Split(fileContent, "\n")
	rows, cols = len(grid), len(grid[0])

	part1Res := simulate(adjacentSeats, 4)
	part2Res := simulate(visibleSeats, 5)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
