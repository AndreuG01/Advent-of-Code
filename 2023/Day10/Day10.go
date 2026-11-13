package main

import (
	"fmt"
	"os"
	"strings"
)

type Pos struct {
	row, col int
}

func (pos Pos) add(other Pos) Pos {
	return Pos{pos.row + other.row, pos.col + other.col}
}

func (pos Pos) opposite() Pos {
	return Pos{-pos.row, -pos.col}
}

// The (row, column) movements of each pipe
func pipeEnds(tile byte) []Pos {
	switch tile {
	case '|':
		return []Pos{{-1, 0}, {1, 0}}
	case '-':
		return []Pos{{0, -1}, {0, 1}}
	case 'L':
		return []Pos{{-1, 0}, {0, 1}}
	case 'J':
		return []Pos{{-1, 0}, {0, -1}}
	case '7':
		return []Pos{{1, 0}, {0, -1}}
	case 'F':
		return []Pos{{1, 0}, {0, 1}}
	}
	return []Pos{}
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

	// A neighbour is part of the loop if one of its ends points back to S
	direction := Pos{}
search:
	for _, candidate := range []Pos{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
		next := start.add(candidate)
		if next.row < 0 || next.row >= numRows || next.col < 0 || next.col >= numCols {
			continue
		}
		for _, end := range pipeEnds(fileContent[next.row][next.col]) {
			if end == candidate.opposite() {
				direction = candidate
				break search
			}
		}
	}

	// Walk the loop until we are back at S
	pathLoop := []Pos{start}
	pos := start.add(direction)
	for pos != start {
		pathLoop = append(pathLoop, pos)
		ends := pipeEnds(fileContent[pos.row][pos.col])
		// Leave through the end we did not come from
		if ends[0] == direction.opposite() {
			direction = ends[1]
		} else {
			direction = ends[0]
		}
		pos = pos.add(direction)
	}

	length := len(pathLoop)
	part1Res := length / 2

	// Shoelace formula for the area of the loop, and Pick's theorem to go from the
	// area to the number of tiles inside it
	area := 0
	for i := range pathLoop {
		a := pathLoop[i]
		b := pathLoop[(i+1)%length]
		area += a.row*b.col - b.row*a.col
	}
	if area < 0 {
		area = -area
	}
	part2Res := area/2 - length/2 + 1

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
