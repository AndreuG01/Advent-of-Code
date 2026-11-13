import java.util.*;

import java.io.*;

class Point {
    private int row;
    private int column;
    private int risk;

    public Point(int row, int column, int risk) {
        this.row = row;
        this.column = column;
        this.risk = risk;
    }

    public int getRow() { return row; }
    public int getColumn() { return column; }
    public int getRisk() { return risk; }
}

public class Day15 {

    static int[][] readRiskMatrix(Scanner fileReader) {
        List<String> lines = new ArrayList<String>();
        while (fileReader.hasNext()) {
            lines.add(fileReader.nextLine());
        }
        int[][] riskMatrix = new int[lines.size()][lines.get(0).length()];
        for (int i = 0; i < riskMatrix.length; i++) {
            for (int j = 0; j < riskMatrix[i].length; j++) {
                riskMatrix[i][j] = lines.get(i).charAt(j) - '0';
            }
        }
        return riskMatrix;
    }

    // Dijkstra: always continue from the cheapest point reached so far
    static int lowestRisk(int[][] riskMatrix) {
        int numRows = riskMatrix.length;
        int numColumns = riskMatrix[0].length;
        int[][] bestRisk = new int[numRows][numColumns];
        for (int[] row : bestRisk) {
            Arrays.fill(row, Integer.MAX_VALUE);
        }
        bestRisk[0][0] = 0;

        int[][] moves = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        PriorityQueue<Point> queue = new PriorityQueue<Point>(Comparator.comparingInt(Point::getRisk));
        queue.add(new Point(0, 0, 0));
        while (!queue.isEmpty()) {
            Point current = queue.poll();
            if (current.getRow() == numRows - 1 && current.getColumn() == numColumns - 1) {
                return current.getRisk();
            }
            if (current.getRisk() > bestRisk[current.getRow()][current.getColumn()]) {
                continue;
            }
            for (int[] move : moves) {
                int row = current.getRow() + move[0];
                int column = current.getColumn() + move[1];
                if (row < 0 || row >= numRows || column < 0 || column >= numColumns) {
                    continue;
                }
                int risk = current.getRisk() + riskMatrix[row][column];
                if (risk < bestRisk[row][column]) {
                    bestRisk[row][column] = risk;
                    queue.add(new Point(row, column, risk));
                }
            }
        }
        return -1;
    }

    static int partA(Scanner fileReader) {
        return lowestRisk(readRiskMatrix(fileReader));
    }

    static int partB(Scanner fileReader) {
        // The real cave is the map repeated 5 times in each direction, with risks going up by one each time
        int[][] riskMatrix = readRiskMatrix(fileReader);
        int numRows = riskMatrix.length;
        int numColumns = riskMatrix[0].length;
        int[][] fullMatrix = new int[numRows * 5][numColumns * 5];
        for (int i = 0; i < numRows * 5; i++) {
            for (int j = 0; j < numColumns * 5; j++) {
                int risk = riskMatrix[i % numRows][j % numColumns] + i / numRows + j / numColumns;
                fullMatrix[i][j] = (risk - 1) % 9 + 1;  // 9 wraps back to 1
            }
        }
        return lowestRisk(fullMatrix);
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));
            
            
            // Data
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