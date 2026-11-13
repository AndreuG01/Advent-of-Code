import java.nio.file.*;
import java.util.*;

public class Day23 {
    static String inputPath;

    static String readText() throws Exception {
        return Files.readString(Path.of(inputPath)).stripTrailing();
    }

    static List<String> readLines() throws Exception {
        return readText().lines().toList();
    }

    // Every integer in a line, with its sign when it has one
    static long[] numbersIn(String line) {
        List<Long> numbers = new ArrayList<>();
        int i = 0;
        while (i < line.length()) {
            boolean negative = line.charAt(i) == '-' && i + 1 < line.length() && Character.isDigit(line.charAt(i + 1));
            if (Character.isDigit(line.charAt(i)) || negative) {
                int end = i + (negative ? 1 : 0);
                long value = 0;
                while (end < line.length() && Character.isDigit(line.charAt(end))) {
                    value = value * 10 + line.charAt(end) - '0';
                    end++;
                }
                numbers.add(negative ? -value : value);
                i = end;
            } else {
                i++;
            }
        }
        return numbers.stream().mapToLong(Long::longValue).toArray();
    }

    static List<long[]> bots = new ArrayList<>();

    record Cube(long bots, long distance, long size, long x, long y, long z) {}

    // Distance from a value to the range [low, low + size - 1]
    static long axisDistance(long value, long low, long size) {
        if (value < low) return low - value;
        if (value > low + size - 1) return value - (low + size - 1);
        return 0;
    }

    static Cube makeCube(long x, long y, long z, long size) {
        // Bots that reach at least one point of the cube
        long count = 0;
        for (long[] bot : bots) {
            if (axisDistance(bot[0], x, size) + axisDistance(bot[1], y, size) + axisDistance(bot[2], z, size) <= bot[3]) count++;
        }
        long distance = axisDistance(0, x, size) + axisDistance(0, y, size) + axisDistance(0, z, size);
        return new Cube(count, distance, size, x, y, z);
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // e.g. "pos=<0,0,0>, r=4" -> (0, 0, 0, 4)
        for (String line : readLines()) bots.add(numbersIn(line));

        long[] strongest = bots.get(0);
        for (long[] bot : bots) {
            if (bot[3] > strongest[3]) strongest = bot;
        }
        int part1Res = 0;
        for (long[] bot : bots) {
            long distance = Math.abs(bot[0] - strongest[0]) + Math.abs(bot[1] - strongest[1]) + Math.abs(bot[2] - strongest[2]);
            if (distance <= strongest[3]) part1Res++;
        }

        // A cube big enough for everything, split in 8 again and again. The queue
        // always takes the cube that could hold the most bots, so the first single
        // point to come out is the best one
        long largest = 0;
        for (long[] bot : bots) {
            for (long value : bot) largest = Math.max(largest, Math.abs(value));
        }
        long size = 1;
        while (size <= largest) size *= 2;
        long corner = -size;
        size *= 2;

        PriorityQueue<Cube> queue = new PriorityQueue<>(
            Comparator.comparingLong((Cube cube) -> -cube.bots()).thenComparingLong(Cube::distance).thenComparingLong(Cube::size)
        );
        queue.add(makeCube(corner, corner, corner, size));

        long part2Res = 0;
        while (!queue.isEmpty()) {
            Cube cube = queue.poll();
            if (cube.size() == 1) {
                part2Res = cube.distance();
                break;
            }

            long half = cube.size() / 2;
            for (long dx : new long[] {0, half}) {
                for (long dy : new long[] {0, half}) {
                    for (long dz : new long[] {0, half}) {
                        queue.add(makeCube(cube.x() + dx, cube.y() + dy, cube.z() + dz, half));
                    }
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
