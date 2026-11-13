import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Cell(int x, int y, int level) {}

    static final int[][] MOVES = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    static List<Cell> flatNeighbours(Cell bug) {
        List<Cell> cells = new ArrayList<>();
        for (int[] move : MOVES) {
            int nx = bug.x + move[0], ny = bug.y + move[1];
            if (0 <= nx && nx < 5 && 0 <= ny && ny < 5) cells.add(new Cell(nx, ny, bug.level));
        }
        return cells;
    }

    static List<Cell> recursiveNeighbours(Cell bug) {
        List<Cell> cells = new ArrayList<>();
        for (int[] move : MOVES) {
            int dx = move[0], dy = move[1];
            int nx = bug.x + dx, ny = bug.y + dy;
            if (nx < 0 || nx > 4 || ny < 0 || ny > 4) {
                // Out of this grid: the tile next to the centre, one level up
                cells.add(new Cell(2 + dx, 2 + dy, bug.level - 1));
            } else if (nx == 2 && ny == 2) {
                // Into the centre: the whole facing edge, one level down
                for (int i = 0; i < 5; i++) {
                    if (dx != 0) cells.add(new Cell(dx == 1 ? 0 : 4, i, bug.level + 1));
                    else cells.add(new Cell(i, dy == 1 ? 0 : 4, bug.level + 1));
                }
            } else {
                cells.add(new Cell(nx, ny, bug.level));
            }
        }
        return cells;
    }

    static Set<Cell> step(Set<Cell> bugs, java.util.function.Function<Cell, List<Cell>> neighbours) {
        Map<Cell, Integer> counts = new HashMap<>();
        for (Cell bug : bugs) {
            for (Cell cell : neighbours.apply(bug)) counts.merge(cell, 1, Integer::sum);
        }
        Set<Cell> newBugs = new HashSet<>();
        for (Map.Entry<Cell, Integer> entry : counts.entrySet()) {
            int count = entry.getValue();
            if (count == 1 || (count == 2 && !bugs.contains(entry.getKey()))) newBugs.add(entry.getKey());
        }
        return newBugs;
    }

    static long biodiversity(Set<Cell> bugs) {
        long total = 0;
        for (Cell bug : bugs) total += 1L << (bug.y * 5 + bug.x);
        return total;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);
        Set<Cell> bugs = new HashSet<>();
        for (int y = 0; y < fileContent.size(); y++) {
            for (int x = 0; x < fileContent.get(y).length(); x++) {
                if (fileContent.get(y).charAt(x) == '#') bugs.add(new Cell(x, y, 0));
            }
        }

        Set<Long> seen = new HashSet<>();
        Set<Cell> state = bugs;
        while (!seen.contains(biodiversity(state))) {
            seen.add(biodiversity(state));
            state = step(state, Day24::flatNeighbours);
        }
        long part1Res = biodiversity(state);

        state = new HashSet<>(bugs);
        state.removeIf(bug -> bug.x == 2 && bug.y == 2);
        for (int i = 0; i < 200; i++) state = step(state, Day24::recursiveNeighbours);
        int part2Res = state.size();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
