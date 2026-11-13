package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var multipliers [4][]int
var calories []int
var part1Res = 0
var part2Res = 0

func score(amounts []int) {
	currRes := 1
	for _, prop := range multipliers {
		total := 0
		for i := range prop {
			total += prop[i] * amounts[i]
		}
		currRes *= max(total, 0)
	}
	part1Res = max(part1Res, currRes)

	// Part 2: only cookies with exactly 500 calories
	totalCalories := 0
	for i := range calories {
		totalCalories += calories[i] * amounts[i]
	}
	if totalCalories == 500 {
		part2Res = max(part2Res, currRes)
	}
}

func combinationsSum(amounts []int, index int, total int) {
	if index == len(amounts)-1 {
		// The last value has to be whatever is left
		amounts[index] = total
		score(amounts)
		return
	}
	for first := 0; first <= total; first++ {
		amounts[index] = first
		combinationsSum(amounts, index+1, total-first)
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	for _, line := range fileContent {
		elems := strings.Split(line, " ")
		for i := 0; i < 4; i++ {
			value, _ := strconv.Atoi(strings.TrimRight(elems[2+2*i], ","))
			multipliers[i] = append(multipliers[i], value)
		}
		value, _ := strconv.Atoi(elems[10])
		calories = append(calories, value)
	}

	combinationsSum(make([]int, len(fileContent)), 0, 100)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
