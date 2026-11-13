package main

import (
	"fmt"
	"math/bits"
	"os"
	"strconv"
	"strings"
)

var favourite int

func isOpen(x, y int) bool {
	number := x*x + 3*x + 2*x*y + y + y*y + favourite
	return bits.OnesCount(uint(number))%2 == 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	favourite, _ = strconv.Atoi(strings.TrimSpace(string(data)))

	part1Res := 0
	part2Res := 0

	// The example walks to another place
	target := [2]int{31, 39}
	if strings.Contains(os.Args[1], "example") {
		target = [2]int{7, 4}
	}

	steps := map[[2]int]int{{1, 1}: 0}
	queue := [][2]int{{1, 1}}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		x, y := current[0], current[1]
		if current == target {
			part1Res = steps[current]
		}
		// Stop once the target is found and every place within 50 steps is seen
		if part1Res != 0 && steps[current] > 50 {
			break
		}
		for _, next := range [][2]int{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}} {
			_, seen := steps[next]
			if next[0] >= 0 && next[1] >= 0 && !seen && isOpen(next[0], next[1]) {
				steps[next] = steps[current] + 1
				queue = append(queue, next)
			}
		}
	}

	for _, distance := range steps {
		if distance <= 50 {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
