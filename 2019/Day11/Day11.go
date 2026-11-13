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

var font = map[string]string{
	".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
	"#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
	"#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
	"#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
	"###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
	"#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
}

func readLetters(image []string) string {
	// Letters are 4 wide and 6 tall, with 1 empty column between them
	letters := ""
	for start := 0; start < len(image[0]); start += 5 {
		shape := ""
		for _, row := range image {
			for i := start; i < start+4; i++ {
				if i < len(row) {
					shape += string(row[i])
				} else {
					shape += "."
				}
			}
		}
		if strings.Contains(shape, "#") {
			if letter, found := font[shape]; found {
				letters += letter
			} else {
				letters += "?"
			}
		}
	}
	return letters
}

func paint(program []int, startColour int) map[[2]int]int {
	robot := newIntcode(program)
	panels := map[[2]int]int{{0, 0}: startColour}
	x, y := 0, 0
	dx, dy := 0, -1
	for !robot.halted {
		robot.inputs = append(robot.inputs, panels[[2]int{x, y}])
		robot.run()
		colour := robot.outputs[len(robot.outputs)-2]
		turn := robot.outputs[len(robot.outputs)-1]
		panels[[2]int{x, y}] = colour
		// y grows downwards
		if turn == 1 {
			dx, dy = -dy, dx
		} else {
			dx, dy = dy, -dx
		}
		x += dx
		y += dy
	}
	return panels
}

func main() {
	program := readProgram(os.Args[1])

	part1Res := len(paint(program, 0))

	panels := paint(program, 1)
	minX, minY, maxX := math.MaxInt, math.MaxInt, math.MinInt
	for panel, colour := range panels {
		if colour == 1 {
			minX = min(minX, panel[0])
			minY = min(minY, panel[1])
			maxX = max(maxX, panel[0])
		}
	}
	image := []string{}
	for y := minY; y < minY+6; y++ {
		row := ""
		for x := minX; x <= maxX; x++ {
			if panels[[2]int{x, y}] == 1 {
				row += "#"
			} else {
				row += "."
			}
		}
		image = append(image, row)
	}
	part2Res := readLetters(image)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
