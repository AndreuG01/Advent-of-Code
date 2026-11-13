package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

type Amount struct {
	quantity int
	chemical string
}

type Reaction struct {
	quantity int
	needed   []Amount
}

// reactions[chemical] = what one run of its reaction makes and needs
var reactions = map[string]Reaction{}

func parseAmount(text string) Amount {
	fields := strings.Split(text, " ")
	quantity, _ := strconv.Atoi(fields[0])
	return Amount{quantity, fields[1]}
}

func oreFor(fuel int) int {
	ore := 0
	leftovers := map[string]int{}
	pending := []Amount{{fuel, "FUEL"}}
	for len(pending) > 0 {
		current := pending[len(pending)-1]
		pending = pending[:len(pending)-1]
		amount, chemical := current.quantity, current.chemical
		if chemical == "ORE" {
			ore += amount
			continue
		}
		used := min(amount, leftovers[chemical])
		leftovers[chemical] -= used
		amount -= used
		if amount == 0 {
			continue
		}
		reaction := reactions[chemical]
		times := (amount + reaction.quantity - 1) / reaction.quantity
		leftovers[chemical] += times*reaction.quantity - amount
		for _, ingredient := range reaction.needed {
			pending = append(pending, Amount{ingredient.quantity * times, ingredient.chemical})
		}
	}
	return ore
}

func main() {
	fileContent := readInput(os.Args[1])

	for _, line := range strings.Split(fileContent, "\n") {
		sides := strings.Split(line, " => ")
		result := parseAmount(sides[1])
		needed := []Amount{}
		for _, ingredient := range strings.Split(sides[0], ", ") {
			needed = append(needed, parseAmount(ingredient))
		}
		reactions[result.chemical] = Reaction{result.quantity, needed}
	}

	part1Res := oreFor(1)

	// The ore grows with the fuel, so binary search the most fuel we can pay for
	available := 1000000000000
	low := 1
	high := available
	for low < high {
		middle := (low + high + 1) / 2
		if oreFor(middle) <= available {
			low = middle
		} else {
			high = middle - 1
		}
	}
	part2Res := low

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
