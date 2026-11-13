package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

var rulesAfter = map[int]map[int]bool{}
var rulesBefore = map[int]map[int]bool{}

func addRule(rules map[int]map[int]bool, key, value int) {
	if rules[key] == nil {
		rules[key] = map[int]bool{}
	}
	rules[key][value] = true
}

func solvePart2(line []int) int {
	var goodSorting []int // Reversed
	var queue []int
	mapping := map[int]int{}
	for _, v := range line {
		count := 0
		for _, other := range line {
			if rulesBefore[v][other] {
				count++
			}
		}
		mapping[v] = count
	}
	for _, elem := range line {
		if mapping[elem] == 0 {
			queue = append(queue, elem)
		}
	}
	for len(queue) > 0 {
		curr := queue[0]
		queue = queue[1:]
		goodSorting = append(goodSorting, curr)
		for _, val := range line {
			if rulesAfter[curr][val] {
				mapping[val]--
				if mapping[val] == 0 {
					queue = append(queue, val)
				}
			}
		}
	}
	return goodSorting[len(goodSorting)/2]
}

func solvePart1(line []int) int {
	for i := range line {
		for j := 0; j < i; j++ {
			if rulesBefore[line[i]][line[j]] {
				return 0
			}
		}
	}
	return line[len(line)/2]
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := 0
	part2Res := 0
	addingRules := true
	for _, line := range fileContent {
		if line == "" {
			addingRules = false
			continue
		}
		if addingRules {
			parts := strings.Split(line, "|")
			x, _ := strconv.Atoi(parts[0])
			y, _ := strconv.Atoi(parts[1])
			addRule(rulesBefore, x, y)
			addRule(rulesAfter, y, x)
		} else {
			var pages []int
			for _, page := range strings.Split(line, ",") {
				value, _ := strconv.Atoi(page)
				pages = append(pages, value)
			}
			res := solvePart1(pages)
			part1Res += res
			if res == 0 {
				part2Res += solvePart2(pages)
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
