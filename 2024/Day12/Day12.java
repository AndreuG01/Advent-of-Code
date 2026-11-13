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
    static int rows, cols;
    static boolean[][] visited;

    // Cells have a border around the grid, so that the neighbours of the edges have their own id
    static int cell(int x, int y) {
        return (x + 1) * (cols + 2) + y + 1;
    }

    static int getPerimeter(List<int[]> region, Set<Integer> points) {
        int perimeter = 0;
        for (int[] point : region) {
            int x = point[0], y = point[1];
            int[] neighbours = {cell(x - 1, y), cell(x + 1, y), cell(x, y - 1), cell(x, y + 1)};
            perimeter += 4;
            for (int neighbour : neighbours) {
                if (points.contains(neighbour)) perimeter--;
            }
        }
        return perimeter;
    }

    static int getSides(List<int[]> region, Set<Integer> points) {
        // A polygon has as many sides as corners, so count the corners of every
        // cell. Looking at two perpendicular neighbours (and the cell diagonal to
        // both): if neither is in the region it is an outer corner, and if both
        // are but the diagonal isn't it is an inner corner.
        int corners = 0;
        int[][] offsets = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
        for (int[] point : region) {
            int x = point[0], y = point[1];
            for (int[] offset : offsets) {
                boolean sideA = points.contains(cell(x + offset[0], y));
                boolean sideB = points.contains(cell(x, y + offset[1]));
                boolean diagonal = points.contains(cell(x + offset[0], y + offset[1]));
                if ((!sideA && !sideB) || (sideA && sideB && !diagonal)) corners++;
            }
        }
        return corners;
    }

    static List<int[]> dfs(int x, int y) {
        int[][] offsets = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        char plantType = grid.get(x).charAt(y);
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {x, y});
        List<int[]> region = new ArrayList<>();
        while (!stack.isEmpty()) {
            int[] current = stack.pop();
            int cx = current[0], cy = current[1];
            if (visited[cx][cy]) continue;
            visited[cx][cy] = true;
            region.add(current);
            for (int[] offset : offsets) {
                int nx = cx + offset[0], ny = cy + offset[1];
                if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && !visited[nx][ny] && grid.get(nx).charAt(ny) == plantType) {
                    stack.push(new int[] {nx, ny});
                }
            }
        }
        return region;
    }

    public static void main(String[] args) throws Exception {
        grid = readLines(args[0]);
        rows = grid.size();
        cols = grid.get(0).length();
        visited = new boolean[rows][cols];

        long part1Res = 0;
        long part2Res = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (visited[r][c]) continue;
                List<int[]> region = dfs(r, c);
                Set<Integer> points = new HashSet<>();
                for (int[] point : region) points.add(cell(point[0], point[1]));
                part1Res += (long) region.size() * getPerimeter(region, points);
                part2Res += (long) region.size() * getSides(region, points);
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
