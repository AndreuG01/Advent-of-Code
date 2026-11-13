package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

type point struct{ x, y int }

var grid []string

func distancesFrom(start point) map[point]int {
	steps := map[point]int{start: 0}
	queue := []point{start}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		x, y := current.x, current.y
		for _, next := range []point{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}} {
			if _, seen := steps[next]; grid[next.y][next.x] != '#' && !seen {
				steps[next] = steps[current] + 1
				queue = append(queue, next)
			}
		}
	}
	return steps
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	grid = strings.Split(strings.TrimSpace(string(data)), "\n")

	locations := map[byte]point{}
	for y, line := range grid {
		for x := 0; x < len(line); x++ {
			if line[x] >= '0' && line[x] <= '9' {
				locations[line[x]] = point{x, y}
			}
		}
	}

	// Walk the maze once per location, and the rest is the travelling salesman
	// problem with only a few places
	distances := map[[2]byte]int{}
	for name, position := range locations {
		steps := distancesFrom(position)
		for other, otherPosition := range locations {
			distances[[2]byte{name, other}] = steps[otherPosition]
		}
	}

	others := []byte{}
	for name := range locations {
		if name != '0' {
			others = append(others, name)
		}
	}
	sort.Slice(others, func(i, j int) bool { return others[i] < others[j] })

	part1Res := -1
	part2Res := -1

	// Tries every order of the places left, from the place we are in
	var visit func(current byte, length int, used int)
	visit = func(current byte, length int, used int) {
		if used == len(others) {
			if part1Res == -1 || length < part1Res {
				part1Res = length
			}
			total := length + distances[[2]byte{current, '0'}]
			if part2Res == -1 || total < part2Res {
				part2Res = total
			}
			return
		}
		for i := used; i < len(others); i++ {
			others[used], others[i] = others[i], others[used]
			next := others[used]
			visit(next, length+distances[[2]byte{current, next}], used+1)
			others[used], others[i] = others[i], others[used]
		}
	}
	visit('0', 0, 0)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
