package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

type instruction struct {
	operation string
	argument  int
}

// Returns the accumulator and whether the program reached its end
func run(program []instruction) (int, bool) {
	acc := 0
	pos := 0
	visited := make([]bool, len(program))
	for pos < len(program) && !visited[pos] {
		visited[pos] = true
		if program[pos].operation == "acc" {
			acc += program[pos].argument
		}
		if program[pos].operation == "jmp" {
			pos += program[pos].argument
		} else {
			pos++
		}
	}
	return acc, pos >= len(program)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part2Res := 0

	program := []instruction{}
	for _, line := range strings.Split(fileContent, "\n") {
		operation, text, _ := strings.Cut(line, " ")
		argument, _ := strconv.Atoi(text)
		program = append(program, instruction{operation, argument})
	}

	part1Res, _ := run(program)

	// Part 2: try swapping each jmp and nop until the program ends
	swap := map[string]string{"jmp": "nop", "nop": "jmp"}
	for i, line := range program {
		if replacement, ok := swap[line.operation]; ok {
			fixed := slices.Clone(program)
			fixed[i].operation = replacement
			if acc, finished := run(fixed); finished {
				part2Res = acc
				break
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
