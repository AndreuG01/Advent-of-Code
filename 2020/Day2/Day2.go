package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "1-3 a: abcde"
		words := strings.Split(line, " ")
		policy := strings.Split(words[0], "-")
		low, _ := strconv.Atoi(policy[0])
		high, _ := strconv.Atoi(policy[1])
		letter := words[1][0]
		password := words[2]

		count := strings.Count(password, string(letter))
		if low <= count && count <= high {
			part1Res++
		}
		// The positions start at 1, and exactly one of them can have the letter
		if (password[low-1] == letter) != (password[high-1] == letter) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
