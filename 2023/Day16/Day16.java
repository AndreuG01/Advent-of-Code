import java.nio.file.*;
import java.util.*;

public class Day16 {
    static List<String> fileContent;
    static int numRows;
    static int numCols;

    // Every direction is {row, column}
    static int[][] nextDirections(char tile, int[] direction) {
        int rowDir = direction[0];
        int colDir = direction[1];
        if (tile == '/') return new int[][]{{-colDir, -rowDir}};
        if (tile == '\\') return new int[][]{{colDir, rowDir}};
        if (tile == '|' && colDir != 0) return new int[][]{{-1, 0}, {1, 0}};
        if (tile == '-' && rowDir != 0) return new int[][]{{0, -1}, {0, 1}};
        return new int[][]{direction};
    }

    // Bit of a direction in the seen grid
    static int directionBit(int rowDir, int colDir) {
        if (rowDir == -1) return 1;
        if (rowDir == 1) return 2;
        return colDir == -1 ? 4 : 8;
    }

    static long energized(int startRow, int startCol, int rowDir, int colDir) {
        int[][] seen = new int[numRows][numCols];
        Deque<int[]> beams = new ArrayDeque<>();
        beams.push(new int[]{startRow, startCol, rowDir, colDir});
        while (!beams.isEmpty()) {
            int[] beam = beams.pop();
            int row = beam[0];
            int col = beam[1];
            if (row < 0 || row >= numRows || col < 0 || col >= numCols) continue;
            int bit = directionBit(beam[2], beam[3]);
            if ((seen[row][col] & bit) != 0) continue;
            seen[row][col] |= bit;
            for (int[] newDirection : nextDirections(fileContent.get(row).charAt(col), new int[]{beam[2], beam[3]})) {
                beams.push(new int[]{row + newDirection[0], col + newDirection[1], newDirection[0], newDirection[1]});
            }
        }

        long res = 0;
        for (int[] row : seen) {
            for (int tile : row) {
                if (tile != 0) res++;
            }
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        numRows = fileContent.size();
        numCols = fileContent.get(0).length();

        long part1Res = energized(0, 0, 0, 1);

        // Part 2: the beam can enter from any edge tile, heading away from that edge
        long part2Res = 0;
        for (int row = 0; row < numRows; row++) {
            part2Res = Math.max(part2Res, energized(row, 0, 0, 1));
            part2Res = Math.max(part2Res, energized(row, numCols - 1, 0, -1));
        }
        for (int col = 0; col < numCols; col++) {
            part2Res = Math.max(part2Res, energized(0, col, 1, 0));
            part2Res = Math.max(part2Res, energized(numRows - 1, col, -1, 0));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
