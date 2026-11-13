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
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		var a1, a2, b1, b2 int
		fmt.Sscanf(line, "%d-%d,%d-%d", &a1, &a2, &b1, &b2)
		if (b1 >= a1 && b2 <= a2) || (a1 >= b1 && a2 <= b2) {
			part1Res++
		}
		if !(a2 < b1 || a1 > b2) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
