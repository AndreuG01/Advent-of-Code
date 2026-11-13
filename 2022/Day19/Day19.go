package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
)

func ceilDiv(a, b int) int {
	if a <= 0 {
		return 0
	}
	return (a + b - 1) / b
}

func mostGeodes(blueprint []int, totalTime int) int {
	oreOre, clayOre, obsidianOre := blueprint[1], blueprint[2], blueprint[3]
	obsidianClay, geodeOre, geodeObsidian := blueprint[4], blueprint[5], blueprint[6]
	maxOre := max(oreOre, clayOre, obsidianOre, geodeOre)
	best := 0

	// Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
	// A geode robot is counted as all the geodes it will open, so geodes need no other state.
	var search func(time, ore, clay, obsidian, oreRobots, clayRobots, obsidianRobots, geodes int)
	search = func(time, ore, clay, obsidian, oreRobots, clayRobots, obsidianRobots, geodes int) {
		best = max(best, geodes)
		// Even building a geode robot every minute from now on would not be enough
		if geodes+time*(time-1)/2 <= best {
			return
		}

		if obsidianRobots > 0 {
			wait := max(ceilDiv(geodeOre-ore, oreRobots), ceilDiv(geodeObsidian-obsidian, obsidianRobots)) + 1
			if wait < time {
				search(time-wait, ore+oreRobots*wait-geodeOre, clay+clayRobots*wait,
					obsidian+obsidianRobots*wait-geodeObsidian, oreRobots, clayRobots, obsidianRobots, geodes+time-wait)
			}
		}
		if clayRobots > 0 && obsidianRobots < geodeObsidian {
			wait := max(ceilDiv(obsidianOre-ore, oreRobots), ceilDiv(obsidianClay-clay, clayRobots)) + 1
			if wait < time {
				search(time-wait, ore+oreRobots*wait-obsidianOre, clay+clayRobots*wait-obsidianClay,
					obsidian+obsidianRobots*wait, oreRobots, clayRobots, obsidianRobots+1, geodes)
			}
		}
		// No need for more robots of a type than what can be spent in a minute
		if clayRobots < obsidianClay {
			wait := ceilDiv(clayOre-ore, oreRobots) + 1
			if wait < time {
				search(time-wait, ore+oreRobots*wait-clayOre, clay+clayRobots*wait,
					obsidian+obsidianRobots*wait, oreRobots, clayRobots+1, obsidianRobots, geodes)
			}
		}
		if oreRobots < maxOre {
			wait := ceilDiv(oreOre-ore, oreRobots) + 1
			if wait < time {
				search(time-wait, ore+oreRobots*wait-oreOre, clay+clayRobots*wait,
					obsidian+obsidianRobots*wait, oreRobots+1, clayRobots, obsidianRobots, geodes)
			}
		}
	}

	search(totalTime, 0, 0, 0, 1, 0, 0, 0)
	return best
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	// Every blueprint has 7 numbers, whatever the line breaks are
	nums := []int{}
	for _, text := range regexp.MustCompile("[0-9]+").FindAllString(string(data), -1) {
		num, _ := strconv.Atoi(text)
		nums = append(nums, num)
	}
	blueprints := [][]int{}
	for i := 0; i+7 <= len(nums); i += 7 {
		blueprints = append(blueprints, nums[i:i+7])
	}

	part1Res := 0
	for _, blueprint := range blueprints {
		part1Res += blueprint[0] * mostGeodes(blueprint, 24)
	}

	part2Res := 1
	for i := 0; i < 3 && i < len(blueprints); i++ {
		part2Res *= mostGeodes(blueprints[i], 32)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
