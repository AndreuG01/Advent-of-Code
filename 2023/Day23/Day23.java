import java.nio.file.*;
import java.util.*;

public class Day23 {
    record Pos(int row, int col) {}
    record Edge(int next, int length) {}

    static final int[][] ALL_DIRECTIONS = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    static List<String> fileContent;
    static int numRows;
    static int numCols;
    static Pos start;
    static Pos end;

    static List<Pos> neighbours(Pos pos, boolean useSlopes) {
        char tile = fileContent.get(pos.row).charAt(pos.col);
        int[][] directions = ALL_DIRECTIONS;
        if (useSlopes) {
            if (tile == '^') directions = new int[][]{{-1, 0}};
            if (tile == 'v') directions = new int[][]{{1, 0}};
            if (tile == '<') directions = new int[][]{{0, -1}};
            if (tile == '>') directions = new int[][]{{0, 1}};
        }

        List<Pos> res = new ArrayList<>();
        for (int[] direction : directions) {
            int newRow = pos.row + direction[0];
            int newCol = pos.col + direction[1];
            if (0 <= newRow && newRow < numRows && 0 <= newCol && newCol < numCols
                    && fileContent.get(newRow).charAt(newCol) != '#') {
                res.add(new Pos(newRow, newCol));
            }
        }
        return res;
    }

    // The map is made of long corridors: keep only the junctions and the length of the
    // corridors between them. The start is junction 0 and the end is junction 1
    static List<List<Edge>> buildGraph(boolean useSlopes) {
        List<Pos> junctions = new ArrayList<>(List.of(start, end));
        for (int row = 0; row < numRows; row++) {
            for (int col = 0; col < numCols; col++) {
                Pos pos = new Pos(row, col);
                if (fileContent.get(row).charAt(col) != '#' && neighbours(pos, false).size() > 2) junctions.add(pos);
            }
        }

        Map<Pos, Integer> ids = new HashMap<>();
        for (int i = 0; i < junctions.size(); i++) ids.put(junctions.get(i), i);

        List<List<Edge>> graph = new ArrayList<>();
        for (Pos junction : junctions) {
            List<Edge> edges = new ArrayList<>();
            for (Pos first : neighbours(junction, useSlopes)) {
                Pos previous = junction;
                Pos pos = first;
                int length = 1;
                boolean blocked = false;
                while (!ids.containsKey(pos)) {
                    List<Pos> options = new ArrayList<>(neighbours(pos, useSlopes));
                    options.remove(previous);
                    if (options.isEmpty()) {
                        blocked = true;  // A slope going against us
                        break;
                    }
                    previous = pos;
                    pos = options.get(0);
                    length++;
                }
                if (!blocked) edges.add(new Edge(ids.get(pos), length));
            }
            graph.add(edges);
        }
        return graph;
    }

    // -1 when the end cannot be reached from here
    static int search(List<List<Edge>> graph, int pos, boolean[] visited) {
        if (pos == 1) return 0;
        int best = -1;
        visited[pos] = true;
        for (Edge edge : graph.get(pos)) {
            if (!visited[edge.next]) {
                int res = search(graph, edge.next, visited);
                if (res != -1 && res + edge.length > best) best = res + edge.length;
            }
        }
        visited[pos] = false;
        return best;
    }

    static int longestHike(List<List<Edge>> graph) {
        return search(graph, 0, new boolean[graph.size()]);
    }

    public static void main(String[] args) throws Exception {
        fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        numRows = fileContent.size();
        numCols = fileContent.get(0).length();

        start = new Pos(0, fileContent.get(0).indexOf('.'));
        end = new Pos(numRows - 1, fileContent.get(numRows - 1).indexOf('.'));

        System.out.println("Part 1 res: " + longestHike(buildGraph(true)));
        System.out.println("Part 2 res: " + longestHike(buildGraph(false)));
    }
}
