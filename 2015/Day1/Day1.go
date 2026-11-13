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
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0
	part2Done := false

	for i, char := range fileContent {
		if char == '(' {
			part1Res++
		} else {
			part1Res--
		}
		if part1Res == -1 && !part2Done {
			part2Res = i + 1
			part2Done = true
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
