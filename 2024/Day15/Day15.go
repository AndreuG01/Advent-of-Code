package main

import (
	"fmt"
	"os"
	"slices"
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

const wall, empty = -2, -1

// Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
func simulate(grid []string, movements string, width int) int {
	// cells[x][y] is a wall, empty, or the index of the box on it
	cells := make([][]int, len(grid))
	for x := range cells {
		cells[x] = make([]int, len(grid[0])*width)
		for y := range cells[x] {
			cells[x][y] = empty
		}
	}
	var boxes [][][2]int
	currX, currY := 0, 0
	for x, row := range grid {
		for y := range row {
			switch row[y] {
			case '@':
				currX, currY = x, y*width
			case '#':
				for i := 0; i < width; i++ {
					cells[x][y*width+i] = wall
				}
			case 'O':
				var positions [][2]int
				for i := 0; i < width; i++ {
					positions = append(positions, [2]int{x, y*width + i})
					cells[x][y*width+i] = len(boxes)
				}
				boxes = append(boxes, positions)
			}
		}
	}

	offsets := map[rune][2]int{'<': {0, -1}, '^': {-1, 0}, '>': {0, 1}, 'v': {1, 0}}
	for _, direction := range movements {
		dx, dy := offsets[direction][0], offsets[direction][1]
		newX, newY := currX+dx, currY+dy
		if cells[newX][newY] == wall {
			continue
		}

		// Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
		canMove := true
		var updateBoxes []int
		if cells[newX][newY] != empty {
			updateBoxes = append(updateBoxes, cells[newX][newY])
		}
		for i := 0; i < len(updateBoxes) && canMove; i++ {
			for _, pos := range boxes[updateBoxes[i]] {
				touching := cells[pos[0]+dx][pos[1]+dy]
				if touching == wall {
					canMove = false
				} else if touching != empty && !slices.Contains(updateBoxes, touching) {
					updateBoxes = append(updateBoxes, touching)
				}
			}
		}
		if !canMove {
			continue
		}

		for _, idx := range updateBoxes {
			for _, pos := range boxes[idx] {
				cells[pos[0]][pos[1]] = empty
			}
		}
		for _, idx := range updateBoxes {
			for i := range boxes[idx] {
				boxes[idx][i][0] += dx
				boxes[idx][i][1] += dy
				cells[boxes[idx][i][0]][boxes[idx][i][1]] = idx
			}
		}
		currX, currY = newX, newY
	}

	res := 0
	for _, box := range boxes {
		res += box[0][0]*100 + box[0][1]
	}
	return res
}

func main() {
	fileContent := readLines(os.Args[1])

	var grid []string
	movements := ""
	readingGrid := true
	for _, line := range fileContent {
		if line == "" {
			readingGrid = false
		} else if readingGrid {
			grid = append(grid, line)
		} else {
			movements += line
		}
	}

	fmt.Printf("Part 1 res: %d\n", simulate(grid, movements, 1))
	fmt.Printf("Part 2 res: %d\n", simulate(grid, movements, 2))
}
