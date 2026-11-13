package main

import (
	"fmt"
	"os"
	"slices"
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

const prune = 16777216

func nextSecret(secret int) int {
	secret = (secret ^ (secret * 64)) % prune
	secret = (secret ^ (secret / 32)) % prune
	secret = (secret ^ (secret * 2048)) % prune
	return secret
}

func main() {
	fileContent := readLines(os.Args[1])

	// The price is the last digit of each secret. For every buyer note the
	// price the first time each sequence of four changes appears (that is when
	// the monkey would sell), and add it to that sequence's total. Each change
	// is between -9 and 9, so a sequence fits in a number in base 19.
	const sequences = 19 * 19 * 19 * 19
	bananas := make([]int, sequences)
	seen := make([]int, sequences)
	for i := range seen {
		seen[i] = -1
	}

	part1Res := 0
	for buyer, line := range fileContent {
		secret, _ := strconv.Atoi(line)
		sequence := 0
		for i := 1; i <= 2000; i++ {
			next := nextSecret(secret)
			change := next%10 - secret%10
			sequence = (sequence*19 + change + 9) % sequences
			secret = next
			if i >= 4 && seen[sequence] != buyer {
				seen[sequence] = buyer
				bananas[sequence] += secret % 10
			}
		}
		part1Res += secret
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", slices.Max(bananas))
}
