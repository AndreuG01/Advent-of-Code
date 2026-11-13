package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type bag struct {
	amount int
	colour string
}

// rules[colour] = the bags directly inside it
var rules = map[string][]bag{}

func containsGold(colour string, memo map[string]bool) bool {
	if res, ok := memo[colour]; ok {
		return res
	}
	res := false
	for _, inner := range rules[colour] {
		if inner.colour == "shiny gold" || containsGold(inner.colour, memo) {
			res = true
			break
		}
	}
	memo[colour] = res
	return res
}

func bagsInside(colour string) int {
	res := 0
	for _, inner := range rules[colour] {
		res += inner.amount * (1 + bagsInside(inner.colour))
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
		outer, inner, _ := strings.Cut(strings.TrimRight(line, "."), " bags contain ")
		rules[outer] = []bag{}
		if inner != "no other bags" {
			for _, text := range strings.Split(inner, ", ") {
				words := strings.Split(text, " ")
				amount, _ := strconv.Atoi(words[0])
				rules[outer] = append(rules[outer], bag{amount, words[1] + " " + words[2]})
			}
		}
	}

	memo := map[string]bool{}
	for colour := range rules {
		if containsGold(colour, memo) {
			part1Res++
		}
	}

	part2Res := bagsInside("shiny gold")

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
