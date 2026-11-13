package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var program [][]string

func value(registers map[string]int, operand string) int {
	if number, err := strconv.Atoi(operand); err == nil {
		return number
	}
	return registers[operand]
}

func isAddLoop(i int) bool {
	// "inc x, dec y, jnz y -2" adds y to x one by one
	if i+2 >= len(program) {
		return false
	}
	first, second, third := program[i], program[i+1], program[i+2]
	return first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2"
}

func run(c int) int {
	registers := map[string]int{"a": 0, "b": 0, "c": c, "d": 0}
	i := 0
	for i < len(program) {
		if isAddLoop(i) {
			target, counter := program[i][1], program[i+1][1]
			registers[target] += registers[counter]
			registers[counter] = 0
			i += 3
			continue
		}

		instruction := program[i]
		switch instruction[0] {
		case "cpy":
			registers[instruction[2]] = value(registers, instruction[1])
		case "inc":
			registers[instruction[1]]++
		case "dec":
			registers[instruction[1]]--
		case "jnz":
			if value(registers, instruction[1]) != 0 {
				i += value(registers, instruction[2])
				continue
			}
		}
		i++
	}
	return registers["a"]
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		program = append(program, strings.Split(line, " "))
	}

	part1Res := run(0)
	part2Res := run(1)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
