package main

import (
	"fmt"
	"os"
	"regexp"
	"sort"
	"strconv"
	"strings"
)

type Monkey struct {
	items         []int
	operation     []string
	divisibleTest int
	trueDest      int
	falseDest     int
	inspectItems  int
}

func lastNumber(line string) int {
	words := strings.Split(line, " ")
	num, _ := strconv.Atoi(words[len(words)-1])
	return num
}

func newMonkey(text string) *Monkey {
	lines := strings.Split(text, "\n")
	monkey := &Monkey{}
	for _, num := range regexp.MustCompile("[0-9]+").FindAllString(lines[1], -1) {
		item, _ := strconv.Atoi(num)
		monkey.items = append(monkey.items, item)
	}
	monkey.operation = strings.Split(strings.Split(lines[2], "= ")[1], " ")
	monkey.divisibleTest = lastNumber(lines[3])
	monkey.trueDest = lastNumber(lines[4])
	monkey.falseDest = lastNumber(lines[5])
	return monkey
}

func (m *Monkey) computeLevel(worryLevel int) int {
	one, two := worryLevel, worryLevel
	if m.operation[0] != "old" {
		one, _ = strconv.Atoi(m.operation[0])
	}
	if m.operation[2] != "old" {
		two, _ = strconv.Atoi(m.operation[2])
	}
	if m.operation[1] == "+" {
		return one + two
	}
	return one * two
}

func computeMonkeys(fileContent string, partA bool) int {
	monkeys := []*Monkey{}
	mod := 1
	for _, text := range strings.Split(fileContent, "\n\n") {
		monkey := newMonkey(text)
		monkeys = append(monkeys, monkey)
		mod *= monkey.divisibleTest
	}

	rounds := 10000
	if partA {
		rounds = 20
	}
	for round := 0; round < rounds; round++ {
		for _, monkey := range monkeys {
			for _, item := range monkey.items {
				worryLevel := monkey.computeLevel(item)
				if partA {
					worryLevel /= 3
				} else {
					worryLevel %= mod
				}

				dest := monkey.falseDest
				if worryLevel%monkey.divisibleTest == 0 {
					dest = monkey.trueDest
				}
				monkeys[dest].items = append(monkeys[dest].items, worryLevel)
				monkey.inspectItems++
			}
			monkey.items = nil
		}
	}

	inspected := []int{}
	for _, monkey := range monkeys {
		inspected = append(inspected, monkey.inspectItems)
	}
	sort.Ints(inspected)
	return inspected[len(inspected)-1] * inspected[len(inspected)-2]
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := computeMonkeys(fileContent, true)
	part2Res := computeMonkeys(fileContent, false)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
