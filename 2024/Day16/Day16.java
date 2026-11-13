import java.nio.file.*;
import java.util.*;

public class Day16 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final int INF = Integer.MAX_VALUE;
    static int[][] directions = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    static List<String> fileContent;
    static int numRows, numCols;

    static int stateId(int x, int y, int direction) {
        return (x * numCols + y) * 4 + direction;
    }

    // Cheapest cost of every (tile, facing) state from the sources. When searching
    // backwards from E, moves go against the facing direction.
    static int[] stateCosts(List<Integer> sources, boolean backwards) {
        int[] costs = new int[numRows * numCols * 4];
        Arrays.fill(costs, INF);
        // {score, state}
        PriorityQueue<int[]> queue = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        for (int source : sources) queue.add(new int[] {0, source});
        while (!queue.isEmpty()) {
            int[] current = queue.poll();
            int score = current[0], state = current[1];
            if (costs[state] != INF) continue;
            costs[state] = score;

            int direction = state % 4;
            int x = state / 4 / numCols, y = state / 4 % numCols;

            // Moving one step, or turning 90 degrees on the spot
            int step = backwards ? -1 : 1;
            int nx = x + step * directions[direction][0], ny = y + step * directions[direction][1];
            if (fileContent.get(nx).charAt(ny) != '#') queue.add(new int[] {score + 1, stateId(nx, ny, direction)});
            queue.add(new int[] {score + 1000, stateId(x, y, (direction + 1) % 4)});
            queue.add(new int[] {score + 1000, stateId(x, y, (direction + 3) % 4)});
        }
        return costs;
    }

    public static void main(String[] args) throws Exception {
        fileContent = readLines(args[0]);
        numRows = fileContent.size();
        numCols = fileContent.get(0).length();

        int startX = 0, startY = 0, endX = 0, endY = 0;
        for (int x = 0; x < numRows; x++) {
            for (int y = 0; y < numCols; y++) {
                char tile = fileContent.get(x).charAt(y);
                if (tile == 'E') {
                    endX = x;
                    endY = y;
                } else if (tile == 'S') {
                    startX = x;
                    startY = y;
                }
            }
        }

        int[] fromStart = stateCosts(List.of(stateId(startX, startY, 0)), false);
        List<Integer> ends = new ArrayList<>();
        for (int direction = 0; direction < 4; direction++) ends.add(stateId(endX, endY, direction));
        int[] fromEnd = stateCosts(ends, true);

        int bestScore = INF;
        for (int end : ends) bestScore = Math.min(bestScore, fromStart[end]);
        System.out.println("Part 1 res: " + bestScore);

        // A state is on a best path when the cheapest way from S to it plus the
        // cheapest way from it to E adds up to the best score
        int part2Res = 0;
        for (int x = 0; x < numRows; x++) {
            for (int y = 0; y < numCols; y++) {
                boolean onBestPath = false;
                for (int direction = 0; direction < 4; direction++) {
                    int id = stateId(x, y, direction);
                    if (fromStart[id] != INF && fromEnd[id] != INF && fromStart[id] + fromEnd[id] == bestScore) onBestPath = true;
                }
                if (onBestPath) part2Res++;
            }
        }
        System.out.println("Part 2 res: " + part2Res);
    }
}
