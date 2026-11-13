package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

func main() {
	fileContent := readLines(os.Args[1])

	var leftNums, rightNums []int
	for _, line := range fileContent {
		parts := strings.Fields(line)
		numLeft, _ := strconv.Atoi(parts[0])
		numRight, _ := strconv.Atoi(parts[1])
		leftNums = append(leftNums, numLeft)
		rightNums = append(rightNums, numRight)
	}
	sort.Ints(leftNums)
	sort.Ints(rightNums)

	rightCounter := map[int]int{}
	for _, num := range rightNums {
		rightCounter[num]++
	}

	part1Res := 0
	part2Res := 0
	for i := range leftNums {
		diff := rightNums[i] - leftNums[i]
		if diff < 0 {
			diff = -diff
		}
		part1Res += diff
		part2Res += leftNums[i] * rightCounter[leftNums[i]]
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
