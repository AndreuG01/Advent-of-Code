#include <array>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using Hailstone = array<long, 6>;  // px, py, pz, vx, vy, vz

vector<Hailstone> hailstones;

// From the rock's point of view it stands still and every hailstone flies straight
// at it. So, for the right velocity, all the hailstones cross at the same point in
// the x-y plane. Velocities are small, so try all of them
long throw_position() {
    long limit = 500;
    auto [px1, py1, pz1, vx1, vy1, vz1] = hailstones[0];
    auto [px2, py2, pz2, vx2, vy2, vz2] = hailstones[1];
    for (long rock_vx = -limit; rock_vx <= limit; rock_vx++) {
        for (long rock_vy = -limit; rock_vy <= limit; rock_vy++) {
            long dx1 = vx1 - rock_vx, dy1 = vy1 - rock_vy;
            long dx2 = vx2 - rock_vx, dy2 = vy2 - rock_vy;
            long determinant = dx1 * dy2 - dy1 * dx2;
            if (determinant == 0) continue;

            long numerator_1 = (px2 - px1) * dy2 - (py2 - py1) * dx2;
            long numerator_2 = (px2 - px1) * dy1 - (py2 - py1) * dx1;
            if (numerator_1 % determinant != 0 || numerator_2 % determinant != 0) continue;
            long time_1 = numerator_1 / determinant;
            long time_2 = numerator_2 / determinant;
            if (time_1 < 0 || time_2 < 0 || time_1 == time_2) continue;

            long x = px1 + time_1 * dx1;
            long y = py1 + time_1 * dy1;
            bool all_cross = true;
            for (const Hailstone& stone : hailstones) {
                if ((x - stone[0]) * (stone[4] - rock_vy) != (y - stone[1]) * (stone[3] - rock_vx)) all_cross = false;
            }
            if (all_cross) {
                // Both hailstones are hit, which gives the velocity in z
                long rock_vz = (pz1 + time_1 * vz1 - pz2 - time_2 * vz2) / (time_1 - time_2);
                long z = pz1 + time_1 * (vz1 - rock_vz);
                return x + y + z;
            }
        }
    }
    return 0;
}

int main(int argc, char* argv[]) {
    string path = argv[1];
    ifstream file(path);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        Hailstone stone;
        sscanf(line.c_str(), "%ld, %ld, %ld @ %ld, %ld, %ld", &stone[0], &stone[1], &stone[2], &stone[3], &stone[4], &stone[5]);
        hailstones.push_back(stone);
    }

    // The example uses a smaller test area
    bool example = path.find("example") != string::npos;
    double area_min = example ? 7 : 200000000000000.0;
    double area_max = example ? 27 : 400000000000000.0;

    long part_1_res = 0;
    for (size_t i = 0; i < hailstones.size(); i++) {
        for (size_t j = i + 1; j < hailstones.size(); j++) {
            auto [px1, py1, pz1, vx1, vy1, vz1] = hailstones[i];
            auto [px2, py2, pz2, vx2, vy2, vz2] = hailstones[j];

            long determinant = vx1 * vy2 - vy1 * vx2;
            if (determinant == 0) continue;  // Parallel paths

            // Times at which each hailstone goes through the crossing point
            double time_1 = (double)((px2 - px1) * vy2 - (py2 - py1) * vx2) / determinant;
            double time_2 = (double)((px2 - px1) * vy1 - (py2 - py1) * vx1) / determinant;
            if (time_1 < 0 || time_2 < 0) continue;  // The crossing is in the past

            double x = px1 + time_1 * vx1;
            double y = py1 + time_1 * vy1;
            if (area_min <= x && x <= area_max && area_min <= y && y <= area_max) part_1_res++;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << throw_position() << endl;
}
