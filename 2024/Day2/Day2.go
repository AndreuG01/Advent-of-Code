package main

import (
	"fmt"
	"os"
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

func isValid1(nums []int) bool {
	// Valid if all increasing or decreasing, that is, all differences are positive or negative
	allPositive, allNegative, allSmall := true, true, true
	for i := 1; i < len(nums); i++ {
		diff := nums[i] - nums[i-1]
		if diff <= 0 {
			allPositive = false
		}
		if diff >= 0 {
			allNegative = false
		}
		if diff < -3 || diff > 3 || diff == 0 {
			allSmall = false
		}
	}
	return (allPositive || allNegative) && allSmall
}

func isValid2(nums []int) bool {
	for i := range nums {
		var tmp []int
		for j, num := range nums {
			if i != j {
				tmp = append(tmp, num)
			}
		}
		if isValid1(tmp) {
			return true
		}
	}
	return false
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := 0
	part2Res := 0
	for _, line := range fileContent {
		var lineNums []int
		for _, num := range strings.Fields(line) {
			value, _ := strconv.Atoi(num)
			lineNums = append(lineNums, value)
		}
		if isValid1(lineNums) {
			part1Res++
		}
		if isValid2(lineNums) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
