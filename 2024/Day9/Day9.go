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

// Free cells are -1, the rest hold the id of their file
func checksum(disk []int) int {
	res := 0
	for i, id := range disk {
		if id != -1 {
			res += i * id
		}
	}
	return res
}

func part1(original []int) int {
	disk := append([]int{}, original...)
	left, right := 0, len(disk)-1
	for {
		for left < len(disk) && disk[left] != -1 {
			left++
		}
		for right > 0 && disk[right] == -1 {
			right--
		}
		if left >= right {
			break
		}
		disk[left], disk[right] = disk[right], disk[left]
	}
	return checksum(disk)
}

func part2(original []int, slots [][2]int, numsAvailable [][2]int) int {
	disk := append([]int{}, original...)
	slotsAvailable := append([][2]int{}, slots...)
	for i := len(numsAvailable) - 1; i >= 0; i-- {
		currNum := numsAvailable[i]
		for j := 0; j < len(slotsAvailable); j++ {
			currSlot := slotsAvailable[j]
			if currSlot[0] == 0 && currSlot[1] == 0 {
				continue
			}
			if currNum[0] <= currSlot[0] {
				break
			}
			if currNum[1] <= currSlot[1] {
				addNum := disk[currNum[0]]
				for tmp := 0; tmp < currNum[1]; tmp++ {
					disk[currSlot[0]+tmp] = addNum
					disk[currNum[0]+tmp] = -1
				}
				if currNum[1] == currSlot[1] {
					slotsAvailable[j] = [2]int{0, 0}
				} else {
					slotsAvailable[j][0] += currNum[1]
					slotsAvailable[j][1] -= currNum[1]
					slotsAvailable = append(slotsAvailable, currNum)
				}
				break
			}
		}
	}
	return checksum(disk)
}

func main() {
	fileContent := readText(os.Args[1])

	var disk []int
	var slotsAvailable, numsAvailable [][2]int // [start, length]
	for i, char := range fileContent {
		length := int(char - '0')
		if length == 0 {
			continue
		}
		start := len(disk)
		value := -1
		if i%2 == 0 {
			numsAvailable = append(numsAvailable, [2]int{start, length})
			value = i / 2
		} else {
			slotsAvailable = append(slotsAvailable, [2]int{start, length})
		}
		for tmp := 0; tmp < length; tmp++ {
			disk = append(disk, value)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1(disk))
	fmt.Printf("Part 2 res: %d\n", part2(disk, slotsAvailable, numsAvailable))
}
