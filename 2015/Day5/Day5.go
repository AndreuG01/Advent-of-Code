package main

import (
	"fmt"
	"os"
	"strings"
)

func threeVowels(str string) bool {
	count := 0
	for _, char := range str {
		if strings.ContainsRune("aeiou", char) {
			count++
		}
	}
	return count >= 3
}

func repeatedChars(str string) bool {
	for i := 1; i < len(str); i++ {
		if str[i] == str[i-1] {
			return true
		}
	}
	return false
}

func substrings(str string) bool {
	for _, sub := range []string{"ab", "cd", "pq", "xy"} {
		if strings.Contains(str, sub) {
			return false
		}
	}
	return true
}

func twoGrams(str string) bool {
	firstSeen := map[string]int{}
	for i := 0; i+1 < len(str); i++ {
		pair := str[i : i+2]
		first, seen := firstSeen[pair]
		if seen && i-first >= 2 {
			return true
		}
		if !seen {
			firstSeen[pair] = i
		}
	}
	return false
}

func threeGrams(str string) bool {
	for i := 0; i+2 < len(str); i++ {
		if str[i] == str[i+2] {
			return true
		}
	}
	return false
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Fields(string(data))

	part1Res := 0
	part2Res := 0

	for _, str := range fileContent {
		if threeVowels(str) && repeatedChars(str) && substrings(str) {
			part1Res++
		}
		if twoGrams(str) && threeGrams(str) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
