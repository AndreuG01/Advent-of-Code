package main

import (
	"fmt"
	"math"
	"os"
	"sort"
	"strings"
)

type Sensor struct{ x, y, bx, by, radius int }

var sensors []Sensor

func abs(n int) int {
	if n < 0 {
		return -n
	}
	return n
}

func covered(x, y int) bool {
	for _, sensor := range sensors {
		if abs(sensor.x-x)+abs(sensor.y-y) <= sensor.radius {
			return true
		}
	}
	return false
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		var s Sensor
		fmt.Sscanf(line, "Sensor at x=%d, y=%d: closest beacon is at x=%d, y=%d", &s.x, &s.y, &s.bx, &s.by)
		s.radius = abs(s.x-s.bx) + abs(s.y-s.by)
		sensors = append(sensors, s)
	}

	isExample := strings.Contains(os.Args[1], "example")
	targetY, limit := 2000000, 4000000
	if isExample {
		targetY, limit = 10, 20
	}

	// Part 1: join the ranges each sensor covers in the row
	ranges := [][2]int{}
	for _, s := range sensors {
		reach := s.radius - abs(s.y-targetY)
		if reach >= 0 {
			ranges = append(ranges, [2]int{s.x - reach, s.x + reach})
		}
	}
	sort.Slice(ranges, func(a, b int) bool {
		if ranges[a][0] != ranges[b][0] {
			return ranges[a][0] < ranges[b][0]
		}
		return ranges[a][1] < ranges[b][1]
	})

	part1Res := 0
	coveredTo := math.MinInt64 / 2
	for _, r := range ranges {
		start := max(r[0], coveredTo+1)
		if start <= r[1] {
			part1Res += r[1] - start + 1
			coveredTo = r[1]
		}
	}
	beacons := map[int]bool{}
	for _, s := range sensors {
		if s.by == targetY {
			beacons[s.bx] = true
		}
	}
	part1Res -= len(beacons)

	// Part 2: there is only one free spot, so it touches the outside edge of several sensors.
	// Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
	rising := []int{}
	falling := []int{}
	for _, s := range sensors {
		edge := s.radius + 1
		rising = append(rising, s.y-s.x+edge, s.y-s.x-edge)
		falling = append(falling, s.y+s.x+edge, s.y+s.x-edge)
	}

	part2Res := 0
	for _, a := range rising {
		for _, b := range falling {
			if (b-a)%2 != 0 {
				continue
			}
			x := (b - a) / 2
			y := (a + b) / 2
			if x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(x, y) {
				part2Res = x*4000000 + y
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
