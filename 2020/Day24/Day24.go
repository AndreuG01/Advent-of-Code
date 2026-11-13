package main

import (
	"fmt"
	"os"
	"strings"
)

type tile [2]int

// Hexagons fit in a normal grid if ne and sw are diagonals of it
var directions = map[string]tile{"e": {1, 0}, "w": {-1, 0}, "ne": {1, -1}, "nw": {0, -1}, "se": {0, 1}, "sw": {-1, 1}}

func findTile(line string) tile {
	x, y := 0, 0
	i := 0
	for i < len(line) {
		// n and s always go with the next letter
		length := 1
		if line[i] == 'n' || line[i] == 's' {
			length = 2
		}
		step := directions[line[i:i+length]]
		x += step[0]
		y += step[1]
		i += length
	}
	return tile{x, y}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	black := map[tile]bool{}
	for _, line := range strings.Split(fileContent, "\n") {
		found := findTile(line)
		if black[found] { // flips the tile
			delete(black, found)
		} else {
			black[found] = true
		}
	}

	part1Res := len(black)

	// Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
	for i := 0; i < 100; i++ {
		counts := map[tile]int{}
		for current := range black {
			for _, step := range directions {
				counts[tile{current[0] + step[0], current[1] + step[1]}]++
			}
		}
		newBlack := map[tile]bool{}
		for current, count := range counts {
			if count == 2 || (count == 1 && black[current]) {
				newBlack[current] = true
			}
		}
		black = newBlack
	}

	part2Res := len(black)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
