package main

import (
	"fmt"
	"os"
	"slices"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := 0
	copies := make([]int, len(lines)) // copies[i] = how many instances of card i we have
	for i := range copies {
		copies[i] = 1
	}

	for i, line := range lines {
		_, numbers, _ := strings.Cut(line, ":")
		winText, myText, _ := strings.Cut(numbers, "|")
		winNums := strings.Fields(winText)

		points := 0
		for _, num := range strings.Fields(myText) {
			if slices.Contains(winNums, num) {
				points++
			}
		}
		if points > 0 {
			part1Res += 1 << (points - 1)
		}

		// Every instance of this card wins one copy of each of the next cards
		for j := i + 1; j < min(i+1+points, len(lines)); j++ {
			copies[j] += copies[i]
		}
	}

	part2Res := 0
	for _, amount := range copies {
		part2Res += amount
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
