package main

import (
	"fmt"
	"os"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

type Points map[[2]int]bool

func getPerimeter(points Points) int {
	perimeter := 0
	for point := range points {
		x, y := point[0], point[1]
		for _, neighbour := range [][2]int{{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}} {
			if !points[neighbour] {
				perimeter++
			}
		}
	}
	return perimeter
}

func getSides(points Points) int {
	// A polygon has as many sides as corners, so count the corners of every
	// cell. Looking at two perpendicular neighbours (and the cell diagonal to
	// both): if neither is in the region it is an outer corner, and if both
	// are but the diagonal isn't it is an inner corner.
	corners := 0
	for point := range points {
		x, y := point[0], point[1]
		for _, offset := range [][2]int{{-1, -1}, {-1, 1}, {1, -1}, {1, 1}} {
			dx, dy := offset[0], offset[1]
			sideA := points[[2]int{x + dx, y}]
			sideB := points[[2]int{x, y + dy}]
			diagonal := points[[2]int{x + dx, y + dy}]
			if !sideA && !sideB {
				corners++
			} else if sideA && sideB && !diagonal {
				corners++
			}
		}
	}
	return corners
}

func dfs(x, y int, visited [][]bool, grid []string) Points {
	rows, cols := len(grid), len(grid[0])
	stack := [][2]int{{x, y}}
	region := Points{}
	for len(stack) > 0 {
		curr := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		cx, cy := curr[0], curr[1]
		if visited[cx][cy] {
			continue
		}
		visited[cx][cy] = true
		region[curr] = true
		for _, offset := range [][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
			nx, ny := cx+offset[0], cy+offset[1]
			if nx >= 0 && nx < rows && ny >= 0 && ny < cols && !visited[nx][ny] && grid[nx][ny] == grid[x][y] {
				stack = append(stack, [2]int{nx, ny})
			}
		}
	}
	return region
}

func main() {
	fileContent := readLines(os.Args[1])
	visited := make([][]bool, len(fileContent))
	for r := range visited {
		visited[r] = make([]bool, len(fileContent[0]))
	}

	part1Res := 0
	part2Res := 0
	for r := range fileContent {
		for c := range fileContent[0] {
			if visited[r][c] {
				continue
			}
			region := dfs(r, c, visited, fileContent)
			part1Res += len(region) * getPerimeter(region)
			part2Res += len(region) * getSides(region)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
