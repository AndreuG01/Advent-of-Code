import java.nio.file.*;
import java.util.*;

public class Day18 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Number of tiles of the shortest path, or 0 if there is no path
    static int bfsPath(List<int[]> blockedPositions, int dims) {
        int[][] tiles = new int[dims][dims];  // Tiles on the way here, -1 if blocked
        for (int[] position : blockedPositions) tiles[position[0]][position[1]] = -1;

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        Deque<int[]> queue = new ArrayDeque<>();
        queue.add(new int[] {0, 0});
        tiles[0][0] = 1;
        while (!queue.isEmpty()) {
            int[] current = queue.poll();
            int x = current[0], y = current[1];
            if (x == dims - 1 && y == dims - 1) return tiles[x][y];
            for (int[] direction : directions) {
                int nx = x + direction[0], ny = y + direction[1];
                if (nx >= 0 && nx < dims && ny >= 0 && ny < dims && tiles[nx][ny] == 0) {
                    tiles[nx][ny] = tiles[x][y] + 1;
                    queue.add(new int[] {nx, ny});
                }
            }
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int numBytes = 1024;
        List<int[]> blockedPositions = new ArrayList<>();
        for (String line : fileContent) {
            String[] parts = line.split(",");
            blockedPositions.add(new int[] {Integer.parseInt(parts[1]), Integer.parseInt(parts[0])});
        }
        List<int[]> part1BlockedPositions = blockedPositions.subList(0, Math.min(blockedPositions.size(), numBytes + 1));

        int dims = 71;
        int part1Res = bfsPath(part1BlockedPositions, dims) - 1;

        // Binary search for part 2, to do a "speeded up brute force approach"
        int left = 0, right = blockedPositions.size() - 1;
        int firstFailure = -1;
        while (left <= right) {
            int idx = left + (right - left) / 2;
            if (bfsPath(blockedPositions.subList(0, idx), dims) > 0) {
                left = idx + 1;
            } else {
                firstFailure = idx;
                right = idx - 1;
            }
        }

        // Reverse it because we have reversed it when reading the input. Without
        // any failure the index counts from the end, as a negative index does in Python.
        int last = firstFailure - 1;
        if (last < 0) last += blockedPositions.size();
        int[] firstPos = blockedPositions.get(last);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + firstPos[1] + "," + firstPos[0]);
    }
}
