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

type Cell [2]int

var moves = map[int]Cell{1: {0, -1}, 2: {0, 1}, 3: {-1, 0}, 4: {1, 0}}
var opposite = map[int]int{1: 2, 2: 1, 3: 4, 4: 3}

var droid *Intcode
var openCells = map[Cell]bool{{0, 0}: true}
var oxygen Cell

func send(command int) int {
	droid.inputs = append(droid.inputs, command)
	droid.run()
	return droid.outputs[len(droid.outputs)-1]
}

func explore(x int, y int) {
	// Depth first, walking back after every open cell, to know the whole map
	for command := 1; command <= 4; command++ {
		cell := Cell{x + moves[command][0], y + moves[command][1]}
		if openCells[cell] {
			continue
		}
		status := send(command)
		if status == 0 {
			continue
		}
		openCells[cell] = true
		if status == 2 {
			oxygen = cell
		}
		explore(cell[0], cell[1])
		send(opposite[command])
	}
}

func distancesFrom(start Cell) map[Cell]int {
	distances := map[Cell]int{start: 0}
	queue := []Cell{start}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		for _, move := range moves {
			cell := Cell{current[0] + move[0], current[1] + move[1]}
			if _, found := distances[cell]; openCells[cell] && !found {
				distances[cell] = distances[current] + 1
				queue = append(queue, cell)
			}
		}
	}
	return distances
}

func main() {
	program := readProgram(os.Args[1])
	droid = newIntcode(program)

	explore(0, 0)
	part1Res := distancesFrom(Cell{0, 0})[oxygen]
	part2Res := 0
	for _, distance := range distancesFrom(oxygen) {
		part2Res = max(part2Res, distance)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
