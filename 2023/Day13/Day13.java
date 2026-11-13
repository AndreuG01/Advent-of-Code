import java.nio.file.*;
import java.util.*;

public class Day13 {
    static char[][] transpose(char[][] pattern) {
        char[][] transposedPattern = new char[pattern[0].length][pattern.length];
        for (int i = 0; i < pattern.length; i++) {
            for (int j = 0; j < pattern[0].length; j++) transposedPattern[j][i] = pattern[i][j];
        }
        return transposedPattern;
    }

    static boolean verticalReflection(char[][] pattern, int col) {
        int numCols = pattern[0].length;
        for (char[] row : pattern) {
            for (int j = 0; j < numCols; j++) {
                int symCol = col * 2 + 1 - j;
                if (0 <= symCol && symCol < numCols && row[j] != row[symCol]) return false;
            }
        }
        return true;
    }

    // {vertical, horizontal} reflection lines, -1 when there is none
    static int[] processPattern(char[][] pattern, int[] avoid) {
        int[] res = {-1, -1};
        for (int col = 0; col + 1 < pattern[0].length; col++) {
            if (col != avoid[0] && verticalReflection(pattern, col)) {
                res[0] = col;
                break;
            }
        }

        char[][] transposedPattern = transpose(pattern);
        for (int row = 0; row + 1 < pattern.length; row++) {
            if (row != avoid[1] && verticalReflection(transposedPattern, row)) {
                res[1] = row;
                break;
            }
        }
        return res;
    }

    static long computeScore(int[] pat) {
        return pat[0] != -1 ? pat[0] + 1 : (pat[1] + 1) * 100;
    }

    static long processPattern2(char[][] pattern) {
        int[] pat = processPattern(pattern, new int[]{-1, -1});

        for (int i = 0; i < pattern.length; i++) {
            for (int j = 0; j < pattern[0].length; j++) {
                char original = pattern[i][j];
                pattern[i][j] = original == '.' ? '#' : '.';
                int[] pat2 = processPattern(pattern, pat);
                pattern[i][j] = original;

                if (pat2[0] != -1 || pat2[1] != -1) return computeScore(pat2);
            }
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = Files.readString(Path.of(args[0])).strip();

        long part1Res = 0;
        long part2Res = 0;

        for (String block : fileContent.split("\n\n")) {
            String[] lines = block.split("\n");
            char[][] pattern = new char[lines.length][];
            for (int i = 0; i < lines.length; i++) pattern[i] = lines[i].toCharArray();

            part1Res += computeScore(processPattern(pattern, new int[]{-1, -1}));
            part2Res += processPattern2(pattern);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
