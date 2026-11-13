package main

import (
	"fmt"
	"os"
	"regexp"
	"sort"
	"strings"
)

const maxPairs = 10

// Elements are interchangeable, so the state only keeps the sorted pairs of
// floors (generator, chip): this is what makes the search small enough
type state struct {
	elevator int
	pairs    [maxPairs][2]int
}

var numFloors int

func isSafe(pairs [][2]int) bool {
	generatorFloors := map[int]bool{}
	for _, pair := range pairs {
		generatorFloors[pair[0]] = true
	}
	// A chip away from its generator is fried if any other generator is there
	for _, pair := range pairs {
		if pair[0] != pair[1] && generatorFloors[pair[1]] {
			return false
		}
	}
	return true
}

func sortPairs(pairs [][2]int) {
	sort.Slice(pairs, func(i, j int) bool {
		if pairs[i][0] != pairs[j][0] {
			return pairs[i][0] < pairs[j][0]
		}
		return pairs[i][1] < pairs[j][1]
	})
}

func nextStates(current state, count int) []state {
	// Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
	items := [][2]int{}
	for i := 0; i < count; i++ {
		for kind := 0; kind < 2; kind++ {
			if current.pairs[i][kind] == current.elevator {
				items = append(items, [2]int{i, kind})
			}
		}
	}

	res := []state{}
	for _, newFloor := range []int{current.elevator - 1, current.elevator + 1} {
		if newFloor < 0 || newFloor >= numFloors {
			continue
		}
		for a := 0; a < len(items); a++ {
			for b := a; b < len(items); b++ { // a == b carries a single item
				next := current
				next.elevator = newFloor
				next.pairs[items[a][0]][items[a][1]] = newFloor
				next.pairs[items[b][0]][items[b][1]] = newFloor
				sortPairs(next.pairs[:count])
				if isSafe(next.pairs[:count]) {
					res = append(res, next)
				}
			}
		}
	}
	return res
}

func minSteps(pairs [][2]int) int {
	count := len(pairs)
	start := state{}
	copy(start.pairs[:], pairs)
	sortPairs(start.pairs[:count])

	goal := state{elevator: numFloors - 1}
	for i := 0; i < count; i++ {
		goal.pairs[i] = [2]int{numFloors - 1, numFloors - 1}
	}

	seen := map[state]bool{start: true}
	queue := []state{start}
	for steps := 0; len(queue) > 0; steps++ {
		nextQueue := []state{}
		for _, current := range queue {
			if current == goal {
				return steps
			}
			for _, newState := range nextStates(current, count) {
				if !seen[newState] {
					seen[newState] = true
					nextQueue = append(nextQueue, newState)
				}
			}
		}
		queue = nextQueue
	}
	return -1
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	numFloors = len(lines)

	// For each element, the floors of its generator and of its microchip
	elements := map[string]*[2]int{}
	element := func(name string) *[2]int {
		if elements[name] == nil {
			elements[name] = &[2]int{}
		}
		return elements[name]
	}
	generator := regexp.MustCompile(`(\w+) generator`)
	microchip := regexp.MustCompile(`(\w+)-compatible microchip`)
	for floor, line := range lines {
		for _, match := range generator.FindAllStringSubmatch(line, -1) {
			element(match[1])[0] = floor
		}
		for _, match := range microchip.FindAllStringSubmatch(line, -1) {
			element(match[1])[1] = floor
		}
	}

	pairs := [][2]int{}
	for _, pair := range elements {
		pairs = append(pairs, *pair)
	}

	part1Res := minSteps(pairs)
	// Part 2: two more elements, with generator and chip on the first floor
	part2Res := minSteps(append(pairs, [2]int{0, 0}, [2]int{0, 0}))

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
