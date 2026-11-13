import java.nio.file.*;
import java.util.*;

public class Day12 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    static void stepAxis(long[] position, long[] velocity) {
        for (int i = 0; i < position.length; i++) {
            for (int j = 0; j < position.length; j++) {
                if (position[i] < position[j]) velocity[i]++;
                else if (position[i] > position[j]) velocity[i]--;
            }
        }
        for (int i = 0; i < position.length; i++) position[i] += velocity[i];
    }

    static long[] column(long[][] moons, int axis) {
        return Arrays.stream(moons).mapToLong(moon -> moon[axis]).toArray();
    }

    static long axisPeriod(long[][] positions, int axis) {
        // Every step can be undone, so the first repeated state is the initial one
        long[] position = column(positions, axis);
        long[] velocity = new long[position.length];
        long[] start = position.clone();
        long[] stopped = velocity.clone();
        long steps = 0;
        while (true) {
            stepAxis(position, velocity);
            steps++;
            if (Arrays.equals(position, start) && Arrays.equals(velocity, stopped)) return steps;
        }
    }

    public static void main(String[] args) throws Exception {
        long[][] positions = readLines(args[0]).stream()
            .map(line -> Arrays.stream(line.replaceAll("[^0-9-]+", " ").trim().split(" ")).mapToLong(Long::parseLong).toArray())
            .toArray(long[][]::new);

        // The axes don't depend on each other
        long[][] moved = new long[positions.length][3];
        long[][] velocities = new long[positions.length][3];
        for (int axis = 0; axis < 3; axis++) {
            long[] position = column(positions, axis);
            long[] velocity = new long[position.length];
            for (int i = 0; i < 1000; i++) stepAxis(position, velocity);
            for (int i = 0; i < moved.length; i++) {
                moved[i][axis] = position[i];
                velocities[i][axis] = velocity[i];
            }
        }
        long part1Res = 0;
        for (int i = 0; i < moved.length; i++) {
            long potential = 0, kinetic = 0;
            for (int axis = 0; axis < 3; axis++) {
                potential += Math.abs(moved[i][axis]);
                kinetic += Math.abs(velocities[i][axis]);
            }
            part1Res += potential * kinetic;
        }

        long part2Res = 1;
        for (int axis = 0; axis < 3; axis++) {
            long period = axisPeriod(positions, axis);
            part2Res = part2Res / gcd(part2Res, period) * period;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
