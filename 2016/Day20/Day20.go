package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	// The example uses a smaller range of addresses
	maxIp := 4294967295
	if strings.Contains(os.Args[1], "example") {
		maxIp = 9
	}

	ranges := [][2]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		numbers := strings.Split(line, "-")
		start, _ := strconv.Atoi(numbers[0])
		end, _ := strconv.Atoi(numbers[1])
		ranges = append(ranges, [2]int{start, end})
	}
	sort.Slice(ranges, func(i, j int) bool { return ranges[i][0] < ranges[j][0] })

	lowest := -1
	nextFree := 0 // lowest address not blocked by the ranges seen so far
	for _, current := range ranges {
		if current[0] > nextFree {
			if lowest == -1 {
				lowest = nextFree
			}
			part2Res += current[0] - nextFree
		}
		nextFree = max(nextFree, current[1]+1)
	}

	part2Res += max(0, maxIp+1-nextFree)
	part1Res = lowest
	if lowest == -1 {
		part1Res = nextFree
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
