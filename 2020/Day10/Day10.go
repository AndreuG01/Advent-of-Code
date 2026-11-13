package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	adapters := []int{0} // the outlet
	for _, line := range strings.Split(fileContent, "\n") {
		adapter, _ := strconv.Atoi(line)
		adapters = append(adapters, adapter)
	}
	slices.Sort(adapters)
	adapters = append(adapters, adapters[len(adapters)-1]+3) // the device

	ones, threes := 0, 0
	for i := 1; i < len(adapters); i++ {
		switch adapters[i] - adapters[i-1] {
		case 1:
			ones++
		case 3:
			threes++
		}
	}
	part1Res := ones * threes

	// Part 2: the ways to reach an adapter are the sum of the ways to reach
	// the adapters up to 3 jolts below it
	ways := map[int]int{0: 1}
	for _, adapter := range adapters[1:] {
		ways[adapter] = ways[adapter-1] + ways[adapter-2] + ways[adapter-3]
	}
	part2Res := ways[adapters[len(adapters)-1]]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
