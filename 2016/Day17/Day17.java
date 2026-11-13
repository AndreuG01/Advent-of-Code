import java.nio.file.*;
import java.security.MessageDigest;
import java.util.*;

public class Day17 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record State(int x, int y, String path) {}

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        String part1Res = "";
        int part2Res = 0;

        String names = "UDLR";
        int[][] moves = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        MessageDigest md5 = MessageDigest.getInstance("MD5");

        // Breadth first: the first path to arrive is the shortest one, and every path
        // has to be followed to its end to find the longest
        Deque<State> queue = new ArrayDeque<>();
        queue.add(new State(0, 0, ""));
        while (!queue.isEmpty()) {
            State state = queue.poll();
            if (state.x() == 3 && state.y() == 3) {
                if (part1Res.isEmpty()) part1Res = state.path();
                part2Res = state.path().length();  // paths come out from shorter to longer
                continue;  // the path ends as soon as it reaches the vault
            }

            byte[] digest = md5.digest((fileContent + state.path()).getBytes());
            for (int i = 0; i < 4; i++) {
                // The first four hex digits are the doors, two in each byte
                int door = i % 2 == 0 ? (digest[i / 2] & 0xff) >> 4 : digest[i / 2] & 15;
                int newX = state.x() + moves[i][0], newY = state.y() + moves[i][1];
                if (newX >= 0 && newX < 4 && newY >= 0 && newY < 4 && door > 10) {
                    queue.add(new State(newX, newY, state.path() + names.charAt(i)));
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
