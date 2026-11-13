package main

import (
	"fmt"
	"os"
	"slices"
	"strings"
)

const generations = 50000000000

var rules = map[string]bool{}

// The pots with a plant are kept in order
func nextGeneration(pots []int) []int {
	hasPlant := map[int]bool{}
	for _, pot := range pots {
		hasPlant[pot] = true
	}

	newPots := []int{}
	for pot := pots[0] - 2; pot <= pots[len(pots)-1]+2; pot++ {
		pattern := []byte(".....")
		for i := -2; i <= 2; i++ {
			if hasPlant[pot+i] {
				pattern[i+2] = '#'
			}
		}
		if rules[string(pattern)] {
			newPots = append(newPots, pot)
		}
	}
	return newPots
}

// The plants without their position
func shape(pots []int) []int {
	res := []int{}
	for _, pot := range pots {
		res = append(res, pot-pots[0])
	}
	return res
}

func sum(pots []int) int {
	res := 0
	for _, pot := range pots {
		res += pot
	}
	return res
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

	lines := strings.Split(fileContent, "\n")
	initial := strings.Split(lines[0], ": ")[1]

	// Only the rules that grow a plant matter
	for _, line := range lines[2:] {
		parts := strings.Split(line, " => ")
		if parts[1] == "#" {
			rules[parts[0]] = true
		}
	}

	pots := []int{}
	for i, pot := range initial {
		if pot == '#' {
			pots = append(pots, i)
		}
	}

	generation := 0
	for {
		newPots := nextGeneration(pots)
		generation++

		if generation == 20 {
			part1Res = sum(newPots)
		}

		// Once the shape stops changing it only slides sideways every generation
		if generation > 20 && slices.Equal(shape(newPots), shape(pots)) {
			shift := newPots[0] - pots[0]
			part2Res = sum(newPots) + (generations-generation)*shift*len(newPots)
			break
		}
		pots = newPots
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
