package main

import (
	"fmt"
	"os"
	"slices"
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

var view []string

func isScaffold(x int, y int) bool {
	return 0 <= y && y < len(view) && 0 <= x && x < len(view[y]) && view[y][x] != '.'
}

func findPath() []string {
	// Walk straight for as long as possible, then turn to the only way left
	x, y := 0, 0
	for row := range view {
		for column := range view[row] {
			if view[row][column] == '^' {
				x, y = column, row
			}
		}
	}
	dx, dy := 0, -1
	path := []string{}
	for {
		// y grows downwards
		turn := ""
		if isScaffold(x+dy, y-dx) {
			turn = "L"
			dx, dy = dy, -dx
		} else if isScaffold(x-dy, y+dx) {
			turn = "R"
			dx, dy = -dy, dx
		} else {
			return path
		}
		steps := 0
		for isScaffold(x+dx, y+dy) {
			x += dx
			y += dy
			steps++
		}
		path = append(path, fmt.Sprintf("%s,%d", turn, steps))
	}
}

// Tries every way of splitting the path in at most 3 functions of 20 characters
func compress(path []string, position int, routine []string, functions [][]string) ([]string, [][]string, bool) {
	if position == len(path) {
		return routine, functions, true
	}
	if len(routine) == 10 {
		return nil, nil, false
	}
	names := []string{"A", "B", "C"}
	for i, function := range functions {
		end := position + len(function)
		if end <= len(path) && slices.Equal(path[position:end], function) {
			newRoutine := append(slices.Clone(routine), names[i])
			if foundRoutine, foundFunctions, found := compress(path, end, newRoutine, functions); found {
				return foundRoutine, foundFunctions, true
			}
		}
	}
	if len(functions) < 3 {
		for end := position + 1; end <= len(path); end++ {
			function := path[position:end]
			if len(strings.Join(function, ",")) > 20 {
				break
			}
			newRoutine := append(slices.Clone(routine), names[len(functions)])
			newFunctions := append(slices.Clone(functions), function)
			if foundRoutine, foundFunctions, found := compress(path, end, newRoutine, newFunctions); found {
				return foundRoutine, foundFunctions, true
			}
		}
	}
	return nil, nil, false
}

func main() {
	program := readProgram(os.Args[1])

	part1Res := 0

	camera := newIntcode(program)
	camera.run()
	text := ""
	for _, value := range camera.outputs {
		text += string(rune(value))
	}
	view = strings.Split(strings.TrimSpace(text), "\n")

	for y := range view {
		for x := range view[y] {
			if isScaffold(x, y) && isScaffold(x+1, y) && isScaffold(x-1, y) && isScaffold(x, y+1) && isScaffold(x, y-1) {
				part1Res += x * y
			}
		}
	}

	routine, functions, _ := compress(findPath(), 0, nil, nil)
	lines := []string{strings.Join(routine, ",")}
	for _, function := range functions {
		lines = append(lines, strings.Join(function, ","))
	}
	lines = append(lines, "n")

	robot := newIntcode(program)
	robot.memory[0] = 2
	for _, char := range strings.Join(lines, "\n") + "\n" {
		robot.inputs = append(robot.inputs, int(char))
	}
	robot.run()
	part2Res := robot.outputs[len(robot.outputs)-1]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
