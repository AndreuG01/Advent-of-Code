package main

import (
	"fmt"
	"math/bits"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	nums := []int{}
	for _, elem := range strings.Fields(string(data)) {
		num, _ := strconv.Atoi(elem)
		nums = append(nums, num)
	}

	target := 150
	if strings.Contains(os.Args[1], "example") {
		target = 25
	}

	// Each bit of the mask is one container, so two of the same size stay different
	bySize := make([]int, len(nums)+1)
	for mask := 1; mask < 1<<len(nums); mask++ {
		total := 0
		for i, num := range nums {
			if mask>>i&1 == 1 {
				total += num
			}
		}
		if total == target {
			bySize[bits.OnesCount(uint(mask))]++
		}
	}

	part1Res := 0
	part2Res := 0
	for _, currRes := range bySize {
		part1Res += currRes

		// Part 2: sizes go up, so the first size with a match is the minimum
		if part2Res == 0 {
			part2Res = currRes
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
