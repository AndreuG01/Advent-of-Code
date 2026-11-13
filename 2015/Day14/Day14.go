package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Reindeer struct {
	speed, flyTime, restTime int
	distance, secondsLeft    int
	flying                   bool
	points                   int
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	reindeers := []Reindeer{}
	for _, line := range fileContent {
		elems := strings.Split(line, " ")
		speed, _ := strconv.Atoi(elems[3])
		flyTime, _ := strconv.Atoi(elems[6])
		restTime, _ := strconv.Atoi(elems[len(elems)-2])
		reindeers = append(reindeers, Reindeer{speed, flyTime, restTime, 0, flyTime, true, 0})
	}

	const N = 2503

	maxVal := 0
	for i := 0; i < N; i++ {
		for j := range reindeers {
			reindeer := &reindeers[j]
			if reindeer.flying {
				reindeer.distance += reindeer.speed
			}
			reindeer.secondsLeft--

			if reindeer.secondsLeft == 0 {
				// Switch between flying and resting
				reindeer.flying = !reindeer.flying
				if reindeer.flying {
					reindeer.secondsLeft = reindeer.flyTime
				} else {
					reindeer.secondsLeft = reindeer.restTime
				}
			}
		}
		maxVal = 0
		for _, reindeer := range reindeers {
			maxVal = max(maxVal, reindeer.distance)
		}
		for j := range reindeers {
			if reindeers[j].distance == maxVal {
				reindeers[j].points++
			}
		}
	}

	part1Res := maxVal
	part2Res := 0
	for _, reindeer := range reindeers {
		part2Res = max(part2Res, reindeer.points)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
