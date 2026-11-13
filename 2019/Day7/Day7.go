package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func readProgram(path string) []int {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	program := []int{}
	for _, value := range strings.Split(strings.TrimSpace(string(data)), ",") {
		number, _ := strconv.Atoi(value)
		program = append(program, number)
	}
	return program
}

type Intcode struct {
	memory  []int
	ip      int
	base    int
	inputs  []int
	outputs []int
	halted  bool
}

func newIntcode(program []int) *Intcode {
	return &Intcode{memory: append([]int{}, program...)}
}

func (c *Intcode) get(address int) int {
	if address < len(c.memory) {
		return c.memory[address]
	}
	return 0
}

func (c *Intcode) set(address int, value int) {
	if address >= len(c.memory) {
		c.memory = append(c.memory, make([]int, address+1-len(c.memory))...)
	}
	c.memory[address] = value
}

func (c *Intcode) address(offset int) int {
	// The digits above the opcode give the mode of each parameter
	divisor := 10
	for i := 0; i < offset; i++ {
		divisor *= 10
	}
	mode := c.get(c.ip) / divisor % 10
	if mode == 0 {
		return c.get(c.ip + offset)
	}
	if mode == 1 {
		return c.ip + offset
	}
	return c.base + c.get(c.ip+offset)
}

// Runs until the program halts, or until it needs an input it doesn't have
func (c *Intcode) run() {
	for {
		opcode := c.get(c.ip) % 100
		if opcode == 99 {
			c.halted = true
			return
		}
		if opcode == 3 && len(c.inputs) == 0 {
			return
		}
		switch opcode {
		case 1, 2, 7, 8:
			a := c.get(c.address(1))
			b := c.get(c.address(2))
			value := 0
			if opcode == 1 {
				value = a + b
			} else if opcode == 2 {
				value = a * b
			} else if (opcode == 7 && a < b) || (opcode == 8 && a == b) {
				value = 1
			}
			c.set(c.address(3), value)
			c.ip += 4
		case 3:
			c.set(c.address(1), c.inputs[0])
			c.inputs = c.inputs[1:]
			c.ip += 2
		case 4:
			c.outputs = append(c.outputs, c.get(c.address(1)))
			c.ip += 2
		case 5, 6:
			condition := c.get(c.address(1)) != 0
			if condition == (opcode == 5) {
				c.ip = c.get(c.address(2))
			} else {
				c.ip += 3
			}
		case 9:
			c.base += c.get(c.address(1))
			c.ip += 2
		}
	}
}

func permutations(values []int) [][]int {
	if len(values) == 0 {
		return [][]int{{}}
	}
	result := [][]int{}
	for i, value := range values {
		rest := append(append([]int{}, values[:i]...), values[i+1:]...)
		for _, order := range permutations(rest) {
			result = append(result, append([]int{value}, order...))
		}
	}
	return result
}

func amplify(program []int, phases []int) int {
	amplifiers := []*Intcode{}
	for _, phase := range phases {
		amplifier := newIntcode(program)
		amplifier.inputs = append(amplifier.inputs, phase)
		amplifiers = append(amplifiers, amplifier)
	}

	// With phases 5 to 9 the last output goes back to the first amplifier
	// until they halt. With 0 to 4 they halt on the first round
	signal := 0
	for !amplifiers[len(amplifiers)-1].halted {
		for _, amplifier := range amplifiers {
			amplifier.inputs = append(amplifier.inputs, signal)
			amplifier.run()
			signal = amplifier.outputs[len(amplifier.outputs)-1]
		}
	}
	return signal
}

func bestSignal(program []int, phases []int) int {
	best := math.MinInt
	for _, order := range permutations(phases) {
		best = max(best, amplify(program, order))
	}
	return best
}

func main() {
	program := readProgram(os.Args[1])

	part1Res := bestSignal(program, []int{0, 1, 2, 3, 4})
	part2Res := bestSignal(program, []int{5, 6, 7, 8, 9})

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
