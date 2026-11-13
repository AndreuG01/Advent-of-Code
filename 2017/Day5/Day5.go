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

func countSteps(fileContent string, strange bool) int {
	offsets := []int{}
	for _, line := range strings.Split(fileContent, "\n") {
		value, _ := strconv.Atoi(line)
		offsets = append(offsets, value)
	}
	position := 0
	steps := 0
	for position >= 0 && position < len(offsets) {
		jump := offsets[position]
		if strange && jump >= 3 {
			offsets[position]--
		} else {
			offsets[position]++
		}
		position += jump
		steps++
	}
	return steps
}

func main() {
	fileContent := readInput()

	part1Res := countSteps(fileContent, false)
	part2Res := countSteps(fileContent, true)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
