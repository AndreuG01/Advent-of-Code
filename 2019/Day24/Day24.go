package main

import (
	"fmt"
	"os"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

type Bug struct {
	x, y, level int
}

func flatNeighbours(bug Bug) []Bug {
	cells := []Bug{}
	for _, cell := range []Bug{{bug.x + 1, bug.y, bug.level}, {bug.x - 1, bug.y, bug.level}, {bug.x, bug.y + 1, bug.level}, {bug.x, bug.y - 1, bug.level}} {
		if 0 <= cell.x && cell.x < 5 && 0 <= cell.y && cell.y < 5 {
			cells = append(cells, cell)
		}
	}
	return cells
}

func recursiveNeighbours(bug Bug) []Bug {
	cells := []Bug{}
	for _, move := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
		dx, dy := move[0], move[1]
		nx, ny := bug.x+dx, bug.y+dy
		if nx < 0 || nx > 4 || ny < 0 || ny > 4 {
			// Out of this grid: the tile next to the centre, one level up
			cells = append(cells, Bug{2 + dx, 2 + dy, bug.level - 1})
		} else if nx == 2 && ny == 2 {
			// Into the centre: the whole facing edge, one level down
			for i := 0; i < 5; i++ {
				switch {
				case dx == 1:
					cells = append(cells, Bug{0, i, bug.level + 1})
				case dx == -1:
					cells = append(cells, Bug{4, i, bug.level + 1})
				case dy == 1:
					cells = append(cells, Bug{i, 0, bug.level + 1})
				default:
					cells = append(cells, Bug{i, 4, bug.level + 1})
				}
			}
		} else {
			cells = append(cells, Bug{nx, ny, bug.level})
		}
	}
	return cells
}

func step(bugs map[Bug]bool, neighbours func(Bug) []Bug) map[Bug]bool {
	counts := map[Bug]int{}
	for bug := range bugs {
		for _, cell := range neighbours(bug) {
			counts[cell]++
		}
	}
	newBugs := map[Bug]bool{}
	for cell, count := range counts {
		if count == 1 || (count == 2 && !bugs[cell]) {
			newBugs[cell] = true
		}
	}
	return newBugs
}

func biodiversity(bugs map[Bug]bool) int {
	total := 0
	for bug := range bugs {
		total += 1 << (bug.y*5 + bug.x)
	}
	return total
}

func main() {
	fileContent := readInput(os.Args[1])

	bugs := map[Bug]bool{}
	for y, line := range strings.Split(fileContent, "\n") {
		for x, char := range line {
			if char == '#' {
				bugs[Bug{x, y, 0}] = true
			}
		}
	}

	seen := map[int]bool{}
	state := bugs
	for !seen[biodiversity(state)] {
		seen[biodiversity(state)] = true
		state = step(state, flatNeighbours)
	}
	part1Res := biodiversity(state)

	state = map[Bug]bool{}
	for bug := range bugs {
		if bug.x != 2 || bug.y != 2 {
			state[bug] = true
		}
	}
	for i := 0; i < 200; i++ {
		state = step(state, recursiveNeighbours)
	}
	part2Res := len(state)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
