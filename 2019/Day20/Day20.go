package main

import (
	"fmt"
	"os"
	"strings"
)

type Cell [2]int

type Portal struct {
	target Cell
	change int
}

type State struct {
	cell  Cell
	level int
}

type Step struct {
	state State
	steps int
}

var grid []string
var width, height int
var portals = map[Cell]Portal{}
var start, end Cell

func isUpper(char byte) bool { return 'A' <= char && char <= 'Z' }

func isOuter(cell Cell) bool {
	x, y := cell[0], cell[1]
	return x == 2 || y == 2 || x == width-3 || y == height-3
}

func shortestPath(recursive bool) int {
	first := State{start, 0}
	queue := []Step{{first, 0}}
	seen := map[State]bool{first: true}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		cell, level := current.state.cell, current.state.level
		if cell == end && level == 0 {
			return current.steps
		}
		x, y := cell[0], cell[1]
		moves := []State{}
		for _, next := range []Cell{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}} {
			if grid[next[1]][next[0]] == '.' {
				moves = append(moves, State{next, level})
			}
		}
		if portal, found := portals[cell]; found {
			if !recursive {
				moves = append(moves, State{portal.target, 0})
			} else if 0 <= level+portal.change && level+portal.change <= len(portals) {
				moves = append(moves, State{portal.target, level + portal.change})
			}
		}
		for _, state := range moves {
			if !seen[state] {
				seen[state] = true
				queue = append(queue, Step{state, current.steps + 1})
			}
		}
	}
	return 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	// Not trimmed on the left: the first lines start with spaces that matter
	lines := strings.Split(strings.TrimRight(string(data), "\n"), "\n")

	height = len(lines)
	for _, line := range lines {
		width = max(width, len(line))
	}
	for _, line := range lines {
		grid = append(grid, line+strings.Repeat(" ", width-len(line)))
	}

	// labels[name] = the open cells next to that label
	labels := map[string][]Cell{}
	names := []string{}
	for y := 0; y < height; y++ {
		for x := 0; x < width; x++ {
			if !isUpper(grid[y][x]) {
				continue
			}
			// Each label is read once, from its first letter
			var name string
			var cell Cell
			if x+1 < width && isUpper(grid[y][x+1]) {
				name = grid[y][x : x+2]
				cell = Cell{x - 1, y}
				if x+2 < width && grid[y][x+2] == '.' {
					cell = Cell{x + 2, y}
				}
			} else if y+1 < height && isUpper(grid[y+1][x]) {
				name = string([]byte{grid[y][x], grid[y+1][x]})
				cell = Cell{x, y - 1}
				if y+2 < height && grid[y+2][x] == '.' {
					cell = Cell{x, y + 2}
				}
			} else {
				continue
			}
			if _, found := labels[name]; !found {
				names = append(names, name)
			}
			labels[name] = append(labels[name], cell)
		}
	}

	// portals[cell] = where it leads, and how the level changes
	levelChange := func(cell Cell) int {
		if isOuter(cell) {
			return -1
		}
		return 1
	}
	for _, name := range names {
		cells := labels[name]
		if len(cells) == 2 {
			portals[cells[0]] = Portal{cells[1], levelChange(cells[0])}
			portals[cells[1]] = Portal{cells[0], levelChange(cells[1])}
		}
	}

	start = labels["AA"][0]
	end = labels["ZZ"][0]

	part1Res := shortestPath(false)
	part2Res := shortestPath(true)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
