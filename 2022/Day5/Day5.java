import java.nio.file.*;
import java.util.*;

public class Day5 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static String tops(List<List<Character>> stacks) {
        String res = "";
        for (List<Character> stack : stacks) {
            if (!stack.isEmpty()) res += stack.get(0);
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).lines().toList();

        // Not using a stack since the input comes in reverse order: position 0 is the top
        List<List<Character>> stacksPart1 = new ArrayList<>();
        List<List<Character>> stacksPart2 = new ArrayList<>();
        for (int i = 0; i < 10; i++) {
            stacksPart1.add(new ArrayList<>());
            stacksPart2.add(new ArrayList<>());
        }
        boolean fillDone = false;

        for (String line : fileContent) {
            if (line.startsWith("move")) {
                String[] words = line.split(" ");
                int how = Integer.parseInt(words[1]);
                int from = Integer.parseInt(words[3]) - 1;
                int to = Integer.parseInt(words[5]) - 1;

                for (int i = 0; i < how; i++) {
                    stacksPart1.get(to).add(0, stacksPart1.get(from).remove(0));
                }
                List<Character> moved = stacksPart2.get(from).subList(0, how);
                stacksPart2.get(to).addAll(0, moved);
                moved.clear();
            } else {
                for (int i = 0; i < line.length(); i++) {
                    char c = line.charAt(i);
                    if (c == '1') fillDone = true;
                    if (!fillDone && c != ' ' && c != '[' && c != ']') {
                        stacksPart1.get((i + 1) / 4).add(c);
                        stacksPart2.get((i + 1) / 4).add(c);
                    }
                }
            }
        }

        String part1Res = tops(stacksPart1);
        String part2Res = tops(stacksPart2);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
