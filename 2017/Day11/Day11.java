import java.nio.file.*;
import java.util.*;

public class Day11 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int distance(int q, int r) {
        return (Math.abs(q) + Math.abs(r) + Math.abs(q + r)) / 2;
    }

    public static void main(String[] args) throws Exception {
        // Axial coordinates for a hex grid
        Map<String, int[]> moves = Map.of(
            "n", new int[] {0, -1}, "ne", new int[] {1, -1}, "se", new int[] {1, 0},
            "s", new int[] {0, 1}, "sw", new int[] {-1, 1}, "nw", new int[] {-1, 0});

        int part2Res = 0;

        int q = 0, r = 0;
        for (String step : readText(args[0]).split(",")) {
            q += moves.get(step)[0];
            r += moves.get(step)[1];
            part2Res = Math.max(part2Res, distance(q, r));
        }
        int part1Res = distance(q, r);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
