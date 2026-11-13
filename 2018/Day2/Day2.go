package main

import (
	"fmt"
	"os"
	"strings"
)

func commonLetters(a string, b string) string {
	common := []byte{}
	for i := 0; i < len(a) && i < len(b); i++ {
		if a[i] == b[i] {
			common = append(common, a[i])
		}
	}
	return string(common)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := "0"

	boxIds := strings.Split(fileContent, "\n")

	twos := 0
	threes := 0
	for _, boxId := range boxIds {
		counts := map[rune]int{}
		for _, letter := range boxId {
			counts[letter]++
		}
		hasTwo := false
		hasThree := false
		for _, count := range counts {
			hasTwo = hasTwo || count == 2
			hasThree = hasThree || count == 3
		}
		if hasTwo {
			twos++
		}
		if hasThree {
			threes++
		}
	}
	part1Res = twos * threes

	// Two ids that differ in exactly one position
	found := false
	for i := 0; i < len(boxIds) && !found; i++ {
		for j := i + 1; j < len(boxIds) && !found; j++ {
			common := commonLetters(boxIds[i], boxIds[j])
			if len(common) == len(boxIds[i])-1 {
				part2Res = common
				found = true
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
