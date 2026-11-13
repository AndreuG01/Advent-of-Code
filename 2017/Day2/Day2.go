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
	fileContent := readInput()

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		row := []int{}
		for _, field := range strings.Fields(line) {
			value, _ := strconv.Atoi(field)
			row = append(row, value)
		}
		smallest, largest := row[0], row[0]
		for _, value := range row {
			smallest = min(smallest, value)
			largest = max(largest, value)
		}
		part1Res += largest - smallest
		for _, a := range row {
			for _, b := range row {
				if a != b && a%b == 0 {
					part2Res += a / b
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
