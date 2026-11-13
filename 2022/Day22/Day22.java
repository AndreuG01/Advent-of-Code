import java.nio.file.*;
import java.util.*;

public class Day22 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Vec(int x, int y, int z) {
        Vec negate() { return new Vec(-x, -y, -z); }
        Vec add(Vec b) { return new Vec(x + b.x, y + b.y, z + b.z); }
        Vec scale(int k) { return new Vec(x * k, y * k, z * k); }
        int dot(Vec b) { return x * b.x + y * b.y + z * b.z; }
    }

    // A face of the cube, with its place in the map and how it sits in 3D:
    // right and down are the map directions, and normal points out of the cube
    record Face(int row, int column, Vec right, Vec down, Vec normal) {
        List<Vec> headings() { return List.of(right, down, right.negate(), down.negate()); }
    }

    static final int[] DI = {0, 1, 0, -1};
    static final int[] DJ = {1, 0, -1, 0};

    static List<String> board = new ArrayList<>();
    static List<Integer> numbers = new ArrayList<>();  // how much to walk on each step
    static List<Character> turns = new ArrayList<>();  // and where to turn afterwards

    static char tile(int i, int j) {
        if (i < 0 || i >= board.size() || j < 0 || j >= board.get(0).length()) return ' ';
        return board.get(i).charAt(j);
    }

    static int turned(int facing, char turn) {
        if (turn == 'R') return (facing + 1) % 4;
        if (turn == 'L') return (facing + 3) % 4;
        return facing;
    }

    static int password(int i, int j, int facing) {
        return 1000 * (i + 1) + 4 * (j + 1) + facing;
    }

    static int walkFlat() {
        int rows = board.size(), columns = board.get(0).length();
        int i = 0, j = board.get(0).indexOf('.'), facing = 0;
        for (int step = 0; step < numbers.size(); step++) {
            for (int k = 0; k < numbers.get(step); k++) {
                int nextI = i, nextJ = j;
                // Keep going around the map until coming back to a tile
                do {
                    nextI = Math.floorMod(nextI + DI[facing], rows);
                    nextJ = Math.floorMod(nextJ + DJ[facing], columns);
                } while (tile(nextI, nextJ) == ' ');
                if (tile(nextI, nextJ) == '#') break;
                i = nextI;
                j = nextJ;
            }
            facing = turned(facing, turns.get(step));
        }
        return password(i, j, facing);
    }

    // Folds the map: walking over an edge of a face turns right, down and normal around that edge
    static List<Face> foldCube(int size) {
        int firstColumn = (board.get(0).length() - board.get(0).stripLeading().length()) / size;
        List<Face> faces = new ArrayList<>();
        faces.add(new Face(0, firstColumn, new Vec(1, 0, 0), new Vec(0, 1, 0), new Vec(0, 0, 1)));
        Set<List<Integer>> seen = new HashSet<>();
        seen.add(List.of(0, firstColumn));
        for (int current = 0; current < faces.size(); current++) {
            Face face = faces.get(current);
            for (int direction = 0; direction < 4; direction++) {
                int row = face.row() + DI[direction], column = face.column() + DJ[direction];
                if (tile(row * size, column * size) == ' ' || seen.contains(List.of(row, column))) continue;
                Vec right = face.right(), down = face.down(), normal = face.normal();
                if (direction == 0) {
                    normal = face.right();
                    right = face.normal().negate();
                } else if (direction == 1) {
                    normal = face.down();
                    down = face.normal().negate();
                } else if (direction == 2) {
                    normal = face.right().negate();
                    right = face.normal();
                } else {
                    normal = face.down().negate();
                    down = face.normal();
                }
                faces.add(new Face(row, column, right, down, normal));
                seen.add(List.of(row, column));
            }
        }
        return faces;
    }

    static int walkCube() {
        int tiles = 0;
        for (String row : board) tiles += row.replace(" ", "").length();
        int size = (int) Math.sqrt(tiles / 6);
        List<Face> faces = foldCube(size);

        int i = 0, j = board.get(0).indexOf('.'), facing = 0;
        for (int step = 0; step < numbers.size(); step++) {
            for (int k = 0; k < numbers.get(step); k++) {
                int nextI = i + DI[facing], nextJ = j + DJ[facing], nextFacing = facing;
                boolean sameFace = nextI >= 0 && nextJ >= 0 && nextI / size == i / size && nextJ / size == j / size;
                if (!sameFace) {
                    Face face = null;
                    for (Face candidate : faces) {
                        if (candidate.row() == i / size && candidate.column() == j / size) face = candidate;
                    }
                    Vec heading = face.headings().get(facing);
                    // Over the edge, the new face looks where we were heading and we now go against the old normal
                    Face other = null;
                    for (Face candidate : faces) {
                        if (candidate.normal().equals(heading)) other = candidate;
                    }
                    Vec newHeading = face.normal().negate();

                    // Tiles use doubled coordinates from the centre of the face, so that they are always integers
                    Vec position = face.right().scale(2 * (j % size) + 1 - size).add(face.down().scale(2 * (i % size) + 1 - size));
                    Vec alongEdge = position.add(heading.scale(-position.dot(heading)));
                    Vec arrival = alongEdge.add(newHeading.scale(1 - size));
                    nextI = other.row() * size + (arrival.dot(other.down()) + size - 1) / 2;
                    nextJ = other.column() * size + (arrival.dot(other.right()) + size - 1) / 2;
                    nextFacing = other.headings().indexOf(newHeading);
                }
                if (tile(nextI, nextJ) == '#') break;
                i = nextI;
                j = nextJ;
                facing = nextFacing;
            }
            facing = turned(facing, turns.get(step));
        }
        return password(i, j, facing);
    }

    public static void main(String[] args) throws Exception {
        String[] sections = Files.readString(Path.of(args[0])).stripTrailing().split("\n\n");

        int width = sections[0].lines().mapToInt(String::length).max().getAsInt();
        for (String line : sections[0].split("\n")) {
            board.add(line + " ".repeat(width - line.length()));
        }

        int number = 0;
        for (char c : sections[1].toCharArray()) {
            if (Character.isDigit(c)) {
                number = number * 10 + (c - '0');
            } else {
                numbers.add(number);
                turns.add(c);
                number = 0;
            }
        }
        numbers.add(number);
        turns.add(' ');

        int part1Res = walkFlat();
        int part2Res = walkCube();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
