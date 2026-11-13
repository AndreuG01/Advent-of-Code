package main

import (
	"fmt"
	"os"
	"strings"
)

type cube [4]int

func boot(fileContent string, dimensions int) int {
	// Only the active cubes are stored, because the grid is infinite
	active := map[cube]bool{}
	for y, line := range strings.Split(fileContent, "\n") {
		for x, char := range line {
			if char == '#' {
				active[cube{x, y, 0, 0}] = true
			}
		}
	}

	// A dimension that is not used only has the offset 0
	last := []int{1, 1, 1, 1}
	if dimensions == 3 {
		last[3] = 0
	}
	offsets := []cube{}
	for a := -1; a <= last[0]; a++ {
		for b := -1; b <= last[1]; b++ {
			for c := -1; c <= last[2]; c++ {
				for d := -last[3]; d <= last[3]; d++ {
					if a != 0 || b != 0 || c != 0 || d != 0 {
						offsets = append(offsets, cube{a, b, c, d})
					}
				}
			}
		}
	}

	for i := 0; i < 6; i++ {
		// Every active cube adds 1 to all its neighbours
		counts := map[cube]int{}
		for current := range active {
			for _, offset := range offsets {
				neighbour := cube{}
				for j := range neighbour {
					neighbour[j] = current[j] + offset[j]
				}
				counts[neighbour]++
			}
		}
		newActive := map[cube]bool{}
		for current, count := range counts {
			if count == 3 || (count == 2 && active[current]) {
				newActive[current] = true
			}
		}
		active = newActive
	}

	return len(active)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := boot(fileContent, 3)
	part2Res := boot(fileContent, 4)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
