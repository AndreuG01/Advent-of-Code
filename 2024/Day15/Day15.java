import java.nio.file.*;
import java.util.*;

public class Day15 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final int WALL = -2, EMPTY = -1;

    // Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
    static long simulate(List<String> grid, String movements, int width) {
        // cells[x][y] is a wall, empty, or the index of the box on it
        int[][] cells = new int[grid.size()][grid.get(0).length() * width];
        for (int[] row : cells) Arrays.fill(row, EMPTY);
        List<int[][]> boxes = new ArrayList<>();
        int currX = 0, currY = 0;
        for (int x = 0; x < grid.size(); x++) {
            for (int y = 0; y < grid.get(x).length(); y++) {
                char tile = grid.get(x).charAt(y);
                if (tile == '@') {
                    currX = x;
                    currY = y * width;
                } else if (tile == '#') {
                    for (int i = 0; i < width; i++) cells[x][y * width + i] = WALL;
                } else if (tile == 'O') {
                    int[][] positions = new int[width][];
                    for (int i = 0; i < width; i++) {
                        positions[i] = new int[] {x, y * width + i};
                        cells[x][y * width + i] = boxes.size();
                    }
                    boxes.add(positions);
                }
            }
        }

        Map<Character, int[]> offsets = Map.of('<', new int[] {0, -1}, '^', new int[] {-1, 0}, '>', new int[] {0, 1}, 'v', new int[] {1, 0});
        for (char direction : movements.toCharArray()) {
            int dx = offsets.get(direction)[0], dy = offsets.get(direction)[1];
            int newX = currX + dx, newY = currY + dy;
            if (cells[newX][newY] == WALL) continue;

            // Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
            boolean canMove = true;
            List<Integer> updateBoxes = new ArrayList<>();
            if (cells[newX][newY] != EMPTY) updateBoxes.add(cells[newX][newY]);
            for (int i = 0; i < updateBoxes.size() && canMove; i++) {
                for (int[] position : boxes.get(updateBoxes.get(i))) {
                    int touching = cells[position[0] + dx][position[1] + dy];
                    if (touching == WALL) {
                        canMove = false;
                    } else if (touching != EMPTY && !updateBoxes.contains(touching)) {
                        updateBoxes.add(touching);
                    }
                }
            }
            if (!canMove) continue;

            for (int idx : updateBoxes) {
                for (int[] position : boxes.get(idx)) cells[position[0]][position[1]] = EMPTY;
            }
            for (int idx : updateBoxes) {
                for (int[] position : boxes.get(idx)) {
                    position[0] += dx;
                    position[1] += dy;
                    cells[position[0]][position[1]] = idx;
                }
            }
            currX = newX;
            currY = newY;
        }

        long res = 0;
        for (int[][] box : boxes) res += box[0][0] * 100 + box[0][1];
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        List<String> grid = new ArrayList<>();
        StringBuilder movements = new StringBuilder();
        boolean readingGrid = true;
        for (String line : fileContent) {
            if (line.isEmpty()) readingGrid = false;
            else if (readingGrid) grid.add(line);
            else movements.append(line);
        }

        System.out.println("Part 1 res: " + simulate(grid, movements.toString(), 1));
        System.out.println("Part 2 res: " + simulate(grid, movements.toString(), 2));
    }
}
