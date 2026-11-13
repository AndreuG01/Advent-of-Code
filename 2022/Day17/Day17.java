import java.nio.file.*;
import java.util.*;

public class Day17 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final int WIDE = 7;
    static final int PROFILE_ROWS = 32;

    // Each rock as its cells, from its bottom left corner
    static final int[][][] ROCKS = {
        {{0, 0}, {1, 0}, {2, 0}, {3, 0}},
        {{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}},
        {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {0, 1}, {0, 2}, {0, 3}},
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}}
    };

    static boolean fits(int[][] rock, int x, int y, List<Integer> chamber) {
        for (int[] cell : rock) {
            int cellX = x + cell[0], cellY = y + cell[1];
            if (cellX < 0 || cellX >= WIDE || cellY < 0) return false;
            if (cellY < chamber.size() && (chamber.get(cellY) & (1 << cellX)) != 0) return false;
        }
        return true;
    }

    static long towerHeight(String jets, long totalRocks) {
        List<Integer> chamber = new ArrayList<>();  // every row is a bitmask of its cells
        Map<String, long[]> seen = new HashMap<>();
        long rockNum = 0;
        long skippedHeight = 0;
        int jet = 0;

        while (rockNum < totalRocks) {
            int[][] rock = ROCKS[(int) (rockNum % 5)];
            int x = 2, y = chamber.size() + 3;
            while (true) {
                int push = jets.charAt(jet) == '>' ? 1 : -1;
                jet = (jet + 1) % jets.length();
                if (fits(rock, x + push, y, chamber)) x += push;
                if (!fits(rock, x, y - 1, chamber)) break;
                y -= 1;
            }
            for (int[] cell : rock) {
                while (chamber.size() <= y + cell[1]) chamber.add(0);
                chamber.set(y + cell[1], chamber.get(y + cell[1]) | (1 << (x + cell[0])));
            }
            rockNum += 1;

            // Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
            if (skippedHeight == 0 && chamber.size() >= PROFILE_ROWS) {
                String key = rockNum % 5 + "," + jet + "," + chamber.subList(chamber.size() - PROFILE_ROWS, chamber.size());
                if (seen.containsKey(key)) {
                    long cycleRocks = rockNum - seen.get(key)[0];
                    long cycleHeight = chamber.size() - seen.get(key)[1];
                    long cycles = (totalRocks - rockNum) / cycleRocks;
                    rockNum += cycles * cycleRocks;
                    skippedHeight = cycles * cycleHeight;
                } else {
                    seen.put(key, new long[] {rockNum, chamber.size()});
                }
            }
        }
        return chamber.size() + skippedHeight;
    }

    public static void main(String[] args) throws Exception {
        String jets = readText(args[0]);

        long part1Res = towerHeight(jets, 2022);
        long part2Res = towerHeight(jets, 1000000000000L);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
