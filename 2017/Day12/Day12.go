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

var pipes = map[int][]int{}

func findGroup(start int) map[int]bool {
	group := map[int]bool{start: true}
	pending := []int{start}
	for len(pending) > 0 {
		current := pending[len(pending)-1]
		pending = pending[:len(pending)-1]
		for _, other := range pipes[current] {
			if !group[other] {
				group[other] = true
				pending = append(pending, other)
			}
		}
	}
	return group
}

func main() {
	fileContent := readInput()

	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "2 <-> 0, 3, 4"
		sides := strings.Split(line, " <-> ")
		program, _ := strconv.Atoi(sides[0])
		for _, field := range strings.Split(sides[1], ", ") {
			other, _ := strconv.Atoi(field)
			pipes[program] = append(pipes[program], other)
		}
	}

	part1Res := len(findGroup(0))
	part2Res := 0

	pendingPrograms := map[int]bool{}
	for program := range pipes {
		pendingPrograms[program] = true
	}
	for len(pendingPrograms) > 0 {
		for program := range pendingPrograms { // any program of a group finds the same group
			for member := range findGroup(program) {
				delete(pendingPrograms, member)
			}
			break
		}
		part2Res++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
