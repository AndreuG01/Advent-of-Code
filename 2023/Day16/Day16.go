package main

import (
	"fmt"
	"os"
	"strings"
)

type Direction struct {
	row, col int
}

type Beam struct {
	row, col  int
	direction Direction
}

func nextDirections(tile byte, direction Direction) []Direction {
	switch {
	case tile == '/':
		return []Direction{{-direction.col, -direction.row}}
	case tile == '\\':
		return []Direction{{direction.col, direction.row}}
	case tile == '|' && direction.col != 0:
		return []Direction{{-1, 0}, {1, 0}}
	case tile == '-' && direction.row != 0:
		return []Direction{{0, -1}, {0, 1}}
	}
	return []Direction{direction}
}

// Bit of a direction in the seen grid
func directionBit(direction Direction) byte {
	switch {
	case direction.row == -1:
		return 1
	case direction.row == 1:
		return 2
	case direction.col == -1:
		return 4
	}
	return 8
}

func energized(grid []string, startRow, startCol int, startDirection Direction) int {
	numRows := len(grid)
	numCols := len(grid[0])
	seen := make([]byte, numRows*numCols)
	beams := []Beam{{startRow, startCol, startDirection}}

	for len(beams) > 0 {
		beam := beams[len(beams)-1]
		beams = beams[:len(beams)-1]
		if beam.row < 0 || beam.row >= numRows || beam.col < 0 || beam.col >= numCols {
			continue
		}
		bit := directionBit(beam.direction)
		if seen[beam.row*numCols+beam.col]&bit != 0 {
			continue
		}
		seen[beam.row*numCols+beam.col] |= bit
		for _, newDirection := range nextDirections(grid[beam.row][beam.col], beam.direction) {
			beams = append(beams, Beam{beam.row + newDirection.row, beam.col + newDirection.col, newDirection})
		}
	}

	res := 0
	for _, tile := range seen {
		if tile != 0 {
			res++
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

	numRows := len(fileContent)
	numCols := len(fileContent[0])

	part1Res := energized(fileContent, 0, 0, Direction{0, 1})

	// Part 2: the beam can enter from any edge tile, heading away from that edge
	part2Res := 0
	for row := 0; row < numRows; row++ {
		part2Res = max(part2Res, energized(fileContent, row, 0, Direction{0, 1}))
		part2Res = max(part2Res, energized(fileContent, row, numCols-1, Direction{0, -1}))
	}
	for col := 0; col < numCols; col++ {
		part2Res = max(part2Res, energized(fileContent, 0, col, Direction{1, 0}))
		part2Res = max(part2Res, energized(fileContent, numRows-1, col, Direction{-1, 0}))
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
