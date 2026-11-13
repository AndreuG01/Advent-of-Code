package main

import (
	"fmt"
	"os"
	"slices"
	"strings"
)

func play(cups []int, moves int) []int {
	// nextCup[c] = the cup clockwise of c, so moving cups is only changing three links
	nextCup := make([]int, len(cups)+1)
	for i, cup := range cups {
		nextCup[cup] = cups[(i+1)%len(cups)]
	}

	current := cups[0]
	for i := 0; i < moves; i++ {
		first := nextCup[current]
		second := nextCup[first]
		third := nextCup[second]

		destination := current - 1
		if destination == 0 {
			destination = len(cups)
		}
		for destination == first || destination == second || destination == third {
			destination--
			if destination == 0 {
				destination = len(cups)
			}
		}

		nextCup[current] = nextCup[third]
		nextCup[third] = nextCup[destination]
		nextCup[destination] = first
		current = nextCup[current]
	}
	return nextCup
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	labels := []int{}
	for _, char := range fileContent {
		labels = append(labels, int(char-'0'))
	}

	nextCup := play(labels, 100)
	part1Res := ""
	for cup := nextCup[1]; cup != 1; cup = nextCup[cup] {
		part1Res += fmt.Sprint(cup)
	}

	// Part 2: the same game with many more cups
	cups := slices.Clone(labels)
	for cup := slices.Max(labels) + 1; cup <= 1000000; cup++ {
		cups = append(cups, cup)
	}
	nextCup = play(cups, 10000000)
	part2Res := nextCup[1] * nextCup[nextCup[1]]

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
