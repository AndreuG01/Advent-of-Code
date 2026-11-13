import java.nio.file.*;
import java.util.*;

public class Day16 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static void swap(char[] programs, int a, int b) {
        char program = programs[a];
        programs[a] = programs[b];
        programs[b] = program;
    }

    static String dance(String[] moves, String start) {
        char[] programs = start.toCharArray();
        for (String move : moves) {
            if (move.charAt(0) == 's') {
                int spin = Integer.parseInt(move.substring(1));
                String text = new String(programs);
                int split = text.length() - spin;
                programs = (text.substring(split) + text.substring(0, split)).toCharArray();
            } else if (move.charAt(0) == 'x') {
                String[] positions = move.substring(1).split("/");
                swap(programs, Integer.parseInt(positions[0]), Integer.parseInt(positions[1]));
            } else {
                String text = new String(programs);
                swap(programs, text.indexOf(move.charAt(1)), text.indexOf(move.charAt(3)));
            }
        }
        return new String(programs);
    }

    public static void main(String[] args) throws Exception {
        String[] moves = readText(args[0]).split(",");

        // The example dances with five programs instead of sixteen
        int size = args[0].contains("example") ? 5 : 16;
        String start = "abcdefghijklmnop".substring(0, size);

        String part1Res = dance(moves, start);

        // The dance repeats after a few rounds, so a billion dances need only the remainder
        List<String> orders = new ArrayList<>();
        String programs = start;
        while (!orders.contains(programs)) {
            orders.add(programs);
            programs = dance(moves, programs);
        }
        String part2Res = orders.get(1000000000 % orders.size());

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
