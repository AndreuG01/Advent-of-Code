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

var program [][]string

func valueOf(registers map[string]int, operand string) int {
	if operand[0] >= 'a' && operand[0] <= 'z' {
		return registers[operand]
	}
	value, _ := strconv.Atoi(operand)
	return value
}

func run(a int, stop int) (map[string]int, int) {
	registers := map[string]int{"a": a}
	position := 0
	mulCount := 0
	for position >= 0 && position < len(program) && position != stop {
		name, x := program[position][0], program[position][1]
		y := valueOf(registers, program[position][2])
		if name == "set" {
			registers[x] = y
		} else if name == "sub" {
			registers[x] -= y
		} else if name == "mul" {
			registers[x] *= y
			mulCount++
		} else if name == "jnz" {
			if valueOf(registers, x) != 0 {
				position += y
				continue
			}
		}
		position++
	}
	return registers, mulCount
}

func isPrime(number int) bool {
	for divisor := 2; divisor*divisor <= number; divisor++ {
		if number%divisor == 0 {
			return false
		}
	}
	return true
}

func main() {
	for _, line := range strings.Split(readInput(), "\n") {
		program = append(program, strings.Fields(line))
	}

	part2Res := 0

	_, part1Res := run(0, -1)

	// Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
	// that set f to 0 when b is not prime, then add 1 to h and move b forward until it
	// reaches c. So h ends as the count of non primes from b to c, in jumps of the
	// value in the instruction before the last ("sub b -17").
	registers, _ := run(1, 8)
	jump, _ := strconv.Atoi(program[len(program)-2][2])
	jump = -jump
	for number := registers["b"]; number <= registers["c"]; number += jump {
		if !isPrime(number) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
