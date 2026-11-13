import java.util.*;

import java.io.*;

public class Day25 {

    // Moves everybody of one herd at once. Returns if anybody moved.
    static boolean moveHerd(char[][] seaFloor, char herd, int rowStep, int columnStep) {
        int numRows = seaFloor.length;
        int numColumns = seaFloor[0].length;
        List<int[]> moves = new ArrayList<int[]>();
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < numColumns; j++) {
                int nextRow = (i + rowStep) % numRows;
                int nextColumn = (j + columnStep) % numColumns;
                if (seaFloor[i][j] == herd && seaFloor[nextRow][nextColumn] == '.') {
                    moves.add(new int[] {i, j, nextRow, nextColumn});
                }
            }
        }
        for (int[] move : moves) {
            seaFloor[move[0]][move[1]] = '.';
            seaFloor[move[2]][move[3]] = herd;
        }
        return !moves.isEmpty();
    }

    static int partA(Scanner fileReader) {
        List<char[]> rows = new ArrayList<char[]>();
        while (fileReader.hasNext()) {
            rows.add(fileReader.nextLine().toCharArray());
        }
        char[][] seaFloor = rows.toArray(new char[0][]);

        int steps = 1;
        while (true) {
            boolean movedEast = moveHerd(seaFloor, '>', 0, 1);
            boolean movedSouth = moveHerd(seaFloor, 'v', 1, 0);
            if (!movedEast && !movedSouth) {
                return steps;
            }
            steps += 1;
        }
    }

    static int partB(Scanner fileReader) {
        // Day 25 has no puzzle for part 2
        return 0;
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
