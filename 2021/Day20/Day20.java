import java.util.*;

import java.io.*;

public class Day20 {

    static int enhance(Scanner fileReader, int steps) {
        // The algorithm can be split over several lines, up to the first empty line
        String algorithm = "";
        String currentLine = fileReader.nextLine();
        while (!currentLine.equals("")) {
            algorithm += currentLine;
            currentLine = fileReader.nextLine();
        }

        List<String> lines = new ArrayList<String>();
        while (fileReader.hasNext()) {
            lines.add(fileReader.nextLine());
        }
        boolean[][] image = new boolean[lines.size()][lines.get(0).length()];
        for (int i = 0; i < image.length; i++) {
            for (int j = 0; j < image[i].length; j++) {
                image[i][j] = lines.get(i).charAt(j) == '#';
            }
        }

        // The infinite outside is all the same pixel, but it can change on every step
        boolean outside = false;
        for (int step = 0; step < steps; step++) {
            boolean[][] enhanced = new boolean[image.length + 2][image[0].length + 2];
            for (int i = 0; i < enhanced.length; i++) {
                for (int j = 0; j < enhanced[i].length; j++) {
                    int index = 0;
                    for (int row = i - 2; row <= i; row++) {
                        for (int column = j - 2; column <= j; column++) {
                            boolean inside = row >= 0 && row < image.length && column >= 0 && column < image[0].length;
                            boolean pixel = inside ? image[row][column] : outside;
                            index = index * 2 + (pixel ? 1 : 0);
                        }
                    }
                    enhanced[i][j] = algorithm.charAt(index) == '#';
                }
            }
            outside = algorithm.charAt(outside ? 511 : 0) == '#';
            image = enhanced;
        }

        int lit = 0;
        for (boolean[] row : image) {
            for (boolean pixel : row) {
                if (pixel) {
                    lit += 1;
                }
            }
        }
        return lit;
    }

    static int partA(Scanner fileReader) {
        return enhance(fileReader, 2);
    }

    static int partB(Scanner fileReader) {
        return enhance(fileReader, 50);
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
