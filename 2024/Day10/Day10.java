import java.nio.file.*;
import java.util.*;

public class Day10 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<String> grid;

    // Returns how many paths reach a 9 from (x, y), noting which 9s they end in
    static int findAllPaths(int x, int y, Set<Integer> destinations) {
        if (grid.get(x).charAt(y) == '9') {
            destinations.add(x * grid.get(0).length() + y);
            return 1;
        }
        int[][] offsets = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int paths = 0;
        for (int[] offset : offsets) {
            int nx = x + offset[0], ny = y + offset[1];
            if (nx >= 0 && nx < grid.size() && ny >= 0 && ny < grid.get(0).length()
                    && grid.get(nx).charAt(ny) - grid.get(x).charAt(y) == 1) {
                paths += findAllPaths(nx, ny, destinations);
            }
        }
        return paths;
    }

    public static void main(String[] args) throws Exception {
        grid = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid.get(0).length(); j++) {
                if (grid.get(i).charAt(j) == '0') {
                    Set<Integer> destinations = new HashSet<>();
                    part2Res += findAllPaths(i, j, destinations);
                    part1Res += destinations.size();
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
