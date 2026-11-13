import java.nio.file.*;
import java.util.*;

public class Day11 {
    static final int[][] DIRECTIONS = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    static String[] grid;
    static int rows, cols;

    static boolean inside(int r, int c) {
        return 0 <= r && r < rows && 0 <= c && c < cols;
    }

    static List<Integer> adjacentSeats(int row, int col) {
        List<Integer> res = new ArrayList<>();
        for (int[] direction : DIRECTIONS) {
            int r = row + direction[0], c = col + direction[1];
            if (inside(r, c) && grid[r].charAt(c) != '.') res.add(r * cols + c);
        }
        return res;
    }

    static List<Integer> visibleSeats(int row, int col) {
        List<Integer> res = new ArrayList<>();
        for (int[] direction : DIRECTIONS) {
            int r = row + direction[0], c = col + direction[1];
            while (inside(r, c)) {
                if (grid[r].charAt(c) != '.') {
                    res.add(r * cols + c);
                    break;
                }
                r += direction[0];
                c += direction[1];
            }
        }
        return res;
    }

    static int simulate(boolean visible, int tolerance) {
        // The neighbours of a seat never change, so they are found only once
        Map<Integer, List<Integer>> neighbours = new HashMap<>();
        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                if (grid[row].charAt(col) != '.') {
                    neighbours.put(row * cols + col, visible ? visibleSeats(row, col) : adjacentSeats(row, col));
                }
            }
        }

        boolean[] occupied = new boolean[rows * cols];
        while (true) {
            boolean[] newOccupied = new boolean[rows * cols];
            for (var entry : neighbours.entrySet()) {
                int seat = entry.getKey();
                int count = 0;
                for (int other : entry.getValue()) {
                    if (occupied[other]) count++;
                }
                if ((!occupied[seat] && count == 0) || (occupied[seat] && count < tolerance)) newOccupied[seat] = true;
            }
            if (Arrays.equals(newOccupied, occupied)) {
                int total = 0;
                for (boolean seat : occupied) {
                    if (seat) total++;
                }
                return total;
            }
            occupied = newOccupied;
        }
    }

    public static void main(String[] args) throws Exception {
        grid = Files.readString(Path.of(args[0])).strip().split("\n");
        rows = grid.length;
        cols = grid[0].length();

        int part1Res = simulate(false, 4);
        int part2Res = simulate(true, 5);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
