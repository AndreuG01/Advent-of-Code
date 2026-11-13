package main

import (
	"fmt"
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

func main() {
	program := readProgram(os.Args[1])

	part1Res := 0
	part2Res := 0

	computers := []*Intcode{}
	for address := 0; address < 50; address++ {
		computer := newIntcode(program)
		computer.inputs = append(computer.inputs, address)
		computers = append(computers, computer)
	}

	natFull := false
	natX, natY := 0, 0
	lastSet := false
	lastY := 0
	for part2Res == 0 {
		idle := true
		for _, computer := range computers {
			if len(computer.inputs) > 0 {
				idle = false
			} else {
				computer.inputs = append(computer.inputs, -1)
			}
			computer.run()
			for i := 0; i+2 < len(computer.outputs); i += 3 {
				idle = false
				destination, x, y := computer.outputs[i], computer.outputs[i+1], computer.outputs[i+2]
				if destination == 255 {
					if !natFull {
						part1Res = y
					}
					natFull = true
					natX, natY = x, y
				} else {
					computers[destination].inputs = append(computers[destination].inputs, x, y)
				}
			}
			computer.outputs = nil
		}

		if idle && natFull {
			if lastSet && natY == lastY {
				part2Res = lastY
			}
			lastSet = true
			lastY = natY
			computers[0].inputs = append(computers[0].inputs, natX, natY)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
