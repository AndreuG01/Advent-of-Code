package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func boolToInt(value bool) int {
	if value {
		return 1
	}
	return 0
}

var operations = map[string]func(r []int, a int, b int) int{
	"addr": func(r []int, a int, b int) int { return r[a] + r[b] },
	"addi": func(r []int, a int, b int) int { return r[a] + b },
	"mulr": func(r []int, a int, b int) int { return r[a] * r[b] },
	"muli": func(r []int, a int, b int) int { return r[a] * b },
	"banr": func(r []int, a int, b int) int { return r[a] & r[b] },
	"bani": func(r []int, a int, b int) int { return r[a] & b },
	"borr": func(r []int, a int, b int) int { return r[a] | r[b] },
	"bori": func(r []int, a int, b int) int { return r[a] | b },
	"setr": func(r []int, a int, b int) int { return r[a] },
	"seti": func(r []int, a int, b int) int { return a },
	"gtir": func(r []int, a int, b int) int { return boolToInt(a > r[b]) },
	"gtri": func(r []int, a int, b int) int { return boolToInt(r[a] > b) },
	"gtrr": func(r []int, a int, b int) int { return boolToInt(r[a] > r[b]) },
	"eqir": func(r []int, a int, b int) int { return boolToInt(a == r[b]) },
	"eqri": func(r []int, a int, b int) int { return boolToInt(r[a] == b) },
	"eqrr": func(r []int, a int, b int) int { return boolToInt(r[a] == r[b]) },
}

type Instruction struct {
	name    string
	a, b, c int
}

var ipRegister int
var program []Instruction

func sumOfDivisors(number int) int {
	res := 0
	for i := 1; i <= number; i++ {
		if number%i == 0 {
			res += i
		}
	}
	return res
}

func run(firstRegister int) int {
	registers := []int{firstRegister, 0, 0, 0, 0, 0}
	ip := 0
	steps := 0
	for 0 <= ip && ip < len(program) {
		// The program jumps to the end to prepare a number, comes back to
		// instruction 1 and then adds up the divisors of that number with two
		// nested loops: far too slow to run, so do it directly
		if ip == 1 && steps > 1 {
			largest := registers[0]
			for _, register := range registers {
				largest = max(largest, register)
			}
			return sumOfDivisors(largest)
		}

		registers[ipRegister] = ip
		instruction := program[ip]
		registers[instruction.c] = operations[instruction.name](registers, instruction.a, instruction.b)
		ip = registers[ipRegister] + 1
		steps++
	}
	return registers[0]
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	lines := strings.Split(fileContent, "\n")
	ipRegister, _ = strconv.Atoi(strings.Split(lines[0], " ")[1])
	for _, line := range lines[1:] {
		words := strings.Split(line, " ")
		a, _ := strconv.Atoi(words[1])
		b, _ := strconv.Atoi(words[2])
		c, _ := strconv.Atoi(words[3])
		program = append(program, Instruction{words[0], a, b, c})
	}

	part1Res := run(0)
	part2Res := run(1)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
