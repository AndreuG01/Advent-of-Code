package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

// happiness[{a, b}] = how much a's happiness changes when sitting next to b
var happiness = map[[2]string]int{}

func totalHappiness(arrangement []string) int {
	total := 0
	for i := range arrangement {
		a := arrangement[i]
		b := arrangement[(i+1)%len(arrangement)] // the table is round
		total += happiness[[2]string{a, b}] + happiness[[2]string{b, a}]
	}
	return total
}

func tryOrders(arrangement []string, start int, best *int) {
	if start == len(arrangement) {
		*best = max(*best, totalHappiness(arrangement))
		return
	}
	for i := start; i < len(arrangement); i++ {
		arrangement[start], arrangement[i] = arrangement[i], arrangement[start]
		tryOrders(arrangement, start+1, best)
		arrangement[start], arrangement[i] = arrangement[i], arrangement[start]
	}
}

func bestArrangement(people []string) int {
	// The table is round, so rotations are the same seating: fix the first
	// person and only try every order of the rest
	arrangement := append([]string{}, people...)
	sort.Strings(arrangement)
	best := totalHappiness(arrangement)
	tryOrders(arrangement, 1, &best)
	return best
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	seen := map[string]bool{}
	people := []string{}
	for _, line := range fileContent {
		// e.g. "Alice would gain 54 happiness units by sitting next to Bob."
		words := strings.Split(strings.TrimRight(line, "."), " ")
		person, action, neighbour := words[0], words[2], words[len(words)-1]
		amount, _ := strconv.Atoi(words[3])
		if action != "gain" {
			amount = -amount
		}
		happiness[[2]string{person, neighbour}] = amount
		if !seen[person] {
			seen[person] = true
			people = append(people, person)
		}
	}

	part1Res := bestArrangement(people)

	// Part 2: add yourself, with 0 happiness towards and from everyone
	part2Res := bestArrangement(append(people, "Me"))

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
