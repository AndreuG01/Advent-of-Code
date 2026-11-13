import java.nio.file.*;
import java.util.*;

public class Day20 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}
    record State(Point cell, int level) {}
    record Walk(State state, int steps) {}
    record Portal(Point target, int change) {}

    static char[][] grid;
    static int width, height;
    static Map<Point, Portal> portals = new HashMap<>();  // portals[cell] = where it leads, how the level changes
    static Point start, end;

    static boolean isUpper(int x, int y) {
        return x < width && y < height && Character.isUpperCase(grid[y][x]);
    }

    static boolean isOuter(Point cell) {
        return cell.x == 2 || cell.y == 2 || cell.x == width - 3 || cell.y == height - 3;
    }

    static int shortestPath(boolean recursive) {
        State first = new State(start, 0);
        ArrayDeque<Walk> queue = new ArrayDeque<>(List.of(new Walk(first, 0)));
        Set<State> seen = new HashSet<>(Set.of(first));
        int[][] directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!queue.isEmpty()) {
            Walk walk = queue.pollFirst();
            Point cell = walk.state.cell;
            int level = walk.state.level;
            if (cell.equals(end) && level == 0) return walk.steps;
            List<State> moves = new ArrayList<>();
            for (int[] direction : directions) {
                int nx = cell.x + direction[0], ny = cell.y + direction[1];
                if (grid[ny][nx] == '.') moves.add(new State(new Point(nx, ny), level));
            }
            Portal portal = portals.get(cell);
            if (portal != null) {
                if (!recursive) moves.add(new State(portal.target, 0));
                else if (0 <= level + portal.change && level + portal.change <= portals.size()) moves.add(new State(portal.target, level + portal.change));
            }
            for (State move : moves) {
                if (seen.add(move)) queue.addLast(new Walk(move, walk.steps + 1));
            }
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        // Not stripped at the start: the first lines start with spaces that matter
        List<String> lines = Files.readString(Path.of(args[0])).stripTrailing().lines().toList();
        height = lines.size();
        width = lines.stream().mapToInt(String::length).max().getAsInt();
        grid = new char[height][width];
        for (int y = 0; y < height; y++) {
            Arrays.fill(grid[y], ' ');
            lines.get(y).getChars(0, lines.get(y).length(), grid[y], 0);
        }

        // labels[name] = the open cells next to that label
        Map<String, List<Point>> labels = new HashMap<>();
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (!isUpper(x, y)) continue;
                // Each label is read once, from its first letter
                String name;
                Point cell;
                if (isUpper(x + 1, y)) {
                    name = "" + grid[y][x] + grid[y][x + 1];
                    cell = x + 2 < width && grid[y][x + 2] == '.' ? new Point(x + 2, y) : new Point(x - 1, y);
                } else if (isUpper(x, y + 1)) {
                    name = "" + grid[y][x] + grid[y + 1][x];
                    cell = y + 2 < height && grid[y + 2][x] == '.' ? new Point(x, y + 2) : new Point(x, y - 1);
                } else {
                    continue;
                }
                labels.computeIfAbsent(name, key -> new ArrayList<>()).add(cell);
            }
        }

        for (List<Point> cells : labels.values()) {
            if (cells.size() == 2) {
                portals.put(cells.get(0), new Portal(cells.get(1), isOuter(cells.get(0)) ? -1 : 1));
                portals.put(cells.get(1), new Portal(cells.get(0), isOuter(cells.get(1)) ? -1 : 1));
            }
        }
        start = labels.get("AA").get(0);
        end = labels.get("ZZ").get(0);

        System.out.println("Part 1 res: " + shortestPath(false));
        System.out.println("Part 2 res: " + shortestPath(true));
    }
}
