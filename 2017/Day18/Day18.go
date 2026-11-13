package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

type Program struct {
	registers map[string]int
	position  int
	queue     []int
	sent      int
}

var program [][]string

func valueOf(registers map[string]int, operand string) int {
	if operand[0] >= 'a' && operand[0] <= 'z' {
		return registers[operand]
	}
	value, _ := strconv.Atoi(operand)
	return value
}

// Python's %: the result takes the sign of the divisor
func floorMod(a int, b int) int {
	return ((a % b) + b) % b
}

func arithmetic(registers map[string]int, name string, x string, y int) {
	switch name {
	case "set":
		registers[x] = y
	case "add":
		registers[x] += y
	case "mul":
		registers[x] *= y
	case "mod":
		registers[x] = floorMod(registers[x], y)
	}
}

func recoverFrequency() int {
	registers := map[string]int{}
	position := 0
	lastSound := 0
	for position >= 0 && position < len(program) {
		instruction := program[position]
		name, x := instruction[0], instruction[1]
		y := 0
		if len(instruction) > 2 {
			y = valueOf(registers, instruction[2])
		}
		if name == "snd" {
			lastSound = valueOf(registers, x)
		} else if name == "rcv" {
			if valueOf(registers, x) != 0 {
				return lastSound
			}
		} else if name == "jgz" {
			if valueOf(registers, x) > 0 {
				position += y
				continue
			}
		} else {
			arithmetic(registers, name, x, y)
		}
		position++
	}
	return lastSound
}

func runUntilBlocked(me *Program, other *Program) int {
	executed := 0
	registers := me.registers
	for me.position >= 0 && me.position < len(program) {
		instruction := program[me.position]
		name, x := instruction[0], instruction[1]
		y := 0
		if len(instruction) > 2 {
			y = valueOf(registers, instruction[2])
		}
		if name == "snd" {
			other.queue = append(other.queue, valueOf(registers, x))
			me.sent++
		} else if name == "rcv" {
			if len(me.queue) == 0 {
				return executed // wait for the other program
			}
			registers[x] = me.queue[0]
			me.queue = me.queue[1:]
		} else if name == "jgz" {
			if valueOf(registers, x) > 0 {
				me.position += y
				executed++
				continue
			}
		} else {
			arithmetic(registers, name, x, y)
		}
		me.position++
		executed++
	}
	return executed
}

func newProgram(programId int) *Program {
	return &Program{registers: map[string]int{"p": programId}}
}

func main() {
	for _, line := range strings.Split(readInput(), "\n") {
		program = append(program, strings.Fields(line))
	}

	part1Res := recoverFrequency()

	// Take turns until neither program can move: that is the deadlock
	program0 := newProgram(0)
	program1 := newProgram(1)
	for runUntilBlocked(program0, program1)+runUntilBlocked(program1, program0) > 0 {
	}
	part2Res := program1.sent

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
