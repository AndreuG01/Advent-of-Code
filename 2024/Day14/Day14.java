import java.nio.file.*;
import java.util.*;

public class Day14 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int numRows, numCols;

    static void printGrid(int[][] positions) {
        int[][] counts = new int[numRows][numCols];
        for (int[] position : positions) counts[position[0]][position[1]]++;
        for (int x = 0; x < numRows; x++) {
            StringBuilder row = new StringBuilder();
            for (int y = 0; y < numCols; y++) {
                row.append(counts[x][y] > 0 ? Integer.toString(counts[x][y]) : ".");
            }
            System.out.println(row);
        }
    }

    static long part1(int[][] finalPositions) {
        long first = 0, second = 0, third = 0, fourth = 0;
        for (int[] position : finalPositions) {
            int x = position[0], y = position[1];
            if (x < numRows / 2 && y < numCols / 2) first++;
            if (x > numRows / 2 && y < numCols / 2) second++;
            if (x < numRows / 2 && y > numCols / 2) third++;
            if (x > numRows / 2 && y > numCols / 2) fourth++;
        }
        return first * second * third * fourth;
    }

    static int getConnectedComponents(int[][] positions) {
        int[][] grid = new int[numRows][numCols];
        for (int[] position : positions) grid[position[0]][position[1]] = 1;

        int[][] offsets = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int count = 0;
        for (int[] start : positions) {
            if (grid[start[0]][start[1]] != 1) continue;
            count++;
            // Visited cells are marked with a 2
            Deque<int[]> queue = new ArrayDeque<>();
            queue.push(start);
            grid[start[0]][start[1]] = 2;
            while (!queue.isEmpty()) {
                int[] current = queue.pop();
                for (int[] offset : offsets) {
                    int nr = current[0] + offset[0], nc = current[1] + offset[1];
                    if (nr >= 0 && nr < numRows && nc >= 0 && nc < numCols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2;
                        queue.push(new int[] {nr, nc});
                    }
                }
            }
        }
        return count;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int[][] positions = new int[fileContent.size()][];
        int[][] velocities = new int[fileContent.size()][];
        for (int i = 0; i < fileContent.size(); i++) {
            // "p=0,4 v=3,-3"
            String[] parts = fileContent.get(i).split(" ");
            String[] p = parts[0].substring(2).split(",");
            String[] v = parts[1].substring(2).split(",");
            positions[i] = new int[] {Integer.parseInt(p[1]), Integer.parseInt(p[0])};
            velocities[i] = new int[] {Integer.parseInt(v[1]), Integer.parseInt(v[0])};
            numRows = Math.max(numRows, positions[i][0] + 1);
            numCols = Math.max(numCols, positions[i][1] + 1);
        }

        int numSteps = 10000;
        long part1Res = 0;
        int part2Res = 0;
        int[][] part2Positions = new int[0][];
        for (int i = 0; i < numSteps; i++) {
            for (int robot = 0; robot < positions.length; robot++) {
                positions[robot][0] = Math.floorMod(positions[robot][0] + velocities[robot][0], numRows);
                positions[robot][1] = Math.floorMod(positions[robot][1] + velocities[robot][1], numCols);
            }
            if (i == 99) part1Res = part1(positions);
            if (getConnectedComponents(positions) <= 300) {  // 300 found by trial and error
                part2Res = i + 1;
                part2Positions = positions;
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        printGrid(part2Positions);
        System.out.println("Part 2 res: " + part2Res);
    }
}
