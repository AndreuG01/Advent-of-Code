import java.nio.file.*;
import java.util.*;

public class Day14 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final int WIDTH = 1000;

    // Drops one unit of sand from 500,0. Returns where it stops.
    static int[] dropSand(boolean[][] blocked, int maxY) {
        int x = 500, y = 0;
        while (y < maxY) {
            if (!blocked[y + 1][x]) {
                y += 1;
            } else if (!blocked[y + 1][x - 1]) {
                y += 1;
                x -= 1;
            } else if (!blocked[y + 1][x + 1]) {
                y += 1;
                x += 1;
            } else {
                break;
            }
        }
        return new int[] {x, y};
    }

    static boolean[][] copy(boolean[][] grid) {
        boolean[][] result = new boolean[grid.length][];
        for (int i = 0; i < grid.length; i++) result[i] = grid[i].clone();
        return result;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        List<int[][]> paths = new ArrayList<>();
        int lowest = 0;
        for (String line : fileContent) {
            String[] points = line.split(" -> ");
            int[][] path = new int[points.length][2];
            for (int i = 0; i < points.length; i++) {
                String[] coordinates = points[i].split(",");
                path[i][0] = Integer.parseInt(coordinates[0]);
                path[i][1] = Integer.parseInt(coordinates[1]);
                lowest = Math.max(lowest, path[i][1]);
            }
            paths.add(path);
        }

        // The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
        int maxY = lowest + 1;
        boolean[][] rocks = new boolean[maxY + 2][WIDTH];
        for (int[][] path : paths) {
            for (int i = 0; i + 1 < path.length; i++) {
                for (int x = Math.min(path[i][0], path[i + 1][0]); x <= Math.max(path[i][0], path[i + 1][0]); x++) {
                    for (int y = Math.min(path[i][1], path[i + 1][1]); y <= Math.max(path[i][1], path[i + 1][1]); y++) {
                        rocks[y][x] = true;
                    }
                }
            }
        }

        // Part 1 ends with the first sand passing every rock
        boolean[][] blocked = copy(rocks);
        int part1Res = 0;
        while (true) {
            int[] sand = dropSand(blocked, maxY);
            if (sand[1] >= maxY) break;
            blocked[sand[1]][sand[0]] = true;
            part1Res += 1;
        }

        blocked = copy(rocks);
        int part2Res = 0;
        while (true) {
            int[] sand = dropSand(blocked, maxY);
            blocked[sand[1]][sand[0]] = true;
            part2Res += 1;
            if (sand[0] == 500 && sand[1] == 0) break;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
