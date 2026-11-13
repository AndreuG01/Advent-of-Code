package main

import (
	"crypto/md5"
	"encoding/hex"
	"fmt"
	"os"
	"strconv"
	"strings"
)

var fileContent string

func find64thKey(stretch int) int {
	hashes := []string{} // each hash is needed by the next 1000 indices, so keep them

	hashAt := func(index int) string {
		for len(hashes) <= index {
			sum := md5.Sum([]byte(fileContent + strconv.Itoa(len(hashes))))
			digest := make([]byte, 32)
			hex.Encode(digest, sum[:])
			for i := 0; i < stretch; i++ {
				sum = md5.Sum(digest)
				hex.Encode(digest, sum[:])
			}
			hashes = append(hashes, string(digest))
		}
		return hashes[index]
	}

	keys := 0
	index := 0
	for {
		hash := hashAt(index)
		for i := 0; i+2 < len(hash); i++ {
			if hash[i] == hash[i+1] && hash[i] == hash[i+2] { // only the first triplet counts
				five := strings.Repeat(string(hash[i]), 5)
				for other := index + 1; other < index+1001; other++ {
					if strings.Contains(hashAt(other), five) {
						keys++
						break
					}
				}
				break
			}
		}
		if keys == 64 {
			return index
		}
		index++
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent = strings.TrimSpace(string(data))

	part1Res := find64thKey(0)
	part2Res := find64thKey(2016)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
