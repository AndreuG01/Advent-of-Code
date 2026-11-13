import java.nio.file.*;
import java.util.*;

public class Day11 {
    static long solve(List<int[]> positions, long increase, List<Integer> doubleRows, List<Integer> doubleCols) {
        long res = 0;
        for (int i = 0; i < positions.size(); i++) {
            for (int j = i + 1; j < positions.size(); j++) {
                int[] a = positions.get(i);
                int[] b = positions.get(j);

                long length = 0;
                for (int row : doubleRows) {
                    if (Math.min(a[0], b[0]) <= row && row <= Math.max(a[0], b[0])) length++;
                }
                for (int col : doubleCols) {
                    if (Math.min(a[1], b[1]) <= col && col <= Math.max(a[1], b[1])) length++;
                }

                // Manhattan distance between the pair of galaxies
                res += Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]) + length * increase;
            }
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        // First, expand the input
        List<Integer> doubleRows = new ArrayList<>();
        List<Integer> doubleCols = new ArrayList<>();

        for (int i = 0; i < fileContent.size(); i++) {
            if (!fileContent.get(i).contains("#")) doubleRows.add(i);
        }

        for (int j = 0; j < fileContent.get(0).length(); j++) {
            boolean emptyCol = true;
            for (String row : fileContent) {
                if (row.charAt(j) == '#') emptyCol = false;
            }
            if (emptyCol) doubleCols.add(j);
        }

        // Store positions where galaxies are included
        List<int[]> positions = new ArrayList<>();
        for (int i = 0; i < fileContent.size(); i++) {
            for (int j = 0; j < fileContent.get(0).length(); j++) {
                if (fileContent.get(i).charAt(j) == '#') positions.add(new int[]{i, j});
            }
        }

        System.out.println("Part 1 res: " + solve(positions, 1, doubleRows, doubleCols));
        System.out.println("Part 2 res: " + solve(positions, 999999, doubleRows, doubleCols));
    }
}
