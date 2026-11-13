package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

type Particle struct {
	position, velocity, acceleration [3]int
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

// After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
// and compare distances. Comparing |a| alone is not enough: particles can tie.
func distanceAfter(particle Particle, ticks int) int {
	total := 0
	for i := 0; i < 3; i++ {
		total += abs(particle.position[i] + particle.velocity[i]*ticks + particle.acceleration[i]*ticks*(ticks+1)/2)
	}
	return total
}

func main() {
	fileContent := readInput()

	number := regexp.MustCompile(`-?\d+`)
	particles := []Particle{}
	for _, line := range strings.Split(fileContent, "\n") {
		// e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
		values := [9]int{}
		for i, text := range number.FindAllString(line, 9) {
			values[i], _ = strconv.Atoi(text)
		}
		particles = append(particles, Particle{
			[3]int(values[0:3]), [3]int(values[3:6]), [3]int(values[6:9]),
		})
	}

	part1Res := 0
	for i, particle := range particles {
		if distanceAfter(particle, 1_000_000) < distanceAfter(particles[part1Res], 1_000_000) {
			part1Res = i
		}
	}

	// Part 2: tick until collisions are long over
	alive := append([]Particle{}, particles...)
	for tick := 0; tick < 1000; tick++ {
		places := map[[3]int]int{}
		for index := range alive {
			particle := &alive[index]
			for i := 0; i < 3; i++ {
				particle.velocity[i] += particle.acceleration[i]
				particle.position[i] += particle.velocity[i]
			}
			places[particle.position]++
		}
		survivors := []Particle{}
		for _, particle := range alive {
			if places[particle.position] == 1 {
				survivors = append(survivors, particle)
			}
		}
		alive = survivors
	}

	part2Res := len(alive)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
