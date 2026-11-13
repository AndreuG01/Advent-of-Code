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

type Rule struct {
	write, move int
	nextState   string
}

func lastWord(line string) string {
	words := strings.Fields(strings.TrimRight(line, ".:"))
	return words[len(words)-1]
}

func parseRule(lines []string) Rule {
	write, _ := strconv.Atoi(lastWord(lines[0]))
	move := -1
	if lastWord(lines[1]) == "right" {
		move = 1
	}
	return Rule{write, move, lastWord(lines[2])}
}

func main() {
	blocks := strings.Split(readInput(), "\n\n")

	header := strings.Split(blocks[0], "\n")
	state := lastWord(header[0])
	stepWords := strings.Fields(header[1])
	steps, _ := strconv.Atoi(stepWords[len(stepWords)-2])

	// rules[state][value] = (value to write, cursor movement, next state)
	rules := map[string][2]Rule{}
	for _, block := range blocks[1:] {
		lines := strings.Split(block, "\n")
		rules[lastWord(lines[0])] = [2]Rule{parseRule(lines[2:5]), parseRule(lines[6:9])}
	}

	tape := map[int]int{}
	cursor := 0
	for i := 0; i < steps; i++ {
		rule := rules[state][tape[cursor]]
		tape[cursor] = rule.write
		cursor += rule.move
		state = rule.nextState
	}

	part1Res := 0
	for _, value := range tape {
		part1Res += value
	}
	part2Res := 0

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
