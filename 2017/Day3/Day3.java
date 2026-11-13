import java.nio.file.*;
import java.util.*;

public class Day3 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        int target = Integer.parseInt(readText(args[0]));

        int part1Res = 0;
        int part2Res = 0;

        // Square n is the last one of ring r when n = (2r + 1)^2
        int ring = 0;
        while ((2 * ring + 1) * (2 * ring + 1) < target) ring++;

        if (ring > 0) {
            // Within a ring, the distance to the middle of a side repeats every 2r squares
            int ringSide = 2 * ring;
            int offset = Math.floorMod(target - (2 * ring - 1) * (2 * ring - 1) - ring, ringSide);
            part1Res = ring + Math.min(offset, ringSide - offset);
        }

        // Walk the spiral: the side length grows by one every two turns
        Map<String, Integer> values = new HashMap<>();
        values.put("0,0", 1);
        int x = 0, y = 0, dx = 1, dy = 0, side = 1;
        while (part2Res <= target) {
            for (int turn = 0; turn < 2; turn++) {
                for (int step = 0; step < side; step++) {
                    x += dx;
                    y += dy;
                    int total = 0;
                    for (int i = -1; i <= 1; i++) {
                        for (int j = -1; j <= 1; j++) {
                            total += values.getOrDefault((x + i) + "," + (y + j), 0);
                        }
                    }
                    values.put(x + "," + y, total);
                    if (total > target && part2Res <= target) part2Res = total;
                }
                int oldDx = dx;
                dx = -dy;
                dy = oldDx;
            }
            side++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
