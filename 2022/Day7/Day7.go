package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Directory struct {
	parent *Directory
	dirs   map[string]*Directory // Names repeat in different places of the tree, so only look among the children
	files  []int
}

func newDirectory(parent *Directory) *Directory {
	return &Directory{parent: parent, dirs: map[string]*Directory{}}
}

func (d *Directory) sizeFilesDir(allSizes *[]int) int {
	res := 0
	for _, size := range d.files {
		res += size
	}
	for _, child := range d.dirs {
		res += child.sizeFilesDir(allSizes)
	}
	*allSizes = append(*allSizes, res)
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	root := newDirectory(nil)
	currDir := root

	for _, line := range fileContent {
		parts := strings.Split(line, " ")
		if parts[0] == "$" {
			if parts[1] == "cd" {
				if parts[2] == "/" {
					currDir = root
				} else if parts[2] == ".." {
					currDir = currDir.parent
				} else {
					currDir = currDir.dirs[parts[2]]
				}
			}
		} else if parts[0] == "dir" {
			currDir.dirs[parts[1]] = newDirectory(currDir)
		} else {
			size, _ := strconv.Atoi(parts[0])
			currDir.files = append(currDir.files, size)
		}
	}

	allSizes := []int{}
	used := root.sizeFilesDir(&allSizes)

	// The disk has 70000000, and the update needs 30000000 free
	toFree := 30000000 - (70000000 - used)

	part1Res := 0
	part2Res := used
	for _, size := range allSizes {
		if size <= 100000 {
			part1Res += size
		}
		if size >= toFree && size < part2Res {
			part2Res = size
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
