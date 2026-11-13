package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

func main() {
	fileContent := readLines(os.Args[1])

	horizontalCount := 0
	verticalCount := 0

	horizontalCount2 := 0
	verticalCount2 := 0
	aim := 0

	for _, line := range fileContent {
		parts := strings.Split(line, " ")
		direction := parts[0]
		number, _ := strconv.Atoi(parts[1])
		switch direction {
		case "forward":
			horizontalCount += number
			horizontalCount2 += number
			verticalCount2 += number * aim
		case "down":
			verticalCount += number
			aim += number
		case "up":
			verticalCount -= number
			aim -= number
		}
	}

	part1Res := horizontalCount * verticalCount
	part2Res := horizontalCount2 * verticalCount2

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
