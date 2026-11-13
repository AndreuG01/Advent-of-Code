import java.nio.file.*;
import java.util.*;

public class Day21 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<String, List<String>> rules = new HashMap<>();

    static List<String> rotate(List<String> pattern) {
        int size = pattern.size();
        List<String> rotated = new ArrayList<>();
        for (int row = 0; row < size; row++) {
            StringBuilder line = new StringBuilder();
            for (int col = 0; col < size; col++) line.append(pattern.get(size - 1 - col).charAt(row));
            rotated.add(line.toString());
        }
        return rotated;
    }

    static List<String> enhance(List<String> grid) {
        int block = grid.size() % 2 == 0 ? 2 : 3;
        List<String> newGrid = new ArrayList<>();
        for (int top = 0; top < grid.size(); top += block) {
            StringBuilder[] newRows = new StringBuilder[block + 1];
            for (int i = 0; i <= block; i++) newRows[i] = new StringBuilder();
            for (int left = 0; left < grid.size(); left += block) {
                List<String> square = new ArrayList<>();
                for (int i = 0; i < block; i++) square.add(grid.get(top + i).substring(left, left + block));
                List<String> result = rules.get(String.join("/", square));
                for (int i = 0; i <= block; i++) newRows[i].append(result.get(i));
            }
            for (StringBuilder row : newRows) newGrid.add(row.toString());
        }
        return newGrid;
    }

    static int pixelsOn(List<String> grid) {
        int total = 0;
        for (String row : grid) total += row.chars().filter(pixel -> pixel == '#').count();
        return total;
    }

    public static void main(String[] args) throws Exception {
        // Store every rotation and flip of each rule, so a lookup is enough
        for (String line : readLines(args[0])) {
            String[] parts = line.split(" => ");
            List<String> pattern = Arrays.asList(parts[0].split("/"));
            List<String> result = Arrays.asList(parts[1].split("/"));
            for (int i = 0; i < 4; i++) {
                pattern = rotate(pattern);
                rules.put(String.join("/", pattern), result);
                List<String> flipped = new ArrayList<>(pattern);
                Collections.reverse(flipped);
                rules.put(String.join("/", flipped), result);
            }
        }

        // The example only has rules for two enhancements
        boolean example = args[0].contains("example");
        int part1Iterations = example ? 2 : 5;
        int part2Iterations = example ? 2 : 18;

        int part1Res = 0;
        List<String> grid = List.of(".#.", "..#", "###");
        for (int iteration = 1; iteration <= part2Iterations; iteration++) {
            grid = enhance(grid);
            if (iteration == part1Iterations) part1Res = pixelsOn(grid);
        }
        int part2Res = pixelsOn(grid);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
