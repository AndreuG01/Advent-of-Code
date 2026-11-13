import java.nio.file.*;
import java.util.*;

public class Day24 {
    static List<long[]> hailstones = new ArrayList<>();  // px, py, pz, vx, vy, vz

    // From the rock's point of view it stands still and every hailstone flies straight
    // at it. So, for the right velocity, all the hailstones cross at the same point in
    // the x-y plane. Velocities are small, so try all of them
    static long throwPosition() {
        long limit = 500;
        long[] first = hailstones.get(0);
        long[] second = hailstones.get(1);
        for (long rockVx = -limit; rockVx <= limit; rockVx++) {
            for (long rockVy = -limit; rockVy <= limit; rockVy++) {
                long dx1 = first[3] - rockVx, dy1 = first[4] - rockVy;
                long dx2 = second[3] - rockVx, dy2 = second[4] - rockVy;
                long determinant = dx1 * dy2 - dy1 * dx2;
                if (determinant == 0) continue;

                long numerator1 = (second[0] - first[0]) * dy2 - (second[1] - first[1]) * dx2;
                long numerator2 = (second[0] - first[0]) * dy1 - (second[1] - first[1]) * dx1;
                if (numerator1 % determinant != 0 || numerator2 % determinant != 0) continue;
                long time1 = numerator1 / determinant;
                long time2 = numerator2 / determinant;
                if (time1 < 0 || time2 < 0 || time1 == time2) continue;

                long x = first[0] + time1 * dx1;
                long y = first[1] + time1 * dy1;
                boolean allCross = true;
                for (long[] stone : hailstones) {
                    if ((x - stone[0]) * (stone[4] - rockVy) != (y - stone[1]) * (stone[3] - rockVx)) allCross = false;
                }
                if (allCross) {
                    // Both hailstones are hit, which gives the velocity in z
                    long rockVz = (first[2] + time1 * first[5] - second[2] - time2 * second[5]) / (time1 - time2);
                    long z = first[2] + time1 * (first[5] - rockVz);
                    return x + y + z;
                }
            }
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        for (String line : fileContent) {
            String[] nums = line.strip().split("[,@ ]+");
            long[] stone = new long[6];
            for (int i = 0; i < 6; i++) stone[i] = Long.parseLong(nums[i]);
            hailstones.add(stone);
        }

        // The example uses a smaller test area
        boolean example = args[0].contains("example");
        double areaMin = example ? 7 : 200000000000000.0;
        double areaMax = example ? 27 : 400000000000000.0;

        long part1Res = 0;
        for (int i = 0; i < hailstones.size(); i++) {
            for (int j = i + 1; j < hailstones.size(); j++) {
                long[] a = hailstones.get(i);
                long[] b = hailstones.get(j);

                long determinant = a[3] * b[4] - a[4] * b[3];
                if (determinant == 0) continue;  // Parallel paths

                // Times at which each hailstone goes through the crossing point
                double time1 = (double) ((b[0] - a[0]) * b[4] - (b[1] - a[1]) * b[3]) / determinant;
                double time2 = (double) ((b[0] - a[0]) * a[4] - (b[1] - a[1]) * a[3]) / determinant;
                if (time1 < 0 || time2 < 0) continue;  // The crossing is in the past

                double x = a[0] + time1 * a[3];
                double y = a[1] + time1 * a[4];
                if (areaMin <= x && x <= areaMax && areaMin <= y && y <= areaMax) part1Res++;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + throwPosition());
    }
}
