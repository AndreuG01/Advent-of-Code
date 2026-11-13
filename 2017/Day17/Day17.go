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
	steps, _ := strconv.Atoi(readInput())

	part2Res := 0

	buffer := []int{0}
	position := 0
	for value := 1; value < 2018; value++ {
		position = (position+steps)%len(buffer) + 1
		buffer = append(buffer, 0)
		copy(buffer[position+1:], buffer[position:])
		buffer[position] = value
	}

	part1Res := buffer[(position+1)%len(buffer)]

	// Part 2: 0 never moves from the front, so only inserts at position 1 matter
	// and the buffer itself is not needed
	position = 0
	for value := 1; value <= 50_000_000; value++ {
		position = (position+steps)%value + 1
		if position == 1 {
			part2Res = value
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
