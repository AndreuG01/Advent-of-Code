package main

import (
	"fmt"
	"math/bits"
	"os"
	"regexp"
	"slices"
	"strconv"
	"strings"
)

func boolToInt(value bool) int {
	if value {
		return 1
	}
	return 0
}

var operations = []func(r []int, a int, b int) int{
	func(r []int, a int, b int) int { return r[a] + r[b] },              // addr
	func(r []int, a int, b int) int { return r[a] + b },                 // addi
	func(r []int, a int, b int) int { return r[a] * r[b] },              // mulr
	func(r []int, a int, b int) int { return r[a] * b },                 // muli
	func(r []int, a int, b int) int { return r[a] & r[b] },              // banr
	func(r []int, a int, b int) int { return r[a] & b },                 // bani
	func(r []int, a int, b int) int { return r[a] | r[b] },              // borr
	func(r []int, a int, b int) int { return r[a] | b },                 // bori
	func(r []int, a int, b int) int { return r[a] },                     // setr
	func(r []int, a int, b int) int { return a },                        // seti
	func(r []int, a int, b int) int { return boolToInt(a > r[b]) },      // gtir
	func(r []int, a int, b int) int { return boolToInt(r[a] > b) },      // gtri
	func(r []int, a int, b int) int { return boolToInt(r[a] > r[b]) },   // gtrr
	func(r []int, a int, b int) int { return boolToInt(a == r[b]) },     // eqir
	func(r []int, a int, b int) int { return boolToInt(r[a] == b) },     // eqri
	func(r []int, a int, b int) int { return boolToInt(r[a] == r[b]) },  // eqrr
}

func run(operation int, registers []int, a int, b int, c int) []int {
	result := slices.Clone(registers)
	result[c] = operations[operation](registers, a, b)
	return result
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	// The samples and the test program are separated by a few empty lines
	parts := strings.Split(fileContent, "\n\n\n\n")
	samples := strings.Split(parts[0], "\n\n")
	program := []string{}
	if len(parts) > 1 {
		program = strings.Split(parts[1], "\n")
	}

	// possible[opcode] = the operations that fit every sample seen with that
	// opcode, as a bit mask over the list of operations
	all := uint32(1<<len(operations) - 1)
	possible := map[int]uint32{}
	number := regexp.MustCompile(`\d+`)
	for _, sample := range samples {
		numbers := []int{}
		for _, text := range number.FindAllString(sample, -1) {
			value, _ := strconv.Atoi(text)
			numbers = append(numbers, value)
		}
		before, after := numbers[:4], numbers[8:]
		opcode, a, b, c := numbers[4], numbers[5], numbers[6], numbers[7]

		matching := uint32(0)
		for operation := range operations {
			if slices.Equal(run(operation, before, a, b, c), after) {
				matching |= 1 << operation
			}
		}
		if bits.OnesCount32(matching) >= 3 {
			part1Res++
		}
		if _, seen := possible[opcode]; !seen {
			possible[opcode] = all
		}
		possible[opcode] &= matching
	}

	// An opcode with a single option takes that option away from the others
	opcodes := map[int]int{}
	for {
		single := -1
		for opcode, names := range possible {
			if bits.OnesCount32(names) == 1 {
				single = opcode
			}
		}
		if single < 0 {
			break
		}
		name := possible[single]
		delete(possible, single)
		opcodes[single] = bits.TrailingZeros32(name)
		for opcode := range possible {
			possible[opcode] &^= name
		}
	}

	registers := []int{0, 0, 0, 0}
	for _, line := range program {
		values := []int{}
		for _, text := range strings.Split(line, " ") {
			value, _ := strconv.Atoi(text)
			values = append(values, value)
		}
		registers = run(opcodes[values[0]], registers, values[1], values[2], values[3])
	}
	part2Res = registers[0]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
