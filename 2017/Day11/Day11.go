package main

import (
	"fmt"
	"os"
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

// Axial coordinates for a hex grid
var moves = map[string][2]int{
	"n": {0, -1}, "ne": {1, -1}, "se": {1, 0}, "s": {0, 1}, "sw": {-1, 1}, "nw": {-1, 0},
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func distance(q int, r int) int {
	return (abs(q) + abs(r) + abs(q+r)) / 2
}

func main() {
	fileContent := readInput()

	part2Res := 0

	q := 0
	r := 0
	for _, step := range strings.Split(fileContent, ",") {
		q += moves[step][0]
		r += moves[step][1]
		part2Res = max(part2Res, distance(q, r))
	}

	part1Res := distance(q, r)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
