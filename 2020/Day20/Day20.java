import java.nio.file.*;
import java.util.*;

public class Day20 {
    record Placed(long id, List<String> tile) {}

    static Map<Long, List<String>> tiles = new TreeMap<>();
    static Map<String, List<Long>> tilesWith = new HashMap<>();  // the IDs of the tiles that have each border

    // Top, right, bottom and left
    static List<String> borders(List<String> tile) {
        StringBuilder right = new StringBuilder();
        StringBuilder left = new StringBuilder();
        for (String row : tile) {
            right.append(row.charAt(row.length() - 1));
            left.append(row.charAt(0));
        }
        return List.of(tile.get(0), right.toString(), tile.get(tile.size() - 1), left.toString());
    }

    static String reverse(String text) {
        return new StringBuilder(text).reverse().toString();
    }

    // A flipped tile has its border reversed, so both ways count as the same border
    static String canonical(String border) {
        String reversed = reverse(border);
        return border.compareTo(reversed) < 0 ? border : reversed;
    }

    static List<String> rotate(List<String> tile) {
        List<String> res = new ArrayList<>();
        for (int col = 0; col < tile.get(0).length(); col++) {
            StringBuilder line = new StringBuilder();
            for (int row = tile.size() - 1; row >= 0; row--) line.append(tile.get(row).charAt(col));
            res.add(line.toString());
        }
        return res;
    }

    // The four rotations of the tile, and the same flipped
    static List<List<String>> orientations(List<String> tile) {
        List<List<String>> res = new ArrayList<>();
        for (int i = 0; i < 4; i++) {
            tile = rotate(tile);
            res.add(tile);
            res.add(tile.stream().map(Day20::reverse).toList());
        }
        return res;
    }

    static boolean isOuter(String border) {
        return tilesWith.get(canonical(border)).size() == 1;
    }

    // The other tile with that border, turned so its side (0 top, 3 left) is that border
    static Placed neighbour(long tileId, String border, int side) {
        for (long other : tilesWith.get(canonical(border))) {
            if (other == tileId) continue;
            for (List<String> tile : orientations(tiles.get(other))) {
                if (borders(tile).get(side).equals(border)) return new Placed(other, tile);
            }
        }
        return null;
    }

    public static void main(String[] args) throws Exception {
        for (String block : Files.readString(Path.of(args[0])).strip().split("\n\n")) {
            List<String> lines = List.of(block.split("\n"));
            String title = lines.get(0);  // e.g. "Tile 2311:"
            tiles.put(Long.parseLong(title.substring(5, title.length() - 1)), lines.subList(1, lines.size()));
        }

        for (var entry : tiles.entrySet()) {
            for (String border : borders(entry.getValue())) {
                tilesWith.computeIfAbsent(canonical(border), key -> new ArrayList<>()).add(entry.getKey());
            }
        }

        // The corners are the tiles with two borders that match nothing
        long part1Res = 1;
        List<Long> corners = new ArrayList<>();
        for (var entry : tiles.entrySet()) {
            if (borders(entry.getValue()).stream().filter(Day20::isOuter).count() == 2) {
                corners.add(entry.getKey());
                part1Res *= entry.getKey();
            }
        }

        // Part 2: start at a corner turned to be the top left one, and go on from there
        int size = (int) Math.round(Math.sqrt(tiles.size()));
        Placed first = null;
        for (List<String> tile : orientations(tiles.get(corners.get(0)))) {
            if (isOuter(borders(tile).get(0)) && isOuter(borders(tile).get(3))) {
                first = new Placed(corners.get(0), tile);
                break;
            }
        }

        List<String> image = new ArrayList<>();
        for (int tileRow = 0; tileRow < size; tileRow++) {
            List<Placed> rowTiles = new ArrayList<>(List.of(first));
            for (int i = 0; i < size - 1; i++) {
                Placed previous = rowTiles.get(rowTiles.size() - 1);
                rowTiles.add(neighbour(previous.id(), borders(previous.tile()).get(1), 3));
            }
            if (tileRow < size - 1) first = neighbour(first.id(), borders(first.tile()).get(2), 0);

            // Without the borders of the tiles
            for (int line = 1; line < first.tile().size() - 1; line++) {
                StringBuilder imageLine = new StringBuilder();
                for (Placed placed : rowTiles) {
                    String row = placed.tile().get(line);
                    imageLine.append(row, 1, row.length() - 1);
                }
                image.add(imageLine.toString());
            }
        }

        String[] monster = {
            "                  # ",
            "#    ##    ##    ###",
            " #  #  #  #  #  #   ",
        };
        List<int[]> monsterCells = new ArrayList<>();
        for (int r = 0; r < monster.length; r++) {
            for (int c = 0; c < monster[r].length(); c++) {
                if (monster[r].charAt(c) == '#') monsterCells.add(new int[]{r, c});
            }
        }

        // Only one orientation of the image has monsters
        int part2Res = 0;
        for (List<String> picture : orientations(image)) {
            Set<Integer> found = new HashSet<>();
            int width = picture.get(0).length();
            for (int row = 0; row + monster.length <= picture.size(); row++) {
                for (int col = 0; col + monster[0].length() <= width; col++) {
                    boolean isMonster = true;
                    for (int[] cell : monsterCells) {
                        if (picture.get(row + cell[0]).charAt(col + cell[1]) != '#') isMonster = false;
                    }
                    if (isMonster) {
                        for (int[] cell : monsterCells) found.add((row + cell[0]) * width + col + cell[1]);
                    }
                }
            }
            if (!found.isEmpty()) {
                int total = 0;
                for (String row : picture) total += row.chars().filter(c -> c == '#').count();
                part2Res = total - found.size();
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
