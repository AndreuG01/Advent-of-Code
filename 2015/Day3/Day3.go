package main

import (
	"fmt"
	"os"
	"strings"
)

type Point struct{ x, y int }

func moveOf(elem rune) Point {
	switch elem {
	case '^':
		return Point{0, 1}
	case '>':
		return Point{1, 0}
	case '<':
		return Point{-1, 0}
	}
	return Point{0, -1}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	curr := Point{0, 0}
	uniquePos := map[Point]bool{curr: true}
	for _, elem := range fileContent {
		move := moveOf(elem)
		curr = Point{curr.x + move.x, curr.y + move.y}
		uniquePos[curr] = true
	}
	part1Res := len(uniquePos)

	santas := [2]Point{{0, 0}, {0, 0}} // Santa and Robo-Santa
	visited := map[Point]bool{{0, 0}: true}
	for i, elem := range fileContent {
		move := moveOf(elem)
		santa := santas[i%2]
		santas[i%2] = Point{santa.x + move.x, santa.y + move.y}
		visited[santas[i%2]] = true
	}
	part2Res := len(visited)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
