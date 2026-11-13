import java.nio.file.*;
import java.util.*;

public class Day12 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<String> grid;

    static int height(char c) {
        if (c == 'S') return 'a';
        if (c == 'E') return 'z';
        return c;
    }

    // Breadth first search. It goes backwards from the end, so both parts can start from E:
    // going from a to b backwards is a forwards step from b to a
    static int shortestPath(int start, Set<Integer> goals) {
        int rows = grid.size(), columns = grid.get(0).length();
        int[][] moves = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int[] cost = new int[rows * columns];
        Arrays.fill(cost, -1);
        cost[start] = 0;
        Deque<Integer> queue = new ArrayDeque<>();
        queue.add(start);
        while (!queue.isEmpty()) {
            int current = queue.poll();
            if (goals.contains(current)) return cost[current];
            int i = current / columns, j = current % columns;
            for (int[] move : moves) {
                int x = i + move[0], y = j + move[1];
                if (x < 0 || x >= rows || y < 0 || y >= columns || cost[x * columns + y] != -1) continue;
                if (height(grid.get(i).charAt(j)) <= height(grid.get(x).charAt(y)) + 1) {
                    cost[x * columns + y] = cost[current] + 1;
                    queue.add(x * columns + y);
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) throws Exception {
        grid = readLines(args[0]);

        int columns = grid.get(0).length();
        int start = 0, end = 0;
        Set<Integer> lowest = new HashSet<>();
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < columns; j++) {
                char c = grid.get(i).charAt(j);
                if (c == 'S') start = i * columns + j;
                if (c == 'E') end = i * columns + j;
                if (height(c) == 'a') lowest.add(i * columns + j);
            }
        }

        int part1Res = shortestPath(end, Set.of(start));
        int part2Res = shortestPath(end, lowest);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
