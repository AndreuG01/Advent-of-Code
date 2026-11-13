import java.nio.file.*;
import java.util.*;

public class Day20 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int[][] distance;  // -1 for walls
    static List<int[]> track = new ArrayList<>();  // In the order of the race

    // How many cheats of at most maxCheat moves save at least 100 picoseconds
    static int cheatSavings(int maxCheat) {
        int rows = distance.length, cols = distance[0].length;
        int res = 0;
        // A cheat goes in a straight line through walls from one track tile to
        // another one at most maxCheat moves away (Manhattan distance). It saves
        // the part of the track it skips minus the moves the cheat itself takes.
        for (int[] tile : track) {
            int x = tile[0], y = tile[1];
            for (int dx = -maxCheat; dx <= maxCheat; dx++) {
                int rest = maxCheat - Math.abs(dx);
                for (int dy = -rest; dy <= rest; dy++) {
                    int tx = x + dx, ty = y + dy;
                    if (tx < 0 || tx >= rows || ty < 0 || ty >= cols || distance[tx][ty] < 0) continue;
                    if (distance[tx][ty] - distance[x][y] - Math.abs(dx) - Math.abs(dy) >= 100) res++;
                }
            }
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int rows = fileContent.size(), cols = fileContent.get(0).length();
        int x = 0, y = 0, endX = 0, endY = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                char tile = fileContent.get(i).charAt(j);
                if (tile == 'S') {
                    x = i;
                    y = j;
                } else if (tile == 'E') {
                    endX = i;
                    endY = j;
                }
            }
        }

        // There is a single path from S to E, so walk it and store how many
        // picoseconds it takes to reach every tile of the track
        distance = new int[rows][cols];
        for (int[] row : distance) Arrays.fill(row, -1);
        distance[x][y] = 0;
        track.add(new int[] {x, y});
        int[][] offsets = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (x != endX || y != endY) {
            for (int[] offset : offsets) {
                int nx = x + offset[0], ny = y + offset[1];
                if (fileContent.get(nx).charAt(ny) != '#' && distance[nx][ny] < 0) {
                    distance[nx][ny] = track.size();
                    track.add(new int[] {nx, ny});
                    x = nx;
                    y = ny;
                    break;
                }
            }
        }

        System.out.println("Part 1 res: " + cheatSavings(2));
        // Part 2: cheats can now last up to 20 picoseconds
        System.out.println("Part 2 res: " + cheatSavings(20));
    }
}
