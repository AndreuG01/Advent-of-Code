import java.nio.file.*;
import java.security.MessageDigest;
import java.util.*;

public class Day5 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        String hex = "0123456789abcdef";
        StringBuilder part1Res = new StringBuilder();
        char[] positions = new char[8];  // the password of part 2 is filled in any order
        int found = 0;

        MessageDigest md5 = MessageDigest.getInstance("MD5");
        int index = 0;
        while (found < 8) {
            byte[] digest = md5.digest((fileContent + index).getBytes());
            index += 1;

            // Each byte is two hex digits
            if (digest[0] == 0 && digest[1] == 0 && (digest[2] & 0xff) < 16) {
                int sixth = digest[2] & 15;
                int seventh = (digest[3] & 0xff) >> 4;
                if (part1Res.length() < 8) part1Res.append(hex.charAt(sixth));
                if (sixth < 8 && positions[sixth] == 0) {  // only the first one counts
                    positions[sixth] = hex.charAt(seventh);
                    found += 1;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + new String(positions));
    }
}
