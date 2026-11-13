import java.nio.file.*;
import java.util.*;

public class Day18 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Cube(int x, int y, int z) {
        List<Cube> neighbors() {
            return List.of(
                new Cube(x + 1, y, z), new Cube(x - 1, y, z), new Cube(x, y + 1, z),
                new Cube(x, y - 1, z), new Cube(x, y, z + 1), new Cube(x, y, z - 1)
            );
        }
    }

    public static void main(String[] args) throws Exception {
        Set<Cube> cubes = new HashSet<>();
        int lowest = Integer.MAX_VALUE, highest = Integer.MIN_VALUE;
        for (String line : readLines(args[0])) {
            String[] nums = line.split(",");
            Cube cube = new Cube(Integer.parseInt(nums[0]), Integer.parseInt(nums[1]), Integer.parseInt(nums[2]));
            cubes.add(cube);
            lowest = Math.min(lowest, Math.min(cube.x(), Math.min(cube.y(), cube.z())));
            highest = Math.max(highest, Math.max(cube.x(), Math.max(cube.y(), cube.z())));
        }

        int part1Res = 0;
        for (Cube cube : cubes) {
            for (Cube side : cube.neighbors()) {
                if (!cubes.contains(side)) part1Res += 1;
            }
        }

        // Part 2: flood the air from outside the droplet, counting each time the water touches lava
        lowest -= 1;
        highest += 1;
        int part2Res = 0;
        Cube start = new Cube(lowest, lowest, lowest);
        Set<Cube> water = new HashSet<>(List.of(start));
        Deque<Cube> pending = new ArrayDeque<>(List.of(start));
        while (!pending.isEmpty()) {
            for (Cube side : pending.poll().neighbors()) {
                int smallest = Math.min(side.x(), Math.min(side.y(), side.z()));
                int biggest = Math.max(side.x(), Math.max(side.y(), side.z()));
                if (smallest < lowest || biggest > highest) continue;
                if (cubes.contains(side)) {
                    part2Res += 1;
                } else if (water.add(side)) {
                    pending.add(side);
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
