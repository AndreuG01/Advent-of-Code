package main

import (
	"fmt"
	"os"
	"strings"
)

type Position struct{ row, column int }

var valley []string
var rows, columns int

func mod(a, b int) int {
	return ((a % b) + b) % b
}

func isFree(row, column, time int) bool {
	// The blizzards never change, so look back in the map instead of moving them
	if row < 0 || row >= rows || valley[row][column] == '#' {
		return false
	}
	if row == 0 || row == rows-1 {
		return true // the blizzards never reach the entrance and the exit
	}

	height := rows - 2
	width := columns - 2
	r := row - 1
	c := column - 1
	if valley[row][1+mod(c-time, width)] == '>' {
		return false
	}
	if valley[row][1+mod(c+time, width)] == '<' {
		return false
	}
	if valley[1+mod(r-time, height)][column] == 'v' {
		return false
	}
	if valley[1+mod(r+time, height)][column] == '^' {
		return false
	}
	return true
}

// travel is a breadth first search, minute by minute. Returns the minute of arrival.
func travel(start, goal Position, time int) int {
	positions := map[Position]bool{start: true}
	moves := []Position{{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}}
	for {
		time++
		nextPositions := map[Position]bool{}
		for position := range positions {
			for _, move := range moves {
				next := Position{position.row + move.row, position.column + move.column}
				if isFree(next.row, next.column, time) {
					nextPositions[next] = true
				}
			}
		}
		if nextPositions[goal] {
			return time
		}
		positions = nextPositions
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	valley = strings.Split(strings.TrimSpace(string(data)), "\n")
	rows = len(valley)
	columns = len(valley[0])

	start := Position{0, strings.IndexByte(valley[0], '.')}
	goal := Position{rows - 1, strings.IndexByte(valley[rows-1], '.')}

	part1Res := travel(start, goal, 0)
	back := travel(goal, start, part1Res)
	part2Res := travel(start, goal, back)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
