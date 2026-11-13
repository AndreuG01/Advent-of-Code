package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var instructions [][]string

func run(registers map[string]int) map[string]int {
	pc := 0
	for pc >= 0 && pc < len(instructions) {
		instruction := instructions[pc]
		action := instruction[0]
		switch {
		case action == "hlf":
			registers[instruction[1]] /= 2
		case action == "tpl":
			registers[instruction[1]] *= 3
		case action == "inc":
			registers[instruction[1]]++
		case action == "jmp":
			offset, _ := strconv.Atoi(instruction[1])
			pc += offset
			continue
		case action == "jie" && registers[instruction[1]]%2 == 0,
			action == "jio" && registers[instruction[1]] == 1: // jump if ONE, not if odd
			offset, _ := strconv.Atoi(instruction[2])
			pc += offset
			continue
		}
		pc++
	}
	return registers
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		instructions = append(instructions, strings.Split(strings.ReplaceAll(line, ",", ""), " "))
	}

	registers := run(map[string]int{"a": 0, "b": 0})
	// The puzzle's example asks for register a
	part1Res := registers["b"]
	if strings.Contains(os.Args[1], "example") {
		part1Res = registers["a"]
	}

	// Part 2: same program, but register a starts at 1
	part2Res := run(map[string]int{"a": 1, "b": 0})["b"]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
