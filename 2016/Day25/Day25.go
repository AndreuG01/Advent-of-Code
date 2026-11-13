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

func isClock(a int) bool {
	registers := map[string]int{"a": a, "b": 0, "c": 0, "d": 0}
	expected := 0
	seen := map[[6]int]bool{} // program states right after each output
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
		case "out":
			if value(registers, instruction[1]) != expected {
				return false
			}
			expected = 1 - expected
			// Back in a state already seen: the signal repeats forever
			state := [6]int{i, expected, registers["a"], registers["b"], registers["c"], registers["d"]}
			if seen[state] {
				return true
			}
			seen[state] = true
		}
		i++
	}
	return false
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

	a := 1
	for !isClock(a) {
		a++
	}
	part1Res := a
	part2Res := "Merry Christmas!"

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
