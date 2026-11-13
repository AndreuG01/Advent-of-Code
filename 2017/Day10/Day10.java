import java.nio.file.*;
import java.util.*;

public class Day10 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int position = 0;
    static int skip = 0;

    static void knotRound(int[] marks, List<Integer> lengths) {
        int size = marks.length;
        for (int length : lengths) {
            for (int i = 0; i < length / 2; i++) {
                int a = (position + i) % size;
                int b = (position + length - 1 - i) % size;
                int mark = marks[a];
                marks[a] = marks[b];
                marks[b] = mark;
            }
            position = (position + length + skip) % size;
            skip++;
        }
    }

    static String knotHash(String text) {
        List<Integer> lengths = new ArrayList<>();
        for (char c : text.toCharArray()) lengths.add((int) c);
        lengths.addAll(List.of(17, 31, 73, 47, 23));

        int[] marks = new int[256];
        for (int i = 0; i < 256; i++) marks[i] = i;
        position = 0;
        skip = 0;
        for (int i = 0; i < 64; i++) knotRound(marks, lengths);

        StringBuilder hashText = new StringBuilder();
        for (int block = 0; block < 256; block += 16) {
            int dense = 0;
            for (int i = 0; i < 16; i++) dense ^= marks[block + i];
            hashText.append(String.format("%02x", dense));
        }
        return hashText.toString();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        // The example uses a list of 5 marks instead of 256
        int size = args[0].contains("example") ? 5 : 256;

        int[] marks = new int[size];
        for (int i = 0; i < size; i++) marks[i] = i;
        List<Integer> lengths = new ArrayList<>();
        for (String value : fileContent.split(",")) lengths.add(Integer.parseInt(value));
        knotRound(marks, lengths);

        int part1Res = marks[0] * marks[1];
        String part2Res = knotHash(fileContent);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
