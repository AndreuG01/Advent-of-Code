package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var seed, multiplier int

func nextValue(value int) int {
	bits := value | 65536
	value = seed
	for {
		value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215
		if bits < 256 {
			return value
		}
		bits /= 256
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part2Res := 0

	lines := strings.Split(fileContent, "\n")

	// The program only stops when a generated number equals register 0, so the
	// program is this same loop written directly, reading its two constants from
	// the input (the first line is the #ip one)
	seed, _ = strconv.Atoi(strings.Split(lines[8], " ")[1])
	multiplier, _ = strconv.Atoi(strings.Split(lines[12], " ")[2])

	// Part 1: the first number generated stops the program soonest.
	// Part 2: the numbers end up repeating, so the last new one takes the longest
	seen := map[int]bool{}
	value := nextValue(0)
	part1Res := value
	for !seen[value] {
		seen[value] = true
		part2Res = value
		value = nextValue(value)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
