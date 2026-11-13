import java.nio.file.*;
import java.util.*;

public class Day22 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final int CLEAN = 0, INFECTED = 2, FLAGGED = 3;

    // A node as one number, so it hashes fast
    static long key(int row, int col) {
        return (long) row * 1000000 + col;
    }

    public static void main(String[] args) throws Exception {
        List<String> lines = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        Set<Long> infected = new HashSet<>();
        for (int row = 0; row < lines.size(); row++) {
            for (int col = 0; col < lines.get(row).length(); col++) {
                if (lines.get(row).charAt(col) == '#') infected.add(key(row, col));
            }
        }
        Set<Long> firstInfected = new HashSet<>(infected);

        int startRow = lines.size() / 2, startCol = lines.get(0).length() / 2;
        int row = startRow, col = startCol, dRow = -1, dCol = 0;
        for (int burst = 0; burst < 10000; burst++) {
            int oldRow = dRow;
            if (infected.contains(key(row, col))) {
                dRow = dCol;  // right
                dCol = -oldRow;
                infected.remove(key(row, col));
            } else {
                dRow = -dCol;  // left
                dCol = oldRow;
                infected.add(key(row, col));
                part1Res++;
            }
            row += dRow;
            col += dCol;
        }

        // Part 2: nodes go clean -> weakened -> infected -> flagged -> clean
        Map<Long, Integer> nodes = new HashMap<>();
        for (long node : firstInfected) nodes.put(node, INFECTED);
        row = startRow;
        col = startCol;
        dRow = -1;
        dCol = 0;
        for (int burst = 0; burst < 10000000; burst++) {
            long node = key(row, col);
            int state = nodes.getOrDefault(node, CLEAN);
            int oldRow = dRow;
            if (state == CLEAN) {
                dRow = -dCol;  // left
                dCol = oldRow;
            } else if (state == INFECTED) {
                dRow = dCol;  // right
                dCol = -oldRow;
            } else if (state == FLAGGED) {
                dRow = -dRow;  // back
                dCol = -dCol;
            } else {
                part2Res++;  // a weakened node becomes infected
            }
            nodes.put(node, (state + 1) % 4);
            row += dRow;
            col += dCol;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
