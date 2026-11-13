import java.nio.file.*;
import java.util.*;

public class Day14 {
    static void tiltNorth(char[][] grid) {
        for (int col = 0; col < grid[0].length; col++) {
            int free = 0;  // First row a rock rolling north can reach
            for (int row = 0; row < grid.length; row++) {
                if (grid[row][col] == '#') {
                    free = row + 1;
                } else if (grid[row][col] == 'O') {
                    grid[row][col] = '.';
                    grid[free][col] = 'O';
                    free++;
                }
            }
        }
    }

    // Clockwise: after this, the old west side is the new north side
    static char[][] rotate(char[][] grid) {
        int numRows = grid.length;
        char[][] res = new char[grid[0].length][numRows];
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < grid[0].length; j++) res[j][numRows - 1 - i] = grid[i][j];
        }
        return res;
    }

    static long totalLoad(char[][] grid) {
        long res = 0;
        for (int i = 0; i < grid.length; i++) {
            for (char c : grid[i]) {
                if (c == 'O') res += grid.length - i;
            }
        }
        return res;
    }

    static char[][] spinCycle(char[][] grid) {
        for (int i = 0; i < 4; i++) {  // North, west, south and east
            tiltNorth(grid);
            grid = rotate(grid);
        }
        return grid;
    }

    static char[][] parse(List<String> lines) {
        char[][] grid = new char[lines.size()][];
        for (int i = 0; i < lines.size(); i++) grid[i] = lines.get(i).toCharArray();
        return grid;
    }

    static String key(char[][] grid) {
        StringBuilder res = new StringBuilder();
        for (char[] row : grid) res.append(row);
        return res.toString();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        char[][] grid = parse(fileContent);
        tiltNorth(grid);
        long part1Res = totalLoad(grid);

        // The platform ends up repeating itself, so only the position in the loop matters
        long totalCycles = 1000000000L;
        long part2Res = 0;
        grid = parse(fileContent);
        Map<String, Integer> seen = new HashMap<>();
        List<Long> loads = new ArrayList<>();
        int cycle = 0;
        while (true) {
            String key = key(grid);
            if (seen.containsKey(key)) {
                int start = seen.get(key);
                int loopLength = cycle - start;
                part2Res = loads.get((int) (start + (totalCycles - start) % loopLength));
                break;
            }
            seen.put(key, cycle);
            loads.add(totalLoad(grid));
            grid = spinCycle(grid);
            cycle++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
