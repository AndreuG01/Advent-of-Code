import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final Map<String, Character> FONT = new HashMap<>();
    static {
        String[] shapes = {
            ".##.#..##..######..##..#", "###.#..####.#..##..####.", ".##.#..##...#...#..#.##.",
            "#####...###.#...#...####", "#####...###.#...#...#...", ".##.#..##...#.###..#.###",
            "#..##..######..##..##..#", ".###..#...#...#...#..###", "..##...#...#...##..#.##.",
            "#..##.#.##..#.#.#.#.#..#", "#...#...#...#...#...####", ".##.#..##..##..##..#.##.",
            "###.#..##..####.#...#...", "###.#..##..####.#.#.#..#", ".####...#....##....####.",
            "#..##..##..##..##..#.##.", "#...#....#.#..#...#...#.", "####...#..#..#..#...####",
        };
        String letters = "ABCEFGHIJKLOPRSUYZ";
        for (int i = 0; i < shapes.length; i++) FONT.put(shapes[i], letters.charAt(i));
    }

    static String readLetters(List<String> image) {
        // Letters are 4 wide and 6 tall, with 1 empty column between them
        StringBuilder letters = new StringBuilder();
        for (int start = 0; start < image.get(0).length(); start += 5) {
            StringBuilder shape = new StringBuilder();
            for (String row : image) {
                for (int column = start; column < start + 4; column++) {
                    shape.append(column < row.length() ? row.charAt(column) : '.');
                }
            }
            if (shape.indexOf("#") >= 0) letters.append(FONT.getOrDefault(shape.toString(), '?'));
        }
        return letters.toString();
    }

    static long count(String layer, char digit) {
        return layer.chars().filter(value -> value == digit).count();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        // The example image is 2x2, the real one 25x6
        int width = fileContent.length() >= 150 ? 25 : 2;
        int height = fileContent.length() >= 150 ? 6 : 2;
        int size = width * height;
        List<String> layers = new ArrayList<>();
        for (int i = 0; i < fileContent.length(); i += size) layers.add(fileContent.substring(i, i + size));

        String fewestZeros = layers.get(0);
        for (String layer : layers) {
            if (count(layer, '0') < count(fewestZeros, '0')) fewestZeros = layer;
        }
        long part1Res = count(fewestZeros, '1') * count(fewestZeros, '2');

        // The first layer that isn't transparent (2) gives the colour of each pixel
        StringBuilder pixels = new StringBuilder();
        for (int i = 0; i < size; i++) {
            for (String layer : layers) {
                if (layer.charAt(i) != '2') {
                    pixels.append(layer.charAt(i) == '1' ? '#' : '.');
                    break;
                }
            }
        }
        List<String> image = new ArrayList<>();
        for (int i = 0; i < size; i += width) image.add(pixels.substring(i, i + width));
        String part2Res = height == 6 ? readLetters(image) : "0";

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
