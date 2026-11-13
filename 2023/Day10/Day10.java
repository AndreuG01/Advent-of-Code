import java.nio.file.*;
import java.util.*;

public class Day10 {
    record Pos(int row, int col) {}

    // The (row, column) movements of each pipe
    static final Map<Character, List<Pos>> PIPES = Map.of(
        '|', List.of(new Pos(-1, 0), new Pos(1, 0)),
        '-', List.of(new Pos(0, -1), new Pos(0, 1)),
        'L', List.of(new Pos(-1, 0), new Pos(0, 1)),
        'J', List.of(new Pos(-1, 0), new Pos(0, -1)),
        '7', List.of(new Pos(1, 0), new Pos(0, -1)),
        'F', List.of(new Pos(1, 0), new Pos(0, 1))
    );

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        int numRows = fileContent.size();
        int numCols = fileContent.get(0).length();

        Pos start = null;
        for (int i = 0; i < numRows; i++) {
            int col = fileContent.get(i).indexOf('S');
            if (col != -1) start = new Pos(i, col);
        }

        // A neighbour is part of the loop if one of its ends points back to S
        Pos direction = null;
        for (Pos candidate : List.of(new Pos(-1, 0), new Pos(1, 0), new Pos(0, -1), new Pos(0, 1))) {
            int row = start.row + candidate.row;
            int col = start.col + candidate.col;
            if (row < 0 || row >= numRows || col < 0 || col >= numCols) continue;
            List<Pos> ends = PIPES.getOrDefault(fileContent.get(row).charAt(col), List.of());
            if (ends.contains(new Pos(-candidate.row, -candidate.col))) {
                direction = candidate;
                break;
            }
        }

        // Walk the loop until we are back at S
        List<Pos> loop = new ArrayList<>(List.of(start));
        Pos pos = new Pos(start.row + direction.row, start.col + direction.col);
        while (!pos.equals(start)) {
            loop.add(pos);
            List<Pos> ends = PIPES.get(fileContent.get(pos.row).charAt(pos.col));
            // Leave through the end we did not come from
            Pos cameFrom = new Pos(-direction.row, -direction.col);
            direction = ends.get(0).equals(cameFrom) ? ends.get(1) : ends.get(0);
            pos = new Pos(pos.row + direction.row, pos.col + direction.col);
        }

        long part1Res = loop.size() / 2;

        // Shoelace formula for the area of the loop, and Pick's theorem to go from the
        // area to the number of tiles inside it
        long area = 0;
        for (int i = 0; i < loop.size(); i++) {
            Pos a = loop.get(i);
            Pos b = loop.get((i + 1) % loop.size());
            area += (long) a.row * b.col - (long) b.row * a.col;
        }
        long part2Res = Math.abs(area) / 2 - loop.size() / 2 + 1;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
