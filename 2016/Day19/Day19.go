package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func stealFromNext(numElves int) int {
	elves := make([]int, numElves)
	for i := range elves {
		elves[i] = i + 1
	}
	for len(elves) > 1 {
		elves = append(elves[2:], elves[0]) // the next elf leaves, the current goes to the back
	}
	return elves[0]
}

func stealFromAcross(numElves int) int {
	// Two halves: the current elf is the front of left, the one across is the
	// front of right. Removing from the middle of a slice would be far too slow
	left, right := []int{}, []int{}
	for elf := 1; elf <= numElves; elf++ {
		if elf <= numElves/2 {
			left = append(left, elf)
		} else {
			right = append(right, elf)
		}
	}
	for len(left) > 0 {
		right = append(right[1:], left[0])
		left = left[1:]
		// The current elf moved to the other side: balance the halves again
		if len(right)-len(left) > 1 {
			left = append(left, right[0])
			right = right[1:]
		}
	}
	return right[0]
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	numElves, _ := strconv.Atoi(strings.TrimSpace(string(data)))

	part1Res := stealFromNext(numElves)
	part2Res := stealFromAcross(numElves)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
