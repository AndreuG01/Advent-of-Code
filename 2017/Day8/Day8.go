package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func check(a int, comparison string, b int) bool {
	switch comparison {
	case ">":
		return a > b
	case "<":
		return a < b
	case ">=":
		return a >= b
	case "<=":
		return a <= b
	case "==":
		return a == b
	}
	return a != b
}

func main() {
	fileContent := readInput()

	part2Res := 0

	registers := map[string]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "c inc -20 if c == 10"
		words := strings.Fields(line)
		register, action, other, comparison := words[0], words[1], words[4], words[5]
		amount, _ := strconv.Atoi(words[2])
		value, _ := strconv.Atoi(words[6])
		registers[other] += 0 // reading a register creates it
		if check(registers[other], comparison, value) {
			if action == "inc" {
				registers[register] += amount
			} else {
				registers[register] -= amount
			}
			part2Res = max(part2Res, registers[register])
		}
	}

	first := true
	part1Res := 0
	for _, value := range registers {
		if first || value > part1Res {
			part1Res = value
			first = false
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
