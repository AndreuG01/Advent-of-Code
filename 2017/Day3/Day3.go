package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func main() {
	target, _ := strconv.Atoi(readInput())

	part1Res := 0
	part2Res := 0

	// Square n is the last one of ring r when n = (2r + 1)^2
	ring := 0
	for (2*ring+1)*(2*ring+1) < target {
		ring++
	}

	if ring > 0 {
		// Within a ring, the distance to the middle of a side repeats every 2r squares
		side := 2 * ring
		offset := (target - (2*ring-1)*(2*ring-1) - ring) % side
		if offset < 0 {
			offset += side
		}
		part1Res = ring + min(offset, side-offset)
	}

	// Walk the spiral: the side length grows by one every two turns
	values := map[[2]int]int{{0, 0}: 1}
	x, y := 0, 0
	dx, dy := 1, 0
	side := 1
	for part2Res <= target {
		for turn := 0; turn < 2; turn++ {
			for step := 0; step < side; step++ {
				x += dx
				y += dy
				total := 0
				for i := -1; i <= 1; i++ {
					for j := -1; j <= 1; j++ {
						total += values[[2]int{x + i, y + j}]
					}
				}
				values[[2]int{x, y}] = total
				if total > target && part2Res <= target {
					part2Res = total
				}
			}
			dx, dy = -dy, dx
		}
		side++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
