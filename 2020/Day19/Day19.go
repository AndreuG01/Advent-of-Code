package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// A rule is a letter, or a list of options, each a list of rule numbers
type rule struct {
	letter  byte
	options [][]int
}

var rules = map[int]rule{}

// Returns every position where the rule can end when it starts at pos
func match(number int, message string, pos int) map[int]bool {
	ends := map[int]bool{}
	if pos >= len(message) {
		return ends
	}
	current := rules[number]
	if current.letter != 0 {
		if message[pos] == current.letter {
			ends[pos+1] = true
		}
		return ends
	}

	for _, option := range current.options {
		positions := map[int]bool{pos: true}
		for _, subRule := range option {
			next := map[int]bool{}
			for start := range positions {
				for end := range match(subRule, message, start) {
					next[end] = true
				}
			}
			positions = next
		}
		for end := range positions {
			ends[end] = true
		}
	}
	return ends
}

func countValid(messages []string) int {
	res := 0
	for _, message := range messages {
		if match(0, message, 0)[len(message)] {
			res++
		}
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

	rulesBlock, messagesBlock, _ := strings.Cut(fileContent, "\n\n")
	messages := strings.Split(messagesBlock, "\n")

	for _, line := range strings.Split(rulesBlock, "\n") {
		text, body, _ := strings.Cut(line, ": ")
		number, _ := strconv.Atoi(text)
		if body[0] == '"' {
			rules[number] = rule{letter: body[1]}
		} else {
			options := [][]int{}
			for _, optionText := range strings.Split(body, " | ") {
				option := []int{}
				for _, val := range strings.Split(optionText, " ") {
					subRule, _ := strconv.Atoi(val)
					option = append(option, subRule)
				}
				options = append(options, option)
			}
			rules[number] = rule{options: options}
		}
	}

	part1Res := countValid(messages)

	// Part 2: the loops are fine, because every rule uses at least one letter
	// before going back to itself, so the matching always ends
	rules[8] = rule{options: [][]int{{42}, {42, 8}}}
	rules[11] = rule{options: [][]int{{42, 31}, {42, 11, 31}}}
	part2Res := countValid(messages)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
