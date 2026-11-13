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
	banks := []int{}
	for _, field := range strings.Fields(readInput()) {
		value, _ := strconv.Atoi(field)
		banks = append(banks, value)
	}

	part1Res := 0

	// seen[configuration] = cycle in which it first appeared
	seen := map[string]int{}
	for {
		key := fmt.Sprint(banks)
		if _, found := seen[key]; found {
			break
		}
		seen[key] = part1Res
		position := 0
		for i, blocks := range banks {
			if blocks > banks[position] { // strict: the lowest bank wins ties
				position = i
			}
		}
		blocks := banks[position]
		banks[position] = 0
		for i := 0; i < blocks; i++ {
			position = (position + 1) % len(banks)
			banks[position]++
		}
		part1Res++
	}

	part2Res := part1Res - seen[fmt.Sprint(banks)]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
