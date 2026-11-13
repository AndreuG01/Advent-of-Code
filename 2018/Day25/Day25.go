package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func distance(a []int, b []int) int {
	res := 0
	for i := range a {
		res += abs(a[i] - b[i])
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	points := [][]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		point := []int{}
		for _, text := range strings.Split(line, ",") {
			value, _ := strconv.Atoi(text)
			point = append(point, value)
		}
		points = append(points, point)
	}

	// Flood fill: every point reached from a new one is in its constellation
	visited := make([]bool, len(points))
	for start := range points {
		if visited[start] {
			continue
		}
		part1Res++
		visited[start] = true
		pending := []int{start}
		for len(pending) > 0 {
			curr := pending[len(pending)-1]
			pending = pending[:len(pending)-1]
			for other := range points {
				if !visited[other] && distance(points[curr], points[other]) <= 3 {
					visited[other] = true
					pending = append(pending, other)
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
