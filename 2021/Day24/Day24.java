import java.util.*;

import java.io.*;

public class Day24 {

    private static final int BLOCK_LENGTH = 18;
    private static final int NUM_DIGITS = 14;

    // The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
    // Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
    // every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
    static String findModelNumber(Scanner fileReader, boolean largest) {
        List<String> lines = new ArrayList<String>();
        while (fileReader.hasNext()) {
            lines.add(fileReader.nextLine());
        }

        int[] digits = new int[NUM_DIGITS];
        Deque<int[]> stack = new ArrayDeque<int[]>();
        for (int i = 0; i < NUM_DIGITS; i++) {
            int divide = Integer.parseInt(lines.get(i * BLOCK_LENGTH + 4).split(" ")[2]);
            int b = Integer.parseInt(lines.get(i * BLOCK_LENGTH + 5).split(" ")[2]);
            int c = Integer.parseInt(lines.get(i * BLOCK_LENGTH + 15).split(" ")[2]);
            if (divide == 1) {
                stack.push(new int[] {i, c});
            } else {
                int[] previous = stack.pop();
                int difference = previous[1] + b;  // digits[i] = digits[previous] + difference
                if (largest) {
                    digits[previous[0]] = Math.min(9, 9 - difference);
                } else {
                    digits[previous[0]] = Math.max(1, 1 - difference);
                }
                digits[i] = digits[previous[0]] + difference;
            }
        }

        String modelNumber = "";
        for (int digit : digits) {
            modelNumber += digit;
        }
        return modelNumber;
    }

    static String partA(Scanner fileReader) {
        return findModelNumber(fileReader, true);
    }

    static String partB(Scanner fileReader) {
        return findModelNumber(fileReader, false);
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
