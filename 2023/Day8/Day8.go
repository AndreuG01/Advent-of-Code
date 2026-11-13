package main

import (
	"fmt"
	"os"
	"strings"
)

func gcd(a, b int) int {
	if b == 0 {
		return a
	}
	return gcd(b, a%b)
}

func solve(startNodes []string, instructions string, positions map[string][2]string) int {
	res := 1
	for _, node := range startNodes {
		numSteps := 0
		searchPos := node
		for !strings.HasSuffix(searchPos, "Z") {
			if instructions[numSteps%len(instructions)] == 'L' {
				searchPos = positions[searchPos][0]
			} else {
				searchPos = positions[searchPos][1]
			}
			numSteps++
		}
		res = res / gcd(res, numSteps) * numSteps
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	instructions := lines[0]
	positions := map[string][2]string{}
	for _, line := range lines[2:] {
		positions[line[0:3]] = [2]string{line[7:10], line[12:15]}
	}

	part2Start := []string{}
	for node := range positions {
		if strings.HasSuffix(node, "A") {
			part2Start = append(part2Start, node)
		}
	}

	// The second example has no AAA node, so part 1 only runs when it exists
	part1Res := 0
	if _, exists := positions["AAA"]; exists {
		part1Res = solve([]string{"AAA"}, instructions, positions)
	}
	part2Res := solve(part2Start, instructions, positions)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
