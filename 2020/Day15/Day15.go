package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func numberSpoken(numbers []int, turns int) int {
	// lastTurn[n] = the last turn n was spoken, without the most recent number.
	// A number can't be higher than the turns, so a slice is faster than a map
	lastTurn := make([]int32, max(turns, slices.Max(numbers)+1))
	for i, val := range numbers[:len(numbers)-1] {
		lastTurn[val] = int32(i + 1)
	}
	last := numbers[len(numbers)-1]
	for turn := len(numbers); turn < turns; turn++ {
		spoken := 0
		if lastTurn[last] != 0 {
			spoken = turn - int(lastTurn[last])
		}
		lastTurn[last] = int32(turn)
		last = spoken
	}
	return last
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	numbers := []int{}
	for _, text := range strings.Split(fileContent, ",") {
		number, _ := strconv.Atoi(text)
		numbers = append(numbers, number)
	}

	part1Res := numberSpoken(numbers, 2020)
	part2Res := numberSpoken(numbers, 30000000)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
