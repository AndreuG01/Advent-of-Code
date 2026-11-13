#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
static char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    fclose(file);
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

// A packet is a number or a list of packets
typedef struct Packet {
    bool is_number;
    int value;
    struct Packet **items;
    int num_items;
} Packet;

static Packet *parse(const char **text) {
    Packet *packet = calloc(1, sizeof(Packet));
    if (**text != '[') {
        packet->is_number = true;
        char *end;
        packet->value = strtol(*text, &end, 10);
        *text = end;
        return packet;
    }

    (*text)++;
    while (**text != ']') {
        if (**text == ',') {
            (*text)++;
            continue;
        }
        packet->items = realloc(packet->items, (packet->num_items + 1) * sizeof(Packet *));
        packet->items[packet->num_items++] = parse(text);
    }
    (*text)++;
    return packet;
}

// Negative if a goes first, positive if b goes first, 0 if they are the same
static int compare(const Packet *a, const Packet *b) {
    if (a->is_number && b->is_number) return a->value - b->value;
    if (a->is_number || b->is_number) {
        // Treat the number as a list with only that number
        const Packet *number = a->is_number ? a : b;
        Packet list = {false, 0, (Packet **)&number, 1};
        return a->is_number ? compare(&list, b) : compare(a, &list);
    }
    for (int i = 0; i < a->num_items && i < b->num_items; i++) {
        int res = compare(a->items[i], b->items[i]);
        if (res != 0) return res;
    }
    return a->num_items - b->num_items;
}

static Packet *parse_text(const char *text) {
    return parse(&text);
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    Packet **packets = malloc(count * sizeof(Packet *));
    int num_packets = 0;
    for (int i = 0; i < count; i++) {
        if (lines[i][0]) packets[num_packets++] = parse_text(lines[i]);
    }

    int part_1_res = 0;
    for (int i = 0; i + 1 < num_packets; i += 2) {
        if (compare(packets[i], packets[i + 1]) < 0) part_1_res += i / 2 + 1;
    }

    // No need to sort: a divider's position is how many packets go before it
    Packet *divider_1 = parse_text("[[2]]");
    Packet *divider_2 = parse_text("[[6]]");
    int position_1 = 1;
    int position_2 = 2;
    for (int i = 0; i < num_packets; i++) {
        if (compare(packets[i], divider_1) < 0) position_1++;
        if (compare(packets[i], divider_2) < 0) position_2++;
    }
    int part_2_res = position_1 * position_2;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
