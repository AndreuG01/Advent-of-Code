package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Rule struct {
	category int // Position in "xmas", -1 for the last rule of a workflow
	operator byte
	value    int
	target   string
}

type Span struct {
	low, high int
}

type Workflows map[string][]Rule

func isAccepted(workflows Workflows, part [4]int) bool {
	name := "in"
	for name != "A" && name != "R" {
		for _, rule := range workflows[name] {
			matches := rule.category < 0 ||
				(rule.operator == '<' && part[rule.category] < rule.value) ||
				(rule.operator == '>' && part[rule.category] > rule.value)
			if matches {
				name = rule.target
				break
			}
		}
	}
	return name == "A"
}

// ranges[category] = lowest and highest of the parts still in this branch
func countAccepted(workflows Workflows, name string, ranges [4]Span) int {
	if name == "R" {
		return 0
	}
	if name == "A" {
		res := 1
		for _, curr := range ranges {
			res *= curr.high - curr.low + 1
		}
		return res
	}

	res := 0
	for _, rule := range workflows[name] {
		if rule.category < 0 {
			res += countAccepted(workflows, rule.target, ranges)
			break
		}

		curr := ranges[rule.category]
		matching := Span{max(curr.low, rule.value+1), curr.high}
		rest := Span{curr.low, min(curr.high, rule.value)}
		if rule.operator == '<' {
			matching = Span{curr.low, min(curr.high, rule.value-1)}
			rest = Span{max(curr.low, rule.value), curr.high}
		}

		if matching.low <= matching.high {
			newRanges := ranges
			newRanges[rule.category] = matching
			res += countAccepted(workflows, rule.target, newRanges)
		}
		if rest.low > rest.high {
			break
		}
		ranges[rule.category] = rest
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	workflowsText, partsText, _ := strings.Cut(strings.TrimSpace(string(data)), "\n\n")

	workflows := Workflows{}
	for _, line := range strings.Split(workflowsText, "\n") {
		name, rulesText, _ := strings.Cut(line[:len(line)-1], "{")
		rules := []Rule{}
		for _, rule := range strings.Split(rulesText, ",") {
			if condition, target, hasCondition := strings.Cut(rule, ":"); hasCondition {
				value, _ := strconv.Atoi(condition[2:])
				rules = append(rules, Rule{strings.IndexByte("xmas", condition[0]), condition[1], value, target})
			} else {
				rules = append(rules, Rule{-1, ' ', 0, rule})
			}
		}
		workflows[name] = rules
	}

	part1Res := 0
	for _, line := range strings.Split(partsText, "\n") {
		part := [4]int{}
		for _, rating := range strings.Split(line[1:len(line)-1], ",") {
			category, valueText, _ := strings.Cut(rating, "=")
			part[strings.Index("xmas", category)], _ = strconv.Atoi(valueText)
		}

		if isAccepted(workflows, part) {
			part1Res += part[0] + part[1] + part[2] + part[3]
		}
	}

	all := Span{1, 4000}
	part2Res := countAccepted(workflows, "in", [4]Span{all, all, all, all})

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
