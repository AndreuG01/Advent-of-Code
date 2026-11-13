package main

import (
	"fmt"
	"os"
	"sort"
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

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func summatory(number int) int {
	return number * (number + 1) / 2
}

func main() {
	fileContent := readLines(os.Args[1])

	numbers := []int{}
	for _, field := range strings.Split(fileContent[0], ",") {
		number, _ := strconv.Atoi(field)
		numbers = append(numbers, number)
	}
	sort.Ints(numbers)

	// If we sort the numbers, the position closer to all the others is the middle one
	midPosition := numbers[len(numbers)/2]
	part1Res := 0
	for _, number := range numbers {
		part1Res += abs(number - midPosition)
	}

	part2Res := -1
	for i := range numbers {
		total := 0
		for _, number := range numbers {
			total += summatory(abs(i - number))
		}
		if part2Res == -1 || total < part2Res {
			part2Res = total
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
