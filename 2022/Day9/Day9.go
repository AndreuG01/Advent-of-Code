package main

import (
	"fmt"
	"os"
	"strings"
)

type Move struct {
	direction string
	steps     int
}

func sign(n int) int {
	if n > 0 {
		return 1
	}
	if n < 0 {
		return -1
	}
	return 0
}

func abs(n int) int {
	if n < 0 {
		return -n
	}
	return n
}

// follow moves tail one step towards head, if they are no longer touching
func follow(head, tail *[2]int) {
	dx := head[0] - tail[0]
	dy := head[1] - tail[1]
	if abs(dx) > 1 || abs(dy) > 1 {
		tail[0] += sign(dx)
		tail[1] += sign(dy)
	}
}

func simulate(moves []Move, numKnots int) int {
	positions := make([][2]int, numKnots)
	tailPos := map[[2]int]bool{{0, 0}: true}

	for _, move := range moves {
		for i := 0; i < move.steps; i++ {
			switch move.direction {
			case "U":
				positions[0][1]++
			case "D":
				positions[0][1]--
			case "R":
				positions[0][0]++
			default:
				positions[0][0]--
			}

			for j := 1; j < numKnots; j++ {
				follow(&positions[j-1], &positions[j])
			}
			tailPos[positions[numKnots-1]] = true
		}
	}
	return len(tailPos)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	moves := []Move{}
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		var move Move
		fmt.Sscanf(line, "%s %d", &move.direction, &move.steps)
		moves = append(moves, move)
	}

	part1Res := simulate(moves, 2)
	part2Res := simulate(moves, 10)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
