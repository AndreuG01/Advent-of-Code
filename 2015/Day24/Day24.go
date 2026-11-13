package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func sum(weights []int) int {
	total := 0
	for _, weight := range weights {
		total += weight
	}
	return total
}

func prod(weights []int) int {
	total := 1
	for _, weight := range weights {
		total *= weight
	}
	return total
}

func without(weights, group []int) []int {
	rest := append([]int{}, weights...)
	for _, weight := range group {
		for i, other := range rest {
			if other == weight {
				rest = append(rest[:i], rest[i+1:]...)
				break
			}
		}
	}
	return rest
}

// Calls found with every group of this size that adds up to target, until it returns true
func combinations(weights []int, size, target int, group []int, found func([]int) bool) bool {
	if size == 0 {
		return target == 0 && found(group)
	}
	for i := 0; i+size <= len(weights); i++ {
		if weights[i] > target {
			continue
		}
		if combinations(weights[i+1:], size-1, target-weights[i], append(group, weights[i]), found) {
			return true
		}
	}
	return false
}

func canSplit(weights []int, numGroups, target int) bool {
	if numGroups == 1 {
		return sum(weights) == target
	}
	for size := 1; size <= len(weights); size++ {
		if combinations(weights, size, target, nil, func(group []int) bool {
			return canSplit(without(weights, group), numGroups-1, target)
		}) {
			return true
		}
	}
	return false
}

func bestEntanglement(weights []int, numGroups int) int {
	target := sum(weights) / numGroups
	// Sizes go up, so the first size with a valid group has the fewest packages
	for size := 1; size <= len(weights); size++ {
		groups := [][]int{}
		combinations(weights, size, target, nil, func(group []int) bool {
			groups = append(groups, append([]int{}, group...))
			return false
		})
		sort.Slice(groups, func(i, j int) bool { return prod(groups[i]) < prod(groups[j]) })
		for _, group := range groups {
			// The rest of the packages also have to split into equal groups
			if canSplit(without(weights, group), numGroups-1, target) {
				return prod(group)
			}
		}
	}
	return 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	weights := []int{}
	for _, line := range strings.Fields(string(data)) {
		weight, _ := strconv.Atoi(line)
		weights = append(weights, weight)
	}

	fmt.Printf("Part 1 res: %d\n", bestEntanglement(weights, 3))
	fmt.Printf("Part 2 res: %d\n", bestEntanglement(weights, 4))
}
