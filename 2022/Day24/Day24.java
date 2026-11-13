import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Position(int row, int column) {}

    static List<String> valley;

    // The blizzards never change, so look back in the map instead of moving them
    static boolean isFree(int row, int column, int time) {
        int rows = valley.size(), columns = valley.get(0).length();
        if (row < 0 || row >= rows || valley.get(row).charAt(column) == '#') return false;
        if (row == 0 || row == rows - 1) return true;  // the blizzards never reach the entrance and the exit

        int height = rows - 2, width = columns - 2;
        int r = row - 1, c = column - 1;
        if (valley.get(row).charAt(1 + Math.floorMod(c - time, width)) == '>') return false;
        if (valley.get(row).charAt(1 + (c + time) % width) == '<') return false;
        if (valley.get(1 + Math.floorMod(r - time, height)).charAt(column) == 'v') return false;
        if (valley.get(1 + (r + time) % height).charAt(column) == '^') return false;
        return true;
    }

    // Breadth first search, minute by minute. Returns the minute of arrival.
    static int travel(Position from, Position to, int time) {
        int[][] moves = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        Set<Position> positions = new HashSet<>(List.of(from));
        while (true) {
            time += 1;
            Set<Position> nextPositions = new HashSet<>();
            for (Position position : positions) {
                for (int[] move : moves) {
                    int row = position.row() + move[0], column = position.column() + move[1];
                    if (isFree(row, column, time)) nextPositions.add(new Position(row, column));
                }
            }
            if (nextPositions.contains(to)) return time;
            positions = nextPositions;
        }
    }

    public static void main(String[] args) throws Exception {
        valley = readLines(args[0]);

        int last = valley.size() - 1;
        Position start = new Position(0, valley.get(0).indexOf('.'));
        Position goal = new Position(last, valley.get(last).indexOf('.'));

        int part1Res = travel(start, goal, 0);
        int back = travel(goal, start, part1Res);
        int part2Res = travel(start, goal, back);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
