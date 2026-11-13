import java.nio.file.*;
import java.util.*;

public class Day15 {
    static int getHash(String input) {
        int res = 0;
        for (char character : input.toCharArray()) {
            res += character;
            res *= 17;
            res %= 256;
        }
        return res;
    }

    static long part1(String[] input) {
        long res = 0;
        for (String string : input) res += getHash(string);
        return res;
    }

    static long part2(String[] input) {
        // A LinkedHashMap keeps the lenses in order, and replacing one keeps its place
        List<LinkedHashMap<String, Integer>> boxes = new ArrayList<>();
        for (int i = 0; i < 256; i++) boxes.add(new LinkedHashMap<>());

        for (String string : input) {
            if (string.contains("=")) {
                String[] newStr = string.split("=");
                boxes.get(getHash(newStr[0])).put(newStr[0], Integer.parseInt(newStr[1]));
            } else {
                String boxStr = string.split("-")[0];
                boxes.get(getHash(boxStr)).remove(boxStr);
            }
        }

        long res = 0;
        for (int key = 0; key < boxes.size(); key++) {
            int pos = 1;
            for (int focalLength : boxes.get(key).values()) {
                res += (long) (key + 1) * pos * focalLength;
                pos++;
            }
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        String[] strings = Files.readString(Path.of(args[0])).strip().split(",");

        System.out.println("Part 1 res: " + part1(strings));
        System.out.println("Part 2 res: " + part2(strings));
    }
}
