package main

import (
	"fmt"
	"os"
	"regexp"
	"slices"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func gcd(a int, b int) int {
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

func stepAxis(position []int, velocity []int) {
	for i := range position {
		for j := range position {
			if position[i] < position[j] {
				velocity[i]++
			} else if position[i] > position[j] {
				velocity[i]--
			}
		}
	}
	for i := range position {
		position[i] += velocity[i]
	}
}

func energy(positions [][]int, velocities [][]int) int {
	total := 0
	for i := range positions {
		potential, kinetic := 0, 0
		for axis := 0; axis < 3; axis++ {
			potential += abs(positions[i][axis])
			kinetic += abs(velocities[i][axis])
		}
		total += potential * kinetic
	}
	return total
}

func axisValues(moons [][]int, axis int) []int {
	values := []int{}
	for _, moon := range moons {
		values = append(values, moon[axis])
	}
	return values
}

func axisPeriod(positions [][]int, axis int) int {
	// Every step can be undone, so the first repeated state is the initial one
	position := axisValues(positions, axis)
	velocity := make([]int, len(position))
	start := slices.Clone(position)
	still := make([]int, len(position))
	steps := 0
	for {
		stepAxis(position, velocity)
		steps++
		if slices.Equal(position, start) && slices.Equal(velocity, still) {
			return steps
		}
	}
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 1

	number := regexp.MustCompile(`-?\d+`)
	positions := [][]int{}
	velocities := [][]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		moon := []int{}
		for _, value := range number.FindAllString(line, -1) {
			coordinate, _ := strconv.Atoi(value)
			moon = append(moon, coordinate)
		}
		positions = append(positions, moon)
		velocities = append(velocities, make([]int, 3))
	}

	// The axes don't depend on each other
	moved := [][]int{}
	for _, moon := range positions {
		moved = append(moved, slices.Clone(moon))
	}
	for axis := 0; axis < 3; axis++ {
		position := axisValues(moved, axis)
		velocity := axisValues(velocities, axis)
		for i := 0; i < 1000; i++ {
			stepAxis(position, velocity)
		}
		for i := range moved {
			moved[i][axis] = position[i]
			velocities[i][axis] = velocity[i]
		}
	}
	part1Res = energy(moved, velocities)

	for axis := 0; axis < 3; axis++ {
		period := axisPeriod(positions, axis)
		part2Res = part2Res * period / gcd(part2Res, period)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
