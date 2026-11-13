package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

var fileContent string

func value(registers map[string]int, operand string) int {
	if number, err := strconv.Atoi(operand); err == nil {
		return number
	}
	return registers[operand]
}

func isAddLoop(program [][]string, i int) bool {
	// "inc x, dec y, jnz y -2" adds y to x one by one
	if i+2 >= len(program) {
		return false
	}
	first, second, third := program[i], program[i+1], program[i+2]
	return first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2"
}

func isMultiplyLoop(program [][]string, i int) bool {
	// "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
	if i+5 >= len(program) {
		return false
	}
	names := []string{}
	for _, instruction := range program[i : i+6] {
		names = append(names, instruction[0])
	}
	if !slices.Equal(names, []string{"cpy", "inc", "dec", "jnz", "dec", "jnz"}) {
		return false
	}
	copied, inner, innerJump, outer, outerJump := program[i], program[i+2], program[i+3], program[i+4], program[i+5]
	return copied[2] == inner[1] && inner[1] == innerJump[1] && innerJump[2] == "-2" &&
		outer[1] == outerJump[1] && outerJump[2] == "-5"
}

func toggle(instruction []string) []string {
	if len(instruction) == 2 {
		if instruction[0] == "inc" {
			return []string{"dec", instruction[1]}
		}
		return []string{"inc", instruction[1]}
	}
	if instruction[0] == "jnz" {
		return []string{"cpy", instruction[1], instruction[2]}
	}
	return []string{"jnz", instruction[1], instruction[2]}
}

func run(a int) int {
	program := [][]string{} // tgl changes it
	for _, line := range strings.Split(fileContent, "\n") {
		program = append(program, strings.Split(line, " "))
	}
	registers := map[string]int{"a": a, "b": 0, "c": 0, "d": 0}
	i := 0
	for i < len(program) {
		if isMultiplyLoop(program, i) {
			target, inner, outer := program[i+1][1], program[i][2], program[i+4][1]
			registers[target] += value(registers, program[i][1]) * registers[outer]
			registers[inner] = 0
			registers[outer] = 0
			i += 6
			continue
		}

		if isAddLoop(program, i) {
			target, counter := program[i][1], program[i+1][1]
			registers[target] += registers[counter]
			registers[counter] = 0
			i += 3
			continue
		}

		instruction := program[i]
		switch instruction[0] {
		case "cpy":
			if _, found := registers[instruction[2]]; found { // a toggled instruction can be invalid
				registers[instruction[2]] = value(registers, instruction[1])
			}
		case "inc":
			registers[instruction[1]]++
		case "dec":
			registers[instruction[1]]--
		case "jnz":
			if value(registers, instruction[1]) != 0 {
				i += value(registers, instruction[2])
				continue
			}
		case "tgl":
			target := i + value(registers, instruction[1])
			if target >= 0 && target < len(program) {
				program[target] = toggle(program[target])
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
	fileContent = strings.TrimSpace(string(data))

	part1Res := run(7)
	part2Res := run(12)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
