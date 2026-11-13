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

	changes := []int{}
	for _, line := range strings.Split(fileContent, "\n") {
		change, _ := strconv.Atoi(line)
		changes = append(changes, change)
		part1Res += change
	}

	// Keep going through the list until a frequency appears for the second time
	frequency := 0
	seen := map[int]bool{0: true}
	found := false
	for !found {
		for _, change := range changes {
			frequency += change
			if seen[frequency] {
				part2Res = frequency
				found = true
				break
			}
			seen[frequency] = true
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
