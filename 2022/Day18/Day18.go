package main

import (
	"fmt"
	"os"
	"strings"
)

type Cube [3]int

var moves = []Cube{{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}}

func neighbors(cube Cube) []Cube {
	res := []Cube{}
	for _, move := range moves {
		res = append(res, Cube{cube[0] + move[0], cube[1] + move[1], cube[2] + move[2]})
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	cubes := map[Cube]bool{}
	lowest, highest := 1<<30, -(1 << 30)
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		var cube Cube
		fmt.Sscanf(line, "%d,%d,%d", &cube[0], &cube[1], &cube[2])
		cubes[cube] = true
		for _, value := range cube {
			lowest = min(lowest, value-1)
			highest = max(highest, value+1)
		}
	}

	part1Res := 0
	for cube := range cubes {
		for _, side := range neighbors(cube) {
			if !cubes[side] {
				part1Res++
			}
		}
	}

	// Part 2: flood the air from outside the droplet, counting each time the water touches lava
	part2Res := 0
	start := Cube{lowest, lowest, lowest}
	water := map[Cube]bool{start: true}
	pending := []Cube{start}
	for len(pending) > 0 {
		curr := pending[0]
		pending = pending[1:]
		for _, side := range neighbors(curr) {
			inside := true
			for _, value := range side {
				if value < lowest || value > highest {
					inside = false
				}
			}
			if !inside {
				continue
			}
			if cubes[side] {
				part2Res++
			} else if !water[side] {
				water[side] = true
				pending = append(pending, side)
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
