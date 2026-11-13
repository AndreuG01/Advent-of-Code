import java.util.*;

import java.io.*;

public class Day18 {

    // A number is stored as its regular numbers in order, each as {value, depth}
    static List<int[]> parseNumber(String line) {
        List<int[]> number = new ArrayList<int[]>();
        int depth = 0;
        for (char c : line.toCharArray()) {
            if (c == '[') {
                depth += 1;
            } else if (c == ']') {
                depth -= 1;
            } else if (c != ',') {
                number.add(new int[] {c - '0', depth});
            }
        }
        return number;
    }

    static boolean explode(List<int[]> number) {
        for (int i = 0; i < number.size() - 1; i++) {
            if (number.get(i)[1] > 4) {
                int left = number.get(i)[0];
                int right = number.get(i + 1)[0];
                if (i > 0) {
                    number.get(i - 1)[0] += left;
                }
                if (i + 2 < number.size()) {
                    number.get(i + 2)[0] += right;
                }
                number.remove(i + 1);
                number.set(i, new int[] {0, 4});
                return true;
            }
        }
        return false;
    }

    static boolean split(List<int[]> number) {
        for (int i = 0; i < number.size(); i++) {
            int value = number.get(i)[0];
            int depth = number.get(i)[1];
            if (value >= 10) {
                number.set(i, new int[] {value / 2, depth + 1});
                number.add(i + 1, new int[] {value - value / 2, depth + 1});
                return true;
            }
        }
        return false;
    }

    static List<int[]> add(List<int[]> first, List<int[]> second) {
        List<int[]> number = new ArrayList<int[]>();
        for (int[] element : first) {
            number.add(new int[] {element[0], element[1] + 1});
        }
        for (int[] element : second) {
            number.add(new int[] {element[0], element[1] + 1});
        }
        // Explodes always go first, splits only when there is nothing to explode
        while (explode(number) || split(number)) {
        }
        return number;
    }

    static int magnitude(List<int[]> original) {
        List<int[]> number = new ArrayList<int[]>();
        for (int[] element : original) {
            number.add(element.clone());
        }
        while (number.size() > 1) {
            // The deepest numbers always come in pairs
            int deepest = 0;
            for (int[] element : number) {
                deepest = Math.max(deepest, element[1]);
            }
            for (int i = 0; i < number.size() - 1; i++) {
                if (number.get(i)[1] == deepest && number.get(i + 1)[1] == deepest) {
                    int value = 3 * number.get(i)[0] + 2 * number.get(i + 1)[0];
                    number.remove(i + 1);
                    number.set(i, new int[] {value, deepest - 1});
                    break;
                }
            }
        }
        return number.get(0)[0];
    }

    static int partA(Scanner fileReader) {
        List<int[]> total = parseNumber(fileReader.nextLine());
        while (fileReader.hasNext()) {
            total = add(total, parseNumber(fileReader.nextLine()));
        }
        return magnitude(total);
    }

    static int partB(Scanner fileReader) {
        List<List<int[]>> numbers = new ArrayList<List<int[]>>();
        while (fileReader.hasNext()) {
            numbers.add(parseNumber(fileReader.nextLine()));
        }
        int best = 0;
        for (int i = 0; i < numbers.size(); i++) {
            for (int j = 0; j < numbers.size(); j++) {
                if (i != j) {
                    best = Math.max(best, magnitude(add(numbers.get(i), numbers.get(j))));
                }
            }
        }
        return best;
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));

            System.out.println("Part 1 res: " + partA(fileReaderA));
            fileReaderA.close();
            System.out.println("Part 2 res: " + partB(fileReaderB));
            fileReaderB.close();

        } catch (FileNotFoundException e) {
            System.out.println("The file could not be found");
            e.printStackTrace();
        }
    }
}
