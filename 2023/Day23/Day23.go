package main

import (
	"fmt"
	"os"
	"strings"
)

type Pos struct {
	row, col int
}

type Edge struct {
	junction, length int
}

var allDirections = []Pos{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}

func neighbours(grid []string, pos Pos, useSlopes bool) []Pos {
	directions := allDirections
	if useSlopes {
		switch grid[pos.row][pos.col] {
		case '^':
			directions = []Pos{{-1, 0}}
		case 'v':
			directions = []Pos{{1, 0}}
		case '<':
			directions = []Pos{{0, -1}}
		case '>':
			directions = []Pos{{0, 1}}
		}
	}

	res := []Pos{}
	for _, direction := range directions {
		newRow, newCol := pos.row+direction.row, pos.col+direction.col
		if 0 <= newRow && newRow < len(grid) && 0 <= newCol && newCol < len(grid[0]) && grid[newRow][newCol] != '#' {
			res = append(res, Pos{newRow, newCol})
		}
	}
	return res
}

// The map is made of long corridors: keep only the junctions and the length of the
// corridors between them. The start is junction 0 and the end is junction 1
func buildGraph(grid []string, start, end Pos, useSlopes bool) [][]Edge {
	junctions := []Pos{start, end}
	for row := range grid {
		for col := range grid[0] {
			pos := Pos{row, col}
			if grid[row][col] != '#' && len(neighbours(grid, pos, false)) > 2 {
				junctions = append(junctions, pos)
			}
		}
	}

	ids := map[Pos]int{}
	for i, pos := range junctions {
		ids[pos] = i
	}

	graph := make([][]Edge, len(junctions))
	for i, junction := range junctions {
		for _, first := range neighbours(grid, junction, useSlopes) {
			previous, pos, length := junction, first, 1
			blocked := false
			for {
				if _, isJunction := ids[pos]; isJunction {
					break
				}
				options := []Pos{}
				for _, option := range neighbours(grid, pos, useSlopes) {
					if option != previous {
						options = append(options, option)
					}
				}
				if len(options) == 0 {
					blocked = true // A slope going against us
					break
				}
				previous = pos
				pos = options[0]
				length++
			}
			if !blocked {
				graph[i] = append(graph[i], Edge{ids[pos], length})
			}
		}
	}
	return graph
}

// Returns -1 when the end can't be reached from pos
func search(graph [][]Edge, pos int, visited []bool) int {
	if pos == 1 {
		return 0
	}
	best := -1
	visited[pos] = true
	for _, edge := range graph[pos] {
		if !visited[edge.junction] {
			if res := search(graph, edge.junction, visited); res >= 0 {
				best = max(best, res+edge.length)
			}
		}
	}
	visited[pos] = false
	return best
}

func longestHike(graph [][]Edge) int {
	return search(graph, 0, make([]bool, len(graph)))
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	last := len(fileContent) - 1
	start := Pos{0, strings.IndexByte(fileContent[0], '.')}
	end := Pos{last, strings.IndexByte(fileContent[last], '.')}

	fmt.Printf("Part 1 res: %d\n", longestHike(buildGraph(fileContent, start, end, true)))
	fmt.Printf("Part 2 res: %d\n", longestHike(buildGraph(fileContent, start, end, false)))
}
