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

// (stone, times) --> stones generated if the stone is split that many times
var allSplits = map[[2]int]int{}

func recursiveSolve(stone, numTimes int) int {
	key := [2]int{stone, numTimes}
	if res, found := allSplits[key]; found {
		return res
	}

	digits := strconv.Itoa(stone)
	res := 0
	if numTimes == 0 {
		res = 1
	} else if stone == 0 {
		res = recursiveSolve(1, numTimes-1)
	} else if len(digits)%2 == 0 {
		half := len(digits) / 2
		left, _ := strconv.Atoi(digits[:half])
		right, _ := strconv.Atoi(digits[half:])
		res = recursiveSolve(left, numTimes-1) + recursiveSolve(right, numTimes-1)
	} else {
		res = recursiveSolve(stone*2024, numTimes-1)
	}

	allSplits[key] = res
	return res
}

func main() {
	fileContent := readText(os.Args[1])

	part1Res := 0
	part2Res := 0
	for _, stone := range strings.Fields(fileContent) {
		value, _ := strconv.Atoi(stone)
		part1Res += recursiveSolve(value, 25)
		part2Res += recursiveSolve(value, 75)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
