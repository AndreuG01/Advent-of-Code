package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func allZero(nums []int) bool {
	for _, num := range nums {
		if num != 0 {
			return false
		}
	}
	return true
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	part1Res := 0
	part2Res := 0

	for _, line := range lines {
		nums := []int{}
		for _, val := range strings.Fields(line) {
			num, _ := strconv.Atoi(val)
			nums = append(nums, num)
		}

		sequences := [][]int{nums}
		for !allZero(sequences[len(sequences)-1]) {
			last := sequences[len(sequences)-1]
			curr := make([]int, len(last)-1)
			for i := range curr {
				curr[i] = last[i+1] - last[i]
			}
			sequences = append(sequences, curr)
		}

		// Extrapolating forwards and backwards, from the bottom row to the top one
		forwards := 0
		backwards := 0
		for i := len(sequences) - 2; i >= 0; i-- {
			sequence := sequences[i]
			forwards = sequence[len(sequence)-1] + forwards
			backwards = sequence[0] - backwards
		}
		part1Res += forwards
		part2Res += backwards
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
