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

	numbers := []int{}
	for _, line := range fileContent {
		number, _ := strconv.Atoi(line)
		numbers = append(numbers, number)
	}

	part1Res := 0
	part2Res := 0

	for i := 1; i < len(numbers); i++ {
		if numbers[i] > numbers[i-1] {
			part1Res++
		}
	}

	for i := 3; i < len(numbers); i++ {
		if numbers[i-2]+numbers[i-1]+numbers[i] > numbers[i-3]+numbers[i-2]+numbers[i-1] {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
