package main

import (
	"fmt"
	"os"
	"sort"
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

func allDifferent(words []string) bool {
	seen := map[string]bool{}
	for _, word := range words {
		if seen[word] {
			return false
		}
		seen[word] = true
	}
	return true
}

func sortLetters(word string) string {
	letters := []byte(word)
	sort.Slice(letters, func(a, b int) bool { return letters[a] < letters[b] })
	return string(letters)
}

func main() {
	fileContent := readInput()

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		words := strings.Fields(line)
		if allDifferent(words) {
			part1Res++
		}

		// Anagrams have the same letters once sorted
		sortedWords := []string{}
		for _, word := range words {
			sortedWords = append(sortedWords, sortLetters(word))
		}
		if allDifferent(sortedWords) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
