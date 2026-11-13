package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := ""
	part2Res := ""

	for col := 0; col < len(lines[0]); col++ {
		counts := map[byte]int{}
		letters := []byte{} // in order of appearance, for ties
		for _, line := range lines {
			if counts[line[col]] == 0 {
				letters = append(letters, line[col])
			}
			counts[line[col]]++
		}

		most, least := letters[0], letters[0]
		for _, letter := range letters {
			if counts[letter] > counts[most] {
				most = letter
			}
			if counts[letter] <= counts[least] {
				least = letter
			}
		}
		part1Res += string(most)
		part2Res += string(least)
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
