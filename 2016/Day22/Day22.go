package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

type point struct{ x, y int }

type node struct{ size, used int }

type state struct {
	hole, data point
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	digits := regexp.MustCompile(`\d+`)
	nodes := map[point]node{}
	for _, line := range strings.Split(fileContent, "\n") {
		if strings.HasPrefix(line, "/dev") {
			// e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
			numbers := []int{}
			for _, text := range digits.FindAllString(line, 4) {
				number, _ := strconv.Atoi(text)
				numbers = append(numbers, number)
			}
			nodes[point{numbers[0], numbers[1]}] = node{numbers[2], numbers[3]}
		}
	}

	for a, nodeA := range nodes {
		for b, nodeB := range nodes {
			if a != b && nodeA.used != 0 && nodeA.used <= nodeB.size-nodeB.used {
				part1Res++
			}
		}
	}

	// Part 2: there's only one empty node, and data can only move into it, so moving
	// data is the same as moving the hole. Nodes with more data than the hole's size
	// never fit anywhere: they are walls
	empty := point{}
	goal := point{}
	for position, current := range nodes {
		if current.used == 0 {
			empty = position
		}
		if position.y == 0 && position.x > goal.x {
			goal = position
		}
	}
	holeSize := nodes[empty].size

	start := state{empty, goal}
	steps := map[state]int{start: 0}
	queue := []state{start}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		if current.data == (point{0, 0}) {
			part2Res = steps[current]
			break
		}
		x, y := current.hole.x, current.hole.y
		for _, next := range []point{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}} {
			if neighbour, found := nodes[next]; found && neighbour.used <= holeSize {
				// The data of next goes to the hole: if it's the goal data, it moves too
				newData := current.data
				if next == current.data {
					newData = current.hole
				}
				newState := state{next, newData}
				if _, seen := steps[newState]; !seen {
					steps[newState] = steps[current] + 1
					queue = append(queue, newState)
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
