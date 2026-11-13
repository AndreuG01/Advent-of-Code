package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

var flows []int
var dist [][]int
var useful []int // the valves with flow

// search tries every order of opening valves, keeping the best pressure for each set of opened valves
func search(valve, timeLeft, opened, pressure int, best map[int]int) {
	if current, found := best[opened]; !found || pressure > current {
		best[opened] = pressure
	}
	for i, target := range useful {
		if opened&(1<<i) != 0 {
			continue
		}
		remaining := timeLeft - dist[valve][target] - 1
		if remaining <= 0 {
			continue
		}
		search(target, remaining, opened|(1<<i), pressure+remaining*flows[target], best)
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	index := map[string]int{}
	tunnels := [][]string{}
	nameRegex := regexp.MustCompile("[A-Z]{2}")
	numberRegex := regexp.MustCompile("[0-9]+")
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		names := nameRegex.FindAllString(line, -1)
		index[names[0]] = len(flows)
		flow, _ := strconv.Atoi(numberRegex.FindString(line))
		flows = append(flows, flow)
		tunnels = append(tunnels, names[1:])
	}

	// Floyd-Warshall: time from every valve to every other one
	n := len(flows)
	dist = make([][]int, n)
	for i := range dist {
		dist[i] = make([]int, n)
		for j := range dist[i] {
			dist[i][j] = 1000000
		}
		dist[i][i] = 0
		for _, name := range tunnels[i] {
			dist[i][index[name]] = 1
		}
	}
	for k := 0; k < n; k++ {
		for i := 0; i < n; i++ {
			for j := 0; j < n; j++ {
				dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j])
			}
		}
	}

	for i := 0; i < n; i++ {
		if flows[i] > 0 {
			useful = append(useful, i)
		}
	}

	bestAlone := map[int]int{}
	search(index["AA"], 30, 0, 0, bestAlone)
	part1Res := 0
	for _, pressure := range bestAlone {
		part1Res = max(part1Res, pressure)
	}

	// Part 2: you and the elephant open different valves, so look for two sets with nothing in common
	bestPair := map[int]int{}
	search(index["AA"], 26, 0, 0, bestPair)
	options := [][2]int{}
	for opened, pressure := range bestPair {
		options = append(options, [2]int{opened, pressure})
	}
	part2Res := 0
	for i := range options {
		for j := i; j < len(options); j++ {
			if options[i][0]&options[j][0] == 0 {
				part2Res = max(part2Res, options[i][1]+options[j][1])
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
