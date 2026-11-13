package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func groveCoordinates(numbers []int, key, rounds int) int {
	n := len(numbers)
	// Numbers repeat, so what moves around are their original positions
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}

	for round := 0; round < rounds; round++ {
		for i := 0; i < n; i++ {
			position := slices.Index(order, i)
			order = slices.Delete(order, position, position+1)
			target := (position + numbers[i]*key) % (n - 1)
			if target < 0 {
				target += n - 1
			}
			order = slices.Insert(order, target, i)
		}
	}

	zeroPosition := slices.Index(order, slices.Index(numbers, 0))
	res := 0
	for _, offset := range []int{1000, 2000, 3000} {
		res += numbers[order[(zeroPosition+offset)%n]] * key
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	numbers := []int{}
	for _, text := range strings.Fields(string(data)) {
		num, _ := strconv.Atoi(text)
		numbers = append(numbers, num)
	}

	part1Res := groveCoordinates(numbers, 1, 1)
	part2Res := groveCoordinates(numbers, 811589153, 10)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
