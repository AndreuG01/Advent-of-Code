package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

var program []int

func run(registerA, registerB, registerC int) []int {
	combo := func(operand int) int {
		switch operand {
		case 4:
			return registerA
		case 5:
			return registerB
		case 6:
			return registerC
		}
		return operand
	}
	divide := func(operand int) int {
		return registerA >> combo(operand)
	}

	instructionCounter := 0
	var outputs []int
	for instructionCounter < len(program) {
		opcode := program[instructionCounter]
		operand := program[instructionCounter+1]
		switch opcode {
		case 0:
			registerA = divide(operand)
		case 1:
			registerB ^= operand
		case 2:
			registerB = combo(operand) % 8
		case 3:
			if registerA != 0 {
				instructionCounter = operand
				continue
			}
		case 4:
			registerB ^= registerC
		case 5:
			outputs = append(outputs, combo(operand)%8)
		case 6:
			registerB = divide(operand)
		case 7:
			registerC = divide(operand)
		}
		instructionCounter += 2
	}
	return outputs
}

func main() {
	fileContent := readLines(os.Args[1])

	registerA, _ := strconv.Atoi(strings.Split(fileContent[0], ": ")[1])
	registerB, _ := strconv.Atoi(strings.Split(fileContent[1], ": ")[1])
	registerC, _ := strconv.Atoi(strings.Split(fileContent[2], ": ")[1])
	for _, num := range strings.Split(strings.Split(fileContent[4], ": ")[1], ",") {
		value, _ := strconv.Atoi(num)
		program = append(program, value)
	}

	var part1Res []string
	for _, val := range run(registerA, registerB, registerC) {
		part1Res = append(part1Res, strconv.Itoa(val))
	}
	fmt.Printf("Part 1 res: %s\n", strings.Join(part1Res, ","))

	// Part 2: the program is a loop that outputs one value and then divides A by
	// 8 (adv 3) until A is 0. So the last output only depends on the highest 3
	// bits of A, the one before it on the next 3 bits, and so on. Build A from
	// the end of the program backwards, 3 bits at a time, keeping every value
	// whose output matches the tail of the program seen so far.
	candidates := []int{0}
	for i := len(program) - 1; i >= 0; i-- {
		tail := program[i:]
		var nextCandidates []int
		for _, candidate := range candidates {
			for bits := 0; bits < 8; bits++ {
				if slices.Equal(run(candidate*8+bits, registerB, registerC), tail) {
					nextCandidates = append(nextCandidates, candidate*8+bits)
				}
			}
		}
		candidates = nextCandidates
	}

	part2Res := 0
	for _, a := range candidates {
		if a > 0 && (part2Res == 0 || a < part2Res) {
			part2Res = a
		}
	}
	if part2Res > 0 {
		fmt.Printf("Part 2 res: %d\n", part2Res)
	} else {
		fmt.Println("Part 2: no value of A makes this program output itself")
	}
}
