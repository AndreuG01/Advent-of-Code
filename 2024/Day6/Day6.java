import java.nio.file.*;
import java.util.*;

public class Day6 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int[][] directions = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    static List<String> fileContent;
    static int boundsX, boundsY, startX, startY;

    static int cell(int x, int y) {
        return y * (boundsX + 1) + x;
    }

    static boolean getsStuck(int extra) {
        int x = startX, y = startY, dirIdx = 0;
        // Remembering the state only when the guard turns is enough to spot a loop
        Set<Integer> turns = new HashSet<>();
        while (true) {
            int nx = x + directions[dirIdx][0], ny = y + directions[dirIdx][1];
            if (nx < 0 || nx > boundsX || ny < 0 || ny > boundsY) return false;
            if (fileContent.get(ny).charAt(nx) == '#' || cell(nx, ny) == extra) {
                if (!turns.add(cell(x, y) * 4 + dirIdx)) return true;
                dirIdx = (dirIdx + 1) % 4;
            } else {
                x = nx;
                y = ny;
            }
        }
    }

    public static void main(String[] args) throws Exception {
        fileContent = readLines(args[0]);
        boundsY = fileContent.size() - 1;
        boundsX = fileContent.get(0).length() - 1;

        for (int i = 0; i <= boundsY; i++) {
            int found = fileContent.get(i).indexOf('^');
            if (found >= 0) {
                startY = i;
                startX = found;
            }
        }

        Set<Integer> visited = new HashSet<>(List.of(cell(startX, startY)));
        int x = startX, y = startY, dirIdx = 0;
        while (true) {
            int nx = x + directions[dirIdx][0], ny = y + directions[dirIdx][1];
            if (nx < 0 || nx > boundsX || ny < 0 || ny > boundsY) break;
            if (fileContent.get(ny).charAt(nx) == '#') {
                dirIdx = (dirIdx + 1) % 4;
            } else {
                x = nx;
                y = ny;
                visited.add(cell(x, y));
            }
        }
        System.out.println("Part 1 res: " + visited.size());

        // Part 2: an extra obstruction only changes the route if the guard would
        // walk into it, so the only candidates are the cells of the original route.
        int part2Res = 0;
        for (int candidate : visited) {
            if (candidate != cell(startX, startY) && getsStuck(candidate)) part2Res++;
        }
        System.out.println("Part 2 res: " + part2Res);
    }
}
