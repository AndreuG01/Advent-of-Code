package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

var tiles = map[int][]string{}

// tilesWith[border] = the IDs of the tiles that have that border
var tilesWith = map[string][]int{}

func reversed(text string) string {
	res := []byte(text)
	for i, j := 0, len(res)-1; i < j; i, j = i+1, j-1 {
		res[i], res[j] = res[j], res[i]
	}
	return string(res)
}

// Top, right, bottom and left
func borders(tile []string) [4]string {
	right, left := []byte{}, []byte{}
	for _, row := range tile {
		right = append(right, row[len(row)-1])
		left = append(left, row[0])
	}
	return [4]string{tile[0], string(right), tile[len(tile)-1], string(left)}
}

// A flipped tile has its border reversed, so both ways count as the same border
func canonical(border string) string {
	return min(border, reversed(border))
}

func rotate(tile []string) []string {
	res := []string{}
	for col := range tile[0] {
		row := []byte{}
		for i := len(tile) - 1; i >= 0; i-- {
			row = append(row, tile[i][col])
		}
		res = append(res, string(row))
	}
	return res
}

// The four rotations of the tile, and the same flipped
func orientations(tile []string) [][]string {
	res := [][]string{}
	for i := 0; i < 4; i++ {
		tile = rotate(tile)
		flipped := []string{}
		for _, row := range tile {
			flipped = append(flipped, reversed(row))
		}
		res = append(res, tile, flipped)
	}
	return res
}

func isOuter(border string) bool {
	return len(tilesWith[canonical(border)]) == 1
}

// The other tile with that border, turned so its side (0 top, 3 left) is that border
func neighbour(tileId int, border string, side int) (int, []string) {
	for _, otherId := range tilesWith[canonical(border)] {
		if otherId != tileId {
			for _, tile := range orientations(tiles[otherId]) {
				if borders(tile)[side] == border {
					return otherId, tile
				}
			}
		}
	}
	return 0, nil
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 1
	part2Res := 0

	tileIds := []int{}
	for _, block := range strings.Split(fileContent, "\n\n") {
		lines := strings.Split(block, "\n")
		tileId, _ := strconv.Atoi(lines[0][5 : len(lines[0])-1]) // e.g. "Tile 2311:"
		tileIds = append(tileIds, tileId)
		tiles[tileId] = lines[1:]
	}

	for _, tileId := range tileIds {
		for _, border := range borders(tiles[tileId]) {
			tilesWith[canonical(border)] = append(tilesWith[canonical(border)], tileId)
		}
	}

	// The corners are the tiles with two borders that match nothing
	corners := []int{}
	for _, tileId := range tileIds {
		outer := 0
		for _, border := range borders(tiles[tileId]) {
			if isOuter(border) {
				outer++
			}
		}
		if outer == 2 {
			corners = append(corners, tileId)
			part1Res *= tileId
		}
	}

	// Part 2: start at a corner turned to be the top left one, and go on from there
	size := int(math.Sqrt(float64(len(tiles))))
	firstId := corners[0]
	var firstTile []string
	for _, tile := range orientations(tiles[firstId]) {
		if isOuter(borders(tile)[0]) && isOuter(borders(tile)[3]) {
			firstTile = tile
			break
		}
	}

	image := []string{}
	for tileRow := 0; tileRow < size; tileRow++ {
		rowTiles := [][]string{firstTile}
		tileId, tile := firstId, firstTile
		for i := 0; i < size-1; i++ {
			tileId, tile = neighbour(tileId, borders(tile)[1], 3)
			rowTiles = append(rowTiles, tile)
		}
		if tileRow < size-1 {
			firstId, firstTile = neighbour(firstId, borders(firstTile)[2], 0)
		}

		// Without the borders of the tiles
		for line := 1; line < len(rowTiles[0])-1; line++ {
			row := strings.Builder{}
			for _, current := range rowTiles {
				row.WriteString(current[line][1 : len(current[line])-1])
			}
			image = append(image, row.String())
		}
	}

	monster := []string{
		"                  # ",
		"#    ##    ##    ###",
		" #  #  #  #  #  #   ",
	}
	monsterCells := [][2]int{}
	for r, line := range monster {
		for c, char := range line {
			if char == '#' {
				monsterCells = append(monsterCells, [2]int{r, c})
			}
		}
	}

	// Only one orientation of the image has monsters
	for _, picture := range orientations(image) {
		found := map[[2]int]bool{}
		for row := 0; row < len(picture)-len(monster)+1; row++ {
			for col := 0; col < len(picture[0])-len(monster[0])+1; col++ {
				isMonster := true
				for _, cell := range monsterCells {
					isMonster = isMonster && picture[row+cell[0]][col+cell[1]] == '#'
				}
				if isMonster {
					for _, cell := range monsterCells {
						found[[2]int{row + cell[0], col + cell[1]}] = true
					}
				}
			}
		}
		if len(found) > 0 {
			part2Res = strings.Count(strings.Join(picture, ""), "#") - len(found)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
