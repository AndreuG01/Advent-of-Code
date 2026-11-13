import java.nio.file.*;
import java.util.*;

public class Day1 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Point(int x, int y) {}

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        int part2Res = 0;

        // North, east, south, west: turning right moves one place forward in this list
        int[][] directions = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

        int x = 0, y = 0, facing = 0;
        Set<Point> visited = new HashSet<>();
        visited.add(new Point(0, 0));
        for (String instruction : fileContent.split(", ")) {
            char turn = instruction.charAt(0);
            int blocks = Integer.parseInt(instruction.substring(1));
            facing = (facing + (turn == 'R' ? 1 : 3)) % 4;
            // Walk block by block: part 2 also counts the corners we only pass through
            for (int i = 0; i < blocks; i++) {
                x += directions[facing][0];
                y += directions[facing][1];
                if (!visited.add(new Point(x, y)) && part2Res == 0) {
                    part2Res = Math.abs(x) + Math.abs(y);
                }
            }
        }

        int part1Res = Math.abs(x) + Math.abs(y);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
