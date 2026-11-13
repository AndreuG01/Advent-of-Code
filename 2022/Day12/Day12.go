package main

import (
	"fmt"
	"os"
	"strings"
)

type Point struct{ i, j int }

type Step struct {
	point Point
	cost  int
}

var grid []string

func height(char byte) int {
	if char == 'S' {
		return 'a'
	}
	if char == 'E' {
		return 'z'
	}
	return int(char)
}

// shortestPath is a breadth first search. It goes backwards from the end, so both parts can start
// from E: going from a to b backwards is a forwards step from b to a
func shortestPath(start Point, goals map[Point]bool) int {
	visited := map[Point]bool{start: true}
	queue := []Step{{start, 0}}
	for len(queue) > 0 {
		curr := queue[0]
		queue = queue[1:]
		if goals[curr.point] {
			return curr.cost
		}
		i, j := curr.point.i, curr.point.j
		for _, next := range []Point{{i + 1, j}, {i - 1, j}, {i, j + 1}, {i, j - 1}} {
			if next.i >= 0 && next.i < len(grid) && next.j >= 0 && next.j < len(grid[0]) && !visited[next] {
				if height(grid[i][j]) <= height(grid[next.i][next.j])+1 {
					visited[next] = true
					queue = append(queue, Step{next, curr.cost + 1})
				}
			}
		}
	}
	return -1
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	grid = strings.Split(strings.TrimSpace(string(data)), "\n")

	var start, end Point
	lowest := map[Point]bool{}
	for i := range grid {
		for j := range grid[i] {
			if grid[i][j] == 'S' {
				start = Point{i, j}
			}
			if grid[i][j] == 'E' {
				end = Point{i, j}
			}
			if height(grid[i][j]) == 'a' {
				lowest[Point{i, j}] = true
			}
		}
	}

	part1Res := shortestPath(end, map[Point]bool{start: true})
	part2Res := shortestPath(end, lowest)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
