package main

import (
	"fmt"
	"math"
	"os"
	"regexp"
	"strconv"
	"strings"
)

type Step struct {
	number int
	turn   string
}

type Vec [3]int

// Face is a face of the cube, with its place in the map and how it sits in 3D:
// right and down are the map directions, and normal points out of the cube
type Face struct {
	row, column         int
	right, down, normal Vec
}

var di = []int{0, 1, 0, -1}
var dj = []int{1, 0, -1, 0}
var board []string
var width int
var steps []Step

func tile(i, j int) byte {
	if i < 0 || i >= len(board) || j < 0 || j >= width {
		return ' '
	}
	return board[i][j]
}

func turned(facing int, turn string) int {
	if turn == "R" {
		return (facing + 1) % 4
	}
	if turn == "L" {
		return (facing + 3) % 4
	}
	return facing
}

func password(i, j, facing int) int {
	return 1000*(i+1) + 4*(j+1) + facing
}

func walkFlat() int {
	i, j, facing := 0, strings.IndexByte(board[0], '.'), 0
	for _, step := range steps {
		for k := 0; k < step.number; k++ {
			nextI, nextJ := i, j
			// Keep going around the map until coming back to a tile
			for {
				nextI = (nextI + di[facing] + len(board)) % len(board)
				nextJ = (nextJ + dj[facing] + width) % width
				if tile(nextI, nextJ) != ' ' {
					break
				}
			}
			if tile(nextI, nextJ) == '#' {
				break
			}
			i, j = nextI, nextJ
		}
		facing = turned(facing, step.turn)
	}
	return password(i, j, facing)
}

func negate(a Vec) Vec {
	return Vec{-a[0], -a[1], -a[2]}
}

func add(a, b Vec) Vec {
	return Vec{a[0] + b[0], a[1] + b[1], a[2] + b[2]}
}

func scale(a Vec, k int) Vec {
	return Vec{a[0] * k, a[1] * k, a[2] * k}
}

func dot(a, b Vec) int {
	return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]
}

func headings(face Face) []Vec {
	return []Vec{face.right, face.down, negate(face.right), negate(face.down)}
}

// foldCube folds the map: walking over an edge of a face turns right, down and normal around that edge
func foldCube(size int) []Face {
	firstColumn := (len(board[0]) - len(strings.TrimLeft(board[0], " "))) / size
	faces := []Face{{0, firstColumn, Vec{1, 0, 0}, Vec{0, 1, 0}, Vec{0, 0, 1}}}
	seen := map[[2]int]bool{{0, firstColumn}: true}
	for k := 0; k < len(faces); k++ {
		face := faces[k]
		for direction := 0; direction < 4; direction++ {
			row := face.row + di[direction]
			column := face.column + dj[direction]
			if tile(row*size, column*size) == ' ' || seen[[2]int{row, column}] {
				continue
			}
			next := face
			next.row, next.column = row, column
			switch direction {
			case 0:
				next.normal, next.right = face.right, negate(face.normal)
			case 1:
				next.normal, next.down = face.down, negate(face.normal)
			case 2:
				next.normal, next.right = negate(face.right), face.normal
			case 3:
				next.normal, next.down = negate(face.down), face.normal
			}
			faces = append(faces, next)
			seen[[2]int{row, column}] = true
		}
	}
	return faces
}

func walkCube() int {
	tiles := 0
	for _, row := range board {
		tiles += len(strings.ReplaceAll(row, " ", ""))
	}
	size := int(math.Sqrt(float64(tiles / 6)))
	faces := foldCube(size)

	i, j, facing := 0, strings.IndexByte(board[0], '.'), 0
	for _, step := range steps {
		for k := 0; k < step.number; k++ {
			nextI, nextJ, nextFacing := i+di[facing], j+dj[facing], facing
			sameFace := nextI >= 0 && nextJ >= 0 && nextI/size == i/size && nextJ/size == j/size
			if !sameFace {
				var face, other Face
				for _, f := range faces {
					if f.row == i/size && f.column == j/size {
						face = f
					}
				}
				heading := headings(face)[facing]
				// Over the edge, the new face looks where we were heading and we now go against the old normal
				for _, f := range faces {
					if f.normal == heading {
						other = f
					}
				}
				newHeading := negate(face.normal)

				// Tiles use doubled coordinates from the centre of the face, so that they are always integers
				position := add(scale(face.right, 2*(j%size)+1-size), scale(face.down, 2*(i%size)+1-size))
				alongEdge := add(position, scale(heading, -dot(position, heading)))
				arrival := add(alongEdge, scale(newHeading, 1-size))
				nextI = other.row*size + (dot(arrival, other.down)+size-1)/2
				nextJ = other.column*size + (dot(arrival, other.right)+size-1)/2
				for index, candidate := range headings(other) {
					if candidate == newHeading {
						nextFacing = index
					}
				}
			}

			if tile(nextI, nextJ) == '#' {
				break
			}
			i, j, facing = nextI, nextJ, nextFacing
		}
		facing = turned(facing, step.turn)
	}
	return password(i, j, facing)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	parts := strings.Split(strings.TrimRight(string(data), "\n"), "\n\n")

	board = strings.Split(parts[0], "\n")
	for _, row := range board {
		width = max(width, len(row))
	}
	for i := range board {
		board[i] += strings.Repeat(" ", width-len(board[i]))
	}

	// How much to walk, and where to turn afterwards
	for _, match := range regexp.MustCompile("([0-9]+)([RL]?)").FindAllStringSubmatch(parts[1], -1) {
		number, _ := strconv.Atoi(match[1])
		steps = append(steps, Step{number, match[2]})
	}

	part1Res := walkFlat()
	part2Res := walkCube()

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
