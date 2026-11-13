package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func run(memory []int) int {
	ip := 0
	for memory[ip] != 99 {
		opcode, a, b, target := memory[ip], memory[ip+1], memory[ip+2], memory[ip+3]
		if opcode == 1 {
			memory[target] = memory[a] + memory[b]
		} else {
			memory[target] = memory[a] * memory[b]
		}
		ip += 4
	}
	return memory[0]
}

func runWith(program []int, noun int, verb int) int {
	memory := append([]int{}, program...)
	memory[1] = noun
	memory[2] = verb
	return run(memory)
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 0

	program := []int{}
	for _, value := range strings.Split(fileContent, ",") {
		number, _ := strconv.Atoi(value)
		program = append(program, number)
	}

	// The example is too short for the noun and verb of the puzzle: it runs as it is
	if len(program) <= 12 {
		part1Res = run(append([]int{}, program...))
	} else {
		part1Res = runWith(program, 12, 2)

		for noun := 0; noun < 100; noun++ {
			for verb := 0; verb < 100; verb++ {
				if runWith(program, noun, verb) == 19690720 {
					part2Res = 100*noun + verb
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
