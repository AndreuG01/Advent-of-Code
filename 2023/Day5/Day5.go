package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Mapping struct {
	destination, source, length int
}

type Range struct {
	start, end int // [start, end)
}

func numbers(text string) []int {
	res := []int{}
	for _, word := range strings.Fields(text) {
		num, _ := strconv.Atoi(word)
		res = append(res, num)
	}
	return res
}

func seedLocation(seed int, maps [][]Mapping) int {
	for _, currMap := range maps {
		for _, mapping := range currMap {
			if mapping.source <= seed && seed < mapping.source+mapping.length {
				seed += mapping.destination - mapping.source
				break
			}
		}
	}
	return seed
}

// Cut every range into the pieces each mapping moves. Whatever no mapping
// touches stays where it is
func mapRanges(ranges []Range, currMap []Mapping) []Range {
	moved := []Range{}
	for _, mapping := range currMap {
		remaining := []Range{}
		shift := mapping.destination - mapping.source
		for _, curr := range ranges {
			overlapStart := max(curr.start, mapping.source)
			overlapEnd := min(curr.end, mapping.source+mapping.length)
			if overlapStart >= overlapEnd {
				remaining = append(remaining, curr)
				continue
			}
			moved = append(moved, Range{overlapStart + shift, overlapEnd + shift})
			if curr.start < overlapStart {
				remaining = append(remaining, Range{curr.start, overlapStart})
			}
			if overlapEnd < curr.end {
				remaining = append(remaining, Range{overlapEnd, curr.end})
			}
		}
		ranges = remaining
	}
	return append(moved, ranges...)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	blocks := strings.Split(strings.TrimSpace(string(data)), "\n\n")

	_, seedsText, _ := strings.Cut(blocks[0], ": ")
	seeds := numbers(seedsText)

	maps := [][]Mapping{}
	for _, block := range blocks[1:] {
		currMap := []Mapping{}
		for _, line := range strings.Split(block, "\n")[1:] {
			nums := numbers(line)
			currMap = append(currMap, Mapping{nums[0], nums[1], nums[2]})
		}
		maps = append(maps, currMap)
	}

	part1Res := seedLocation(seeds[0], maps)
	for _, seed := range seeds {
		part1Res = min(part1Res, seedLocation(seed, maps))
	}

	// Part 2: the seeds line is made of (start, length) pairs
	ranges := []Range{}
	for i := 0; i < len(seeds); i += 2 {
		ranges = append(ranges, Range{seeds[i], seeds[i] + seeds[i+1]})
	}
	for _, currMap := range maps {
		ranges = mapRanges(ranges, currMap)
	}

	part2Res := ranges[0].start
	for _, curr := range ranges {
		part2Res = min(part2Res, curr.start)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
