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

func caught(depth int, scanRange int, delay int) bool {
	// A scanner is back at the top every 2 * (range - 1) picoseconds
	return (depth+delay)%(2*(scanRange-1)) == 0
}

func main() {
	fileContent := readInput()

	part1Res := 0
	part2Res := 0

	layers := [][2]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		sides := strings.Split(line, ": ")
		depth, _ := strconv.Atoi(sides[0])
		scanRange, _ := strconv.Atoi(sides[1])
		layers = append(layers, [2]int{depth, scanRange})
	}

	for _, layer := range layers {
		if caught(layer[0], layer[1], 0) {
			part1Res += layer[0] * layer[1]
		}
	}

	for {
		safe := true
		for _, layer := range layers {
			if caught(layer[0], layer[1], part2Res) {
				safe = false
				break
			}
		}
		if safe {
			break
		}
		part2Res++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
