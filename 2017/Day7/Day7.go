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

var weights = map[string]int{}
var children = map[string][]string{}

func towerWeight(name string) int {
	total := weights[name]
	for _, child := range children[name] {
		total += towerWeight(child)
	}
	return total
}

func fixedWeight(name string, target int) int {
	towers := []int{}
	for _, child := range children[name] {
		towers = append(towers, towerWeight(child))
	}
	// The odd tower out is the only one with a weight nobody else has
	for i, tower := range towers {
		count := 0
		for _, other := range towers {
			if other == tower {
				count++
			}
		}
		if count == 1 && len(towers) > 2 {
			for _, other := range towers {
				if other != tower {
					return fixedWeight(children[name][i], other)
				}
			}
		}
	}
	// The disc above is balanced, so this program is the wrong one
	return weights[name] + target - towerWeight(name)
}

func main() {
	fileContent := readInput()

	names := []string{}
	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "fwft (72) -> ktlj, cntj, xhth"
		words := strings.Fields(strings.ReplaceAll(line, ",", ""))
		name := words[0]
		weights[name], _ = strconv.Atoi(strings.Trim(words[1], "()"))
		if len(words) > 3 {
			children[name] = words[3:]
		}
		names = append(names, name)
	}

	// The bottom program is the only one nobody holds
	held := map[string]bool{}
	for _, above := range children {
		for _, child := range above {
			held[child] = true
		}
	}
	part1Res := ""
	for _, name := range names {
		if !held[name] {
			part1Res = name
			break
		}
	}

	part2Res := fixedWeight(part1Res, towerWeight(part1Res))

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
