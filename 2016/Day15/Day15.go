package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

func firstTime(discs [][2]int) int {
	time := 0
	step := 1
	for i, disc := range discs {
		positions, start := disc[0], disc[1]
		// The capsule reaches disc i at time + i + 1. Moving by the product of the
		// sizes of the discs already solved keeps those at position 0
		for (start+time+i+1)%positions != 0 {
			time += step
		}
		step *= positions
	}
	return time
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	digits := regexp.MustCompile(`\d+`)
	discs := [][2]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
		numbers := digits.FindAllString(line, -1)
		positions, _ := strconv.Atoi(numbers[1])
		start, _ := strconv.Atoi(numbers[3])
		discs = append(discs, [2]int{positions, start})
	}

	part1Res := firstTime(discs)
	part2Res := firstTime(append(discs, [2]int{11, 0}))

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
