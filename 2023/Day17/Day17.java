import java.nio.file.*;
import java.util.*;

public class Day17 {
    static int[][] grid;
    static int numRows;
    static int numCols;

    // Dijkstra. After each move the crucible must turn, so the state only needs
    // the position and whether the last move was horizontal or vertical
    static int leastHeatLoss(int minStraight, int maxStraight) {
        // Every state is {heat, row, col, vertical}
        PriorityQueue<int[]> queue = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        queue.add(new int[]{0, 0, 0, 0});
        queue.add(new int[]{0, 0, 0, 1});
        int[] best = new int[numRows * numCols * 2];
        Arrays.fill(best, Integer.MAX_VALUE);

        while (!queue.isEmpty()) {
            int[] state = queue.poll();
            int heat = state[0];
            int row = state[1];
            int col = state[2];
            int vertical = state[3];
            if (row == numRows - 1 && col == numCols - 1) return heat;
            int key = (row * numCols + col) * 2 + vertical;
            if (best[key] <= heat) continue;
            best[key] = heat;

            // Turn and go straight for every allowed distance, on both sides
            for (int sign : new int[]{-1, 1}) {
                int newHeat = heat;
                for (int steps = 1; steps <= maxStraight; steps++) {
                    int newRow = row + (vertical == 1 ? 0 : sign * steps);
                    int newCol = col + (vertical == 1 ? sign * steps : 0);
                    if (newRow < 0 || newRow >= numRows || newCol < 0 || newCol >= numCols) break;
                    newHeat += grid[newRow][newCol];
                    if (steps >= minStraight) queue.add(new int[]{newHeat, newRow, newCol, 1 - vertical});
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        numRows = fileContent.size();
        numCols = fileContent.get(0).length();
        grid = new int[numRows][numCols];
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < numCols; j++) grid[i][j] = fileContent.get(i).charAt(j) - '0';
        }

        System.out.println("Part 1 res: " + leastHeatLoss(1, 3));
        System.out.println("Part 2 res: " + leastHeatLoss(4, 10));
    }
}
