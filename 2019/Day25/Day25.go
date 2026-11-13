package main

import (
	"fmt"
	"os"
	"regexp"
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

// Taking any of these ends the game
var dangerous = []string{"infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"}
var opposite = map[string]string{"north": "south", "south": "north", "east": "west", "west": "east"}

var roomName = regexp.MustCompile(`== (.+) ==`)
var passcode = regexp.MustCompile(`typing (\d+)`)

var droid *Intcode
var visited = map[string]bool{}
var carried = []string{}
var checkpointPath = []string{}
var floorDirection = ""

func send(command string) string {
	if command != "" {
		for _, char := range command + "\n" {
			droid.inputs = append(droid.inputs, int(char))
		}
	}
	droid.run()
	text := ""
	for _, value := range droid.outputs {
		text += string(rune(value))
	}
	droid.outputs = nil
	return text
}

func parseRoom(text string) (string, []string, []string) {
	names := roomName.FindAllStringSubmatch(text, -1)
	name := names[len(names)-1][1]
	doors := []string{}
	items := []string{}
	inItems := false
	for _, line := range strings.Split(text, "\n") {
		if line == "Doors here lead:" {
			inItems = false
		} else if line == "Items here:" {
			inItems = true
		} else if strings.HasPrefix(line, "- ") {
			if inItems {
				items = append(items, line[2:])
			} else {
				doors = append(doors, line[2:])
			}
		}
	}
	return name, doors, items
}

func explore(text string, path []string) {
	// Walks every room picking up everything safe, and comes back
	name, doors, items := parseRoom(text)
	visited[name] = true
	for _, item := range items {
		if !slices.Contains(dangerous, item) {
			send("take " + item)
			carried = append(carried, item)
		}
	}
	if name == "Security Checkpoint" {
		// The only door that isn't the way back goes to the floor that weighs us
		checkpointPath = slices.Clone(path)
		for _, door := range doors {
			if door != opposite[path[len(path)-1]] {
				floorDirection = door
				break
			}
		}
		return
	}
	for _, door := range doors {
		if len(path) > 0 && door == opposite[path[len(path)-1]] {
			continue
		}
		nextRoom := send(door)
		nextName, _, _ := parseRoom(nextRoom)
		if !visited[nextName] {
			explore(nextRoom, append(slices.Clone(path), door))
		}
		send(opposite[door])
	}
}

func main() {
	program := readProgram(os.Args[1])
	droid = newIntcode(program)

	part1Res := 0

	explore(send(""), []string{})
	for _, direction := range checkpointPath {
		send(direction)
	}

	// Try every combination of items on the floor
	for _, item := range carried {
		send("drop " + item)
	}
	holding := 0
	for combination := 0; combination < 1<<len(carried); combination++ {
		for i, item := range carried {
			bit := 1 << i
			if holding&bit != 0 && combination&bit == 0 {
				send("drop " + item)
			} else if holding&bit == 0 && combination&bit != 0 {
				send("take " + item)
			}
		}
		holding = combination
		answer := passcode.FindStringSubmatch(send(floorDirection))
		if answer != nil {
			part1Res, _ = strconv.Atoi(answer[1])
			break
		}
	}

	// Part 2 has no puzzle: its star only needs the other 49 stars
	part2Res := "Merry Christmas"

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
