package main

import (
	"fmt"
	"os"
	"strings"
)

// A set of steps is a bit mask, with A as bit 0
var requirements [26]uint32
var steps uint32

func available(done uint32, started uint32) []int {
	res := []int{}
	for s := 0; s < 26; s++ {
		isStep := steps&(1<<s) != 0
		if isStep && started&(1<<s) == 0 && requirements[s]&^done == 0 {
			res = append(res, s)
		}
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

	part1Res := ""
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		words := strings.Split(line, " ")
		before, after := int(words[1][0]-'A'), int(words[7][0]-'A')
		requirements[after] |= 1 << before
		steps |= 1<<before | 1<<after
	}

	order := uint32(0)
	for order != steps {
		next := available(order, order)[0]
		order |= 1 << next
		part1Res += string(rune('A' + next))
	}

	// The example has fewer workers and shorter steps than the real input
	workers, baseTime := 5, 60
	if strings.Contains(os.Args[1], "example") {
		workers, baseTime = 2, 0
	}

	done := uint32(0)
	started := uint32(0)
	running := map[int]int{} // step -> second it ends
	second := 0
	for done != steps {
		for _, step := range available(done, started) {
			if len(running) < workers {
				running[step] = second + baseTime + step + 1
				started |= 1 << step
			}
		}

		// Jump to the moment the next step ends
		second = 1 << 60
		for _, end := range running {
			second = min(second, end)
		}
		for step, end := range running {
			if end == second {
				delete(running, step)
				done |= 1 << step
			}
		}
	}
	part2Res = second

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
