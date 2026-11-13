package main

import (
	"fmt"
	"math/bits"
	"os"
	"strconv"
	"strings"
)

type rule struct {
	field  string
	ranges [4]int // low 1, high 1, low 2, high 2
}

func parseTicket(line string) []int {
	ticket := []int{}
	for _, text := range strings.Split(line, ",") {
		value, _ := strconv.Atoi(text)
		ticket = append(ticket, value)
	}
	return ticket
}

func fits(value int, r rule) bool {
	return (r.ranges[0] <= value && value <= r.ranges[1]) || (r.ranges[2] <= value && value <= r.ranges[3])
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0

	blocks := strings.Split(fileContent, "\n\n")

	rules := []rule{}
	for _, line := range strings.Split(blocks[0], "\n") {
		// e.g. "class: 1-3 or 5-7"
		field, ranges, _ := strings.Cut(line, ": ")
		r := rule{field: field}
		for i, text := range strings.Split(strings.ReplaceAll(ranges, " or ", "-"), "-") {
			r.ranges[i], _ = strconv.Atoi(text)
		}
		rules = append(rules, r)
	}

	myTicket := parseTicket(strings.Split(blocks[1], "\n")[1])
	validTickets := [][]int{}
	for _, line := range strings.Split(blocks[2], "\n")[1:] {
		ticket := parseTicket(line)
		valid := true
		for _, value := range ticket {
			fitsAny := false
			for _, r := range rules {
				fitsAny = fitsAny || fits(value, r)
			}
			if !fitsAny {
				part1Res += value
				valid = false
			}
		}
		if valid {
			validTickets = append(validTickets, ticket)
		}
	}

	// Part 2: each field starts with the positions where all the tickets fit,
	// one bit per position...
	candidates := make([]uint64, len(rules))
	for i, r := range rules {
		for position := range myTicket {
			all := true
			for _, ticket := range validTickets {
				all = all && fits(ticket[position], r)
			}
			if all {
				candidates[i] |= 1 << position
			}
		}
	}

	// ...and a field with only one position left takes it from the others
	positions := make([]int, len(rules))
	found := 0
	for found < len(rules) {
		for i := range candidates {
			if bits.OnesCount64(candidates[i]) == 1 {
				position := bits.TrailingZeros64(candidates[i])
				positions[i] = position
				found++
				for j := range candidates {
					candidates[j] &^= 1 << position
				}
			}
		}
	}

	part2Res := 1
	for i, r := range rules {
		if strings.HasPrefix(r.field, "departure") {
			part2Res *= myTicket[positions[i]]
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
