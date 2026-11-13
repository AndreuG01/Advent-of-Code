package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	directions := map[byte][2]int{'N': {0, -1}, 'S': {0, 1}, 'E': {1, 0}, 'W': {-1, 0}}

	// Walk the regex once. distances[room] = fewest doors from the start
	distances := map[[2]int]int{{0, 0}: 0}
	positions := [][2]int{} // where each open group started
	room := [2]int{0, 0}
	for _, char := range []byte(fileContent[1 : len(fileContent)-1]) {
		if char == '(' {
			positions = append(positions, room)
		} else if char == ')' {
			room = positions[len(positions)-1]
			positions = positions[:len(positions)-1]
		} else if char == '|' {
			room = positions[len(positions)-1]
		} else {
			direction := directions[char]
			doors := distances[room] + 1
			room = [2]int{room[0] + direction[0], room[1] + direction[1]}
			if known, seen := distances[room]; !seen || doors < known {
				distances[room] = doors
			}
		}
	}

	for _, doors := range distances {
		part1Res = max(part1Res, doors)
		if doors >= 1000 {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
