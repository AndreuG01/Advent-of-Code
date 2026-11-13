import java.nio.file.*;
import java.util.*;

public class Day21 {
    record Pos(int row, int col) {}

    static final int[][] DIRECTIONS = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    static List<String> fileContent;
    static int numRows;
    static int numCols;
    static Pos start;

    // The map repeats forever, and the frontier grows in a regular way: the plots
    // reachable every two map widths follow a quadratic. Walks until the second
    // differences settle, then extends the sequence up to the target
    static long infiniteCounts(long target) {
        long period = 2L * numRows;
        long remainder = target % period;

        Set<Pos> visited = new HashSet<>(List.of(start));
        List<Pos> frontier = List.of(start);
        long[] reached = {1, 0};  // Plots first reached at an even and at an odd number of steps
        List<Long> values = new ArrayList<>();
        long step = 0;
        while (true) {
            if (step % period == remainder) {
                values.add(reached[(int) (step % 2)]);
                if (step == target) return values.get(values.size() - 1);
                if (values.size() >= 5) {
                    List<Long> firstDiffs = new ArrayList<>();
                    for (int i = 1; i < values.size(); i++) firstDiffs.add(values.get(i) - values.get(i - 1));
                    List<Long> secondDiffs = new ArrayList<>();
                    for (int i = 1; i < firstDiffs.size(); i++) secondDiffs.add(firstDiffs.get(i) - firstDiffs.get(i - 1));
                    int last = secondDiffs.size() - 1;
                    long secondDiff = secondDiffs.get(last);
                    if (secondDiff == secondDiffs.get(last - 1) && secondDiff == secondDiffs.get(last - 2)) {
                        long remaining = (target - step) / period;
                        return values.get(values.size() - 1) + remaining * firstDiffs.get(firstDiffs.size() - 1)
                             + secondDiff * remaining * (remaining + 1) / 2;
                    }
                }
            }

            step++;
            List<Pos> newFrontier = new ArrayList<>();
            for (Pos pos : frontier) {
                for (int[] direction : DIRECTIONS) {
                    Pos newPos = new Pos(pos.row + direction[0], pos.col + direction[1]);
                    char tile = fileContent.get(Math.floorMod(newPos.row, numRows)).charAt(Math.floorMod(newPos.col, numCols));
                    if (tile != '#' && visited.add(newPos)) newFrontier.add(newPos);
                }
            }
            reached[(int) (step % 2)] += newFrontier.size();
            frontier = newFrontier;
        }
    }

    public static void main(String[] args) throws Exception {
        fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        numRows = fileContent.size();
        numCols = fileContent.get(0).length();

        for (int i = 0; i < numRows; i++) {
            int col = fileContent.get(i).indexOf('S');
            if (col != -1) start = new Pos(i, col);
        }

        // The example asks for 6 steps instead of 64
        boolean example = args[0].contains("example");
        int steps = example ? 6 : 64;

        Set<Pos> reachable = new HashSet<>(List.of(start));
        for (int i = 0; i < steps; i++) {
            Set<Pos> newReachable = new HashSet<>();
            for (Pos pos : reachable) {
                for (int[] direction : DIRECTIONS) {
                    int newRow = pos.row + direction[0];
                    int newCol = pos.col + direction[1];
                    if (0 <= newRow && newRow < numRows && 0 <= newCol && newCol < numCols
                            && fileContent.get(newRow).charAt(newCol) != '#') {
                        newReachable.add(new Pos(newRow, newCol));
                    }
                }
            }
            reachable = newReachable;
        }

        long part1Res = reachable.size();

        // The example gives the result for 5000 steps
        long part2Res = infiniteCounts(example ? 5000 : 26501365);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
