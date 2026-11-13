import java.nio.file.*;
import java.util.*;

public class Day18 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}
    record Walk(Point point, int steps, int doors) {}
    record Edge(char key, int distance, int doors) {}
    record State(int steps, String places, int keys) {}

    static List<Edge> edgesFrom(char[][] grid, Point start) {
        // One edge per key: steps to the key, doors in the way as a bit mask
        List<Edge> edges = new ArrayList<>();
        Set<Point> seen = new HashSet<>(Set.of(start));
        ArrayDeque<Walk> queue = new ArrayDeque<>(List.of(new Walk(start, 0, 0)));
        int[][] moves = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!queue.isEmpty()) {
            Walk walk = queue.pollFirst();
            for (int[] move : moves) {
                Point next = new Point(walk.point.x + move[0], walk.point.y + move[1]);
                char c = grid[next.y][next.x];
                if (c == '#' || seen.contains(next)) continue;
                seen.add(next);
                int doors = walk.doors;
                if (Character.isUpperCase(c)) doors |= 1 << (c - 'A');
                if (Character.isLowerCase(c)) edges.add(new Edge(c, walk.steps + 1, doors));
                queue.addLast(new Walk(next, walk.steps + 1, doors));
            }
        }
        return edges;
    }

    static int shortestPath(char[][] grid) {
        // The robots are named by a digit, the keys by their letter
        Map<Character, List<Edge>> edges = new HashMap<>();
        StringBuilder robots = new StringBuilder();
        int allKeys = 0;
        for (int y = 0; y < grid.length; y++) {
            for (int x = 0; x < grid[y].length; x++) {
                char c = grid[y][x];
                if (c == '@') {
                    char name = (char) ('0' + robots.length());
                    robots.append(name);
                    edges.put(name, edgesFrom(grid, new Point(x, y)));
                } else if (Character.isLowerCase(c)) {
                    allKeys |= 1 << (c - 'a');
                    edges.put(c, edgesFrom(grid, new Point(x, y)));
                }
            }
        }

        // Dijkstra over (where every robot is, which keys we have)
        PriorityQueue<State> queue = new PriorityQueue<>(Comparator.comparingInt(State::steps));
        Map<String, Integer> best = new HashMap<>();
        queue.add(new State(0, robots.toString(), 0));
        best.put(robots + ",0", 0);
        while (!queue.isEmpty()) {
            State state = queue.poll();
            if (state.keys == allKeys) return state.steps;
            if (state.steps > best.get(state.places + "," + state.keys)) continue;
            for (int i = 0; i < state.places.length(); i++) {
                for (Edge edge : edges.get(state.places.charAt(i))) {
                    int bit = 1 << (edge.key - 'a');
                    if ((state.keys & bit) != 0 || (edge.doors & ~state.keys) != 0) continue;
                    String newPlaces = state.places.substring(0, i) + edge.key + state.places.substring(i + 1);
                    int newKeys = state.keys | bit;
                    int total = state.steps + edge.distance;
                    String name = newPlaces + "," + newKeys;
                    if (total < best.getOrDefault(name, Integer.MAX_VALUE)) {
                        best.put(name, total);
                        queue.add(new State(total, newPlaces, newKeys));
                    }
                }
            }
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        char[][] grid = readLines(args[0]).stream().map(String::toCharArray).toArray(char[][]::new);
        int part1Res = shortestPath(grid);
        int part2Res = 0;

        // Part 2 splits the entrance in four, if the 3x3 around it is open
        int entrances = 0, x = 0, y = 0;
        for (int row = 0; row < grid.length; row++) {
            for (int column = 0; column < grid[row].length; column++) {
                if (grid[row][column] == '@') {
                    entrances++;
                    if (entrances == 1) {
                        x = column;
                        y = row;
                    }
                }
            }
        }
        int openAround = 0;
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (grid[y + dy][x + dx] == '.') openAround++;
            }
        }
        if (entrances == 1 && openAround == 8) {
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) grid[y + dy][x + dx] = dx != 0 && dy != 0 ? '@' : '#';
            }
            part2Res = shortestPath(grid);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
