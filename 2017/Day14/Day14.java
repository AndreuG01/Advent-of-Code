import java.nio.file.*;
import java.util.*;

public class Day14 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // The 16 dense numbers of a knot hash
    static int[] knotHash(String text) {
        List<Integer> lengths = new ArrayList<>();
        for (char c : text.toCharArray()) lengths.add((int) c);
        lengths.addAll(List.of(17, 31, 73, 47, 23));

        int[] marks = new int[256];
        for (int i = 0; i < 256; i++) marks[i] = i;
        int position = 0, skip = 0;
        for (int round = 0; round < 64; round++) {
            for (int length : lengths) {
                for (int i = 0; i < length / 2; i++) {
                    int a = (position + i) % 256;
                    int b = (position + length - 1 - i) % 256;
                    int mark = marks[a];
                    marks[a] = marks[b];
                    marks[b] = mark;
                }
                position = (position + length + skip) % 256;
                skip++;
            }
        }

        int[] denseHash = new int[16];
        for (int i = 0; i < 256; i++) denseHash[i / 16] ^= marks[i];
        return denseHash;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        boolean[][] rows = new boolean[128][128];
        int part1Res = 0;
        int part2Res = 0;

        for (int row = 0; row < 128; row++) {
            int[] denseHash = knotHash(fileContent + "-" + row);
            for (int col = 0; col < 128; col++) {
                rows[row][col] = (denseHash[col / 8] >> (7 - col % 8) & 1) == 1;
                if (rows[row][col]) part1Res++;
            }
        }

        // Every used square that is still unseen starts a new region
        boolean[][] seen = new boolean[128][128];
        int[][] directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (int row = 0; row < 128; row++) {
            for (int col = 0; col < 128; col++) {
                if (!rows[row][col] || seen[row][col]) continue;
                part2Res++;
                seen[row][col] = true;
                Deque<int[]> pending = new ArrayDeque<>();
                pending.push(new int[] {row, col});
                while (!pending.isEmpty()) {
                    int[] square = pending.pop();
                    for (int[] direction : directions) {
                        int nextR = square[0] + direction[0];
                        int nextC = square[1] + direction[1];
                        if (nextR < 0 || nextR >= 128 || nextC < 0 || nextC >= 128) continue;
                        if (rows[nextR][nextC] && !seen[nextR][nextC]) {
                            seen[nextR][nextC] = true;
                            pending.push(new int[] {nextR, nextC});
                        }
                    }
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
