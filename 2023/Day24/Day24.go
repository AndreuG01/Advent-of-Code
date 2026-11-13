package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Hailstone [6]int // px, py, pz, vx, vy, vz

// From the rock's point of view it stands still and every hailstone flies straight
// at it. So, for the right velocity, all the hailstones cross at the same point in
// the x-y plane. Velocities are small, so try all of them
func throwPosition(hailstones []Hailstone) int {
	limit := 500
	px1, py1, pz1, vx1, vy1, vz1 := hailstones[0][0], hailstones[0][1], hailstones[0][2], hailstones[0][3], hailstones[0][4], hailstones[0][5]
	px2, py2, pz2, vx2, vy2, vz2 := hailstones[1][0], hailstones[1][1], hailstones[1][2], hailstones[1][3], hailstones[1][4], hailstones[1][5]
	for rockVx := -limit; rockVx <= limit; rockVx++ {
		for rockVy := -limit; rockVy <= limit; rockVy++ {
			dx1, dy1 := vx1-rockVx, vy1-rockVy
			dx2, dy2 := vx2-rockVx, vy2-rockVy
			determinant := dx1*dy2 - dy1*dx2
			if determinant == 0 {
				continue
			}

			numerator1 := (px2-px1)*dy2 - (py2-py1)*dx2
			numerator2 := (px2-px1)*dy1 - (py2-py1)*dx1
			if numerator1%determinant != 0 || numerator2%determinant != 0 {
				continue
			}
			time1 := numerator1 / determinant
			time2 := numerator2 / determinant
			if time1 < 0 || time2 < 0 || time1 == time2 {
				continue
			}

			x := px1 + time1*dx1
			y := py1 + time1*dy1
			allCross := true
			for _, stone := range hailstones {
				allCross = allCross && (x-stone[0])*(stone[4]-rockVy) == (y-stone[1])*(stone[3]-rockVx)
			}
			if allCross {
				// Both hailstones are hit, which gives the velocity in z
				rockVz := (pz1 + time1*vz1 - pz2 - time2*vz2) / (time1 - time2)
				z := pz1 + time1*(vz1-rockVz)
				return x + y + z
			}
		}
	}
	return 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	hailstones := []Hailstone{}
	for _, line := range lines {
		stone := Hailstone{}
		for i, text := range strings.FieldsFunc(line, func(c rune) bool { return c == ',' || c == '@' }) {
			stone[i], _ = strconv.Atoi(strings.TrimSpace(text))
		}
		hailstones = append(hailstones, stone)
	}

	// The example uses a smaller test area
	areaMin, areaMax := 200000000000000.0, 400000000000000.0
	if strings.Contains(os.Args[1], "example") {
		areaMin, areaMax = 7.0, 27.0
	}

	part1Res := 0
	for i := range hailstones {
		for j := i + 1; j < len(hailstones); j++ {
			px1, py1, vx1, vy1 := hailstones[i][0], hailstones[i][1], hailstones[i][3], hailstones[i][4]
			px2, py2, vx2, vy2 := hailstones[j][0], hailstones[j][1], hailstones[j][3], hailstones[j][4]

			determinant := vx1*vy2 - vy1*vx2
			if determinant == 0 {
				continue // Parallel paths
			}

			// Times at which each hailstone goes through the crossing point
			time1 := float64((px2-px1)*vy2-(py2-py1)*vx2) / float64(determinant)
			time2 := float64((px2-px1)*vy1-(py2-py1)*vx1) / float64(determinant)
			if time1 < 0 || time2 < 0 {
				continue // The crossing is in the past
			}

			x := float64(px1) + time1*float64(vx1)
			y := float64(py1) + time1*float64(vy1)
			if areaMin <= x && x <= areaMax && areaMin <= y && y <= areaMax {
				part1Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", throwPosition(hailstones))
}
