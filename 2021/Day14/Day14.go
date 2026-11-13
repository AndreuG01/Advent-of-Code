package main

import (
	"fmt"
	"os"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

func score(pairOccurrences map[string]int, polymerTemplate string) int {
	// Every letter is the first of a pair, except the last letter of the polymer, which never changes
	letterOccurrences := map[byte]int{polymerTemplate[len(polymerTemplate)-1]: 1}
	for pair, count := range pairOccurrences {
		letterOccurrences[pair[0]] += count
	}
	most := 0
	least := -1
	for _, count := range letterOccurrences {
		most = max(most, count)
		if least == -1 || count < least {
			least = count
		}
	}
	return most - least
}

func main() {
	fileContent := readLines(os.Args[1])

	polymerTemplate := fileContent[0]
	intersectionRules := map[string]string{}
	for _, line := range fileContent[2:] {
		parts := strings.Split(line, " -> ")
		intersectionRules[parts[0]] = parts[1]
	}

	// The polymer doubles each step, so only count how many times each pair appears
	pairOccurrences := map[string]int{}
	for j := 0; j < len(polymerTemplate)-1; j++ {
		pairOccurrences[polymerTemplate[j:j+2]]++
	}

	part1Res := 0
	for i := 0; i < 40; i++ {
		newOccurrences := map[string]int{}
		for pair, count := range pairOccurrences {
			inserted := intersectionRules[pair]
			newOccurrences[pair[:1]+inserted] += count
			newOccurrences[inserted+pair[1:]] += count
		}
		pairOccurrences = newOccurrences
		if i == 9 {
			part1Res = score(pairOccurrences, polymerTemplate)
		}
	}

	part2Res := score(pairOccurrences, polymerTemplate)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
