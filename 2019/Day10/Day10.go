package main

import (
	"fmt"
	"math"
	"os"
	"sort"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

type Point [2]int

type Target struct {
	turn     int
	angle    float64
	asteroid Point
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func gcd(a int, b int) int {
	a, b = abs(a), abs(b)
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

func byDirection(asteroids []Point, station Point) map[Point][]Point {
	// Asteroids in the same direction hide each other: only the closest is visible
	directions := map[Point][]Point{}
	for _, asteroid := range asteroids {
		if asteroid == station {
			continue
		}
		dx := asteroid[0] - station[0]
		dy := asteroid[1] - station[1]
		divisor := gcd(dx, dy)
		direction := Point{dx / divisor, dy / divisor}
		directions[direction] = append(directions[direction], asteroid)
	}
	return directions
}

func clockwiseAngle(direction Point) float64 {
	// 0 is straight up, and y grows downwards
	angle := math.Atan2(float64(direction[0]), float64(-direction[1]))
	if angle >= 0 {
		return angle
	}
	return angle + 2*math.Pi
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 0

	asteroids := []Point{}
	for y, line := range strings.Split(fileContent, "\n") {
		for x, char := range line {
			if char == '#' {
				asteroids = append(asteroids, Point{x, y})
			}
		}
	}

	var station Point
	for _, asteroid := range asteroids {
		if visible := len(byDirection(asteroids, asteroid)); visible > part1Res {
			part1Res = visible
			station = asteroid
		}
	}

	distance := func(asteroid Point) int {
		return abs(asteroid[0]-station[0]) + abs(asteroid[1]-station[1])
	}

	// The n-th asteroid in a direction is vaporized on the n-th turn of the laser
	vaporized := []Target{}
	for direction, group := range byDirection(asteroids, station) {
		sort.Slice(group, func(i, j int) bool { return distance(group[i]) < distance(group[j]) })
		for turn, asteroid := range group {
			vaporized = append(vaporized, Target{turn, clockwiseAngle(direction), asteroid})
		}
	}
	sort.Slice(vaporized, func(i, j int) bool {
		if vaporized[i].turn != vaporized[j].turn {
			return vaporized[i].turn < vaporized[j].turn
		}
		return vaporized[i].angle < vaporized[j].angle
	})

	if len(vaporized) >= 200 {
		asteroid := vaporized[199].asteroid
		part2Res = asteroid[0]*100 + asteroid[1]
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
