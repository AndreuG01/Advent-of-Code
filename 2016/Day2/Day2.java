import java.nio.file.*;
import java.util.*;

public class Day2 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean isKey(String[] keypad, int row, int col) {
        return row >= 0 && row < keypad.length && col >= 0 && col < keypad[row].length() && keypad[row].charAt(col) != ' ';
    }

    static String bathroomCode(String[] keypad, List<String> fileContent) {
        // Both keypads start on the 5
        int row = 0, col = 0;
        for (int i = 0; i < keypad.length; i++) {
            if (keypad[i].contains("5")) {
                row = i;
                col = keypad[i].indexOf('5');
            }
        }

        StringBuilder code = new StringBuilder();
        for (String line : fileContent) {
            for (char move : line.toCharArray()) {
                int newRow = row + (move == 'D' ? 1 : 0) - (move == 'U' ? 1 : 0);
                int newCol = col + (move == 'R' ? 1 : 0) - (move == 'L' ? 1 : 0);
                if (isKey(keypad, newRow, newCol)) {  // moves off the keypad are ignored
                    row = newRow;
                    col = newCol;
                }
            }
            code.append(keypad[row].charAt(col));
        }
        return code.toString();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        String[] squareKeypad = {"123", "456", "789"};
        String[] diamondKeypad = {"  1  ", " 234 ", "56789", " ABC ", "  D  "};

        System.out.println("Part 1 res: " + bathroomCode(squareKeypad, fileContent));
        System.out.println("Part 2 res: " + bathroomCode(diamondKeypad, fileContent));
    }
}
