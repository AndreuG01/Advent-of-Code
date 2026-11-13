package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	target, _ := strconv.Atoi(strings.TrimSpace(string(data)))

	part1Res := 0
	part2Res := 0

	// House n gets 10 presents from each elf that divides n, and house target / 10 + 1
	// alone gets at least target presents from elf n, so the answer can't be further away
	limit := target/10 + 1
	houses := make([]int, limit+1)
	for elf := 1; elf <= limit; elf++ {
		for house := elf; house <= limit; house += elf {
			houses[house] += elf * 10
		}
	}

	for house := 1; house <= limit; house++ {
		if houses[house] >= target {
			part1Res = house
			break
		}
	}

	// Part 2: each elf only visits 50 houses, but leaves 11 presents per house
	limit = target/11 + 1
	houses = make([]int, limit+1)
	for elf := 1; elf <= limit; elf++ {
		for house := elf; house <= min(elf*50, limit); house += elf {
			houses[house] += elf * 11
		}
	}

	for house := 1; house <= limit; house++ {
		if houses[house] >= target {
			part2Res = house
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
