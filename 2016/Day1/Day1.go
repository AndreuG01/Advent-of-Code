package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func abs(n int) int {
	if n < 0 {
		return -n
	}
	return n
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	// North, east, south, west: turning right moves one place forward in this list
	directions := [][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}

	x, y, facing := 0, 0, 0
	visited := map[[2]int]bool{{0, 0}: true}
	for _, instruction := range strings.Split(fileContent, ", ") {
		blocks, _ := strconv.Atoi(instruction[1:])
		if instruction[0] == 'R' {
			facing = (facing + 1) % 4
		} else {
			facing = (facing + 3) % 4
		}
		dx, dy := directions[facing][0], directions[facing][1]
		// Walk block by block: part 2 also counts the corners we only pass through
		for i := 0; i < blocks; i++ {
			x += dx
			y += dy
			if visited[[2]int{x, y}] && part2Res == 0 {
				part2Res = abs(x) + abs(y)
			}
			visited[[2]int{x, y}] = true
		}
	}

	part1Res = abs(x) + abs(y)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
