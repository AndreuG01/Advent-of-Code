package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

// Dynamic programming: ways[pos][group] = ways to place combinations[group:] in arrangement[pos:]
func countArrangements(arrangement string, combinations []int) int {
	length := len(arrangement)
	groups := len(combinations)
	ways := make([][]int, length+2)
	for i := range ways {
		ways[i] = make([]int, groups+1)
	}
	ways[length][groups] = 1
	ways[length+1][groups] = 1

	for pos := length - 1; pos >= 0; pos-- {
		for group := groups; group >= 0; group-- {
			res := 0
			if arrangement[pos] != '#' {
				res += ways[pos+1][group] // This spring can be operational
			}

			if arrangement[pos] != '.' && group < groups {
				// A group can start here
				end := pos + combinations[group]
				fits := end <= length && !strings.Contains(arrangement[pos:end], ".")
				if fits && (end == length || arrangement[end] != '#') {
					res += ways[end+1][group+1] // One operational spring after the group
				}
			}
			ways[pos][group] = res
		}
	}
	return ways[0][0]
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := 0
	part2Res := 0

	for _, line := range lines {
		arrangement, groups, _ := strings.Cut(line, " ")
		combinations := []int{}
		for _, num := range strings.Split(groups, ",") {
			value, _ := strconv.Atoi(num)
			combinations = append(combinations, value)
		}

		part1Res += countArrangements(arrangement, combinations)

		// Part 2: five copies of the row, joined by ?
		unfolded := strings.Join(slices.Repeat([]string{arrangement}, 5), "?")
		part2Res += countArrangements(unfolded, slices.Repeat(combinations, 5))
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
