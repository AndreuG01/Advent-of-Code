import java.nio.file.*;
import java.util.*;

public class Day9 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Moves tail one step towards head, if they are no longer touching
    static void follow(int[] head, int[] tail) {
        int dx = head[0] - tail[0];
        int dy = head[1] - tail[1];
        if (Math.abs(dx) > 1 || Math.abs(dy) > 1) {
            tail[0] += Integer.signum(dx);
            tail[1] += Integer.signum(dy);
        }
    }

    static int simulate(List<String> moves, int numKnots) {
        int[][] positions = new int[numKnots][2];
        Set<String> tailPos = new HashSet<>();
        tailPos.add(Arrays.toString(positions[numKnots - 1]));

        for (String move : moves) {
            String[] parts = move.split(" ");
            int steps = Integer.parseInt(parts[1]);
            for (int i = 0; i < steps; i++) {
                switch (parts[0]) {
                    case "U": positions[0][1] += 1; break;
                    case "D": positions[0][1] -= 1; break;
                    case "R": positions[0][0] += 1; break;
                    default: positions[0][0] -= 1; break;
                }
                for (int j = 1; j < numKnots; j++) follow(positions[j - 1], positions[j]);
                tailPos.add(Arrays.toString(positions[numKnots - 1]));
            }
        }
        return tailPos.size();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = simulate(fileContent, 2);
        int part2Res = simulate(fileContent, 10);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
