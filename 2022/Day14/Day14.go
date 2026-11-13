package main

import (
	"fmt"
	"os"
	"strings"
)

type Point struct{ x, y int }

var maxY int

// dropSand drops one unit of sand from 500,0. Returns where it stops.
func dropSand(blocked map[Point]bool) Point {
	x, y := 500, 0
	for y < maxY {
		if !blocked[Point{x, y + 1}] {
			y++
		} else if !blocked[Point{x - 1, y + 1}] {
			x, y = x-1, y+1
		} else if !blocked[Point{x + 1, y + 1}] {
			x, y = x+1, y+1
		} else {
			break
		}
	}
	return Point{x, y}
}

func copyRocks(rocks map[Point]bool) map[Point]bool {
	blocked := map[Point]bool{}
	for rock := range rocks {
		blocked[rock] = true
	}
	return blocked
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	rocks := map[Point]bool{}
	lowest := 0
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		path := []Point{}
		for _, pair := range strings.Split(line, " -> ") {
			var point Point
			fmt.Sscanf(pair, "%d,%d", &point.x, &point.y)
			path = append(path, point)
		}
		for i := 0; i+1 < len(path); i++ {
			a, b := path[i], path[i+1]
			for x := min(a.x, b.x); x <= max(a.x, b.x); x++ {
				for y := min(a.y, b.y); y <= max(a.y, b.y); y++ {
					rocks[Point{x, y}] = true
					lowest = max(lowest, y)
				}
			}
		}
	}

	// The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
	maxY = lowest + 1

	// Part 1 ends with the first sand passing every rock
	blocked := copyRocks(rocks)
	part1Res := 0
	for {
		sand := dropSand(blocked)
		if sand.y >= maxY {
			break
		}
		blocked[sand] = true
		part1Res++
	}

	blocked = copyRocks(rocks)
	part2Res := 0
	for {
		sand := dropSand(blocked)
		blocked[sand] = true
		part2Res++
		if sand == (Point{500, 0}) {
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
