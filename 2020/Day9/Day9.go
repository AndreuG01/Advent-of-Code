package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func isSumOfTwo(target int, previous []int) bool {
	seen := map[int]bool{}
	for _, val := range previous {
		seen[val] = true
	}
	for _, val := range previous {
		if seen[target-val] && target-val != val {
			return true
		}
	}
	return false
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	numbers := []int{}
	for _, line := range strings.Split(fileContent, "\n") {
		number, _ := strconv.Atoi(line)
		numbers = append(numbers, number)
	}
	preamble := 25
	if len(numbers) < 100 { // the example uses a shorter preamble
		preamble = 5
	}

	for i := preamble; i < len(numbers); i++ {
		if !isSumOfTwo(numbers[i], numbers[i-preamble:i]) {
			part1Res = numbers[i]
			break
		}
	}

	// Part 2: all numbers are positive, so a window that grows on the right
	// when the sum is short and shrinks on the left when it is too big finds the range
	start := 0
	total := 0
	for end := range numbers {
		total += numbers[end]
		for total > part1Res {
			total -= numbers[start]
			start++
		}
		if total == part1Res && end > start {
			window := numbers[start : end+1]
			part2Res = slices.Min(window) + slices.Max(window)
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
