package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type instruction struct {
	action byte
	value  int
}

var moves = map[byte][2]int{'N': {0, 1}, 'S': {0, -1}, 'E': {1, 0}, 'W': {-1, 0}}

func turnRight(x int, y int, degrees int) (int, int) {
	for i := 0; i < degrees/90; i++ {
		x, y = y, -x
	}
	return x, y
}

func degreesOf(line instruction) int {
	if line.action == 'R' {
		return line.value
	}
	return 360 - line.value
}

func abs(val int) int {
	if val < 0 {
		return -val
	}
	return val
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	instructions := []instruction{}
	for _, line := range strings.Split(fileContent, "\n") {
		value, _ := strconv.Atoi(line[1:])
		instructions = append(instructions, instruction{line[0], value})
	}

	// Part 1: (dX, dY) is the direction the ship is facing
	x, y := 0, 0
	dX, dY := 1, 0
	for _, line := range instructions {
		if move, ok := moves[line.action]; ok {
			x += move[0] * line.value
			y += move[1] * line.value
		} else if line.action == 'F' {
			x += dX * line.value
			y += dY * line.value
		} else {
			dX, dY = turnRight(dX, dY, degreesOf(line))
		}
	}
	part1Res := abs(x) + abs(y)

	// Part 2: the same, but N, S, E and W move the waypoint (wX, wY)
	x, y = 0, 0
	wX, wY := 10, 1
	for _, line := range instructions {
		if move, ok := moves[line.action]; ok {
			wX += move[0] * line.value
			wY += move[1] * line.value
		} else if line.action == 'F' {
			x += wX * line.value
			y += wY * line.value
		} else {
			wX, wY = turnRight(wX, wY, degreesOf(line))
		}
	}
	part2Res := abs(x) + abs(y)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
