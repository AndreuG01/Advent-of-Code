import java.nio.file.*;

public class Day3 {
    static String[] grid;

    static long countTrees(int right, int down) {
        long trees = 0;
        int col = 0;
        for (int row = 0; row < grid.length; row += down) {
            // The pattern repeats to the right
            if (grid[row].charAt(col % grid[row].length()) == '#') trees++;
            col += right;
        }
        return trees;
    }

    public static void main(String[] args) throws Exception {
        grid = Files.readString(Path.of(args[0])).strip().split("\n");

        long part1Res = countTrees(3, 1);
        long part2Res = 1;

        int[][] slopes = {{1, 1}, {3, 1}, {5, 1}, {7, 1}, {1, 2}};
        for (int[] slope : slopes) part2Res *= countTrees(slope[0], slope[1]);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
