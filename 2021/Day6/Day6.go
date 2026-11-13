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

func sum(values []int) int {
	total := 0
	for _, value := range values {
		total += value
	}
	return total
}

func main() {
	fileContent := readLines(os.Args[1])

	// Fish with the same timer behave the same, so only count how many there are
	fishPerTimer := make([]int, 9)
	for _, field := range strings.Split(fileContent[0], ",") {
		timer, _ := strconv.Atoi(field)
		fishPerTimer[timer]++
	}

	part1Res := 0

	for day := 0; day < 256; day++ {
		newFish := fishPerTimer[0]
		fishPerTimer = fishPerTimer[1:]
		fishPerTimer[6] += newFish
		fishPerTimer = append(fishPerTimer, newFish)
		if day == 79 {
			part1Res = sum(fishPerTimer)
		}
	}

	part2Res := sum(fishPerTimer)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
