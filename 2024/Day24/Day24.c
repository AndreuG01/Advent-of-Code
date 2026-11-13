#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

// Wire names have three characters, so each wire is a number in base 36. Digits
// go first, so the numbers sort like the names do.
#define WIRES (36 * 36 * 36)

enum { AND, OR, XOR };

typedef struct {
    int a, op, b;
    bool exists;
} Gate;

static Gate gates[WIRES];
static int wires[WIRES];  // -1 until known
static int num_gates, num_x_wires;
static int last_z;

static int wire_id(const char *name) {
    int id = 0;
    for (int i = 0; i < 3; i++) {
        id = id * 36 + (isdigit((unsigned char)name[i]) ? name[i] - '0' : name[i] - 'a' + 10);
    }
    return id;
}

static char first_letter(int wire) {
    int value = wire / (36 * 36);
    return value < 10 ? '0' + value : 'a' + value - 10;
}

static void wire_text(int wire, char *name) {
    int values[3] = {wire / (36 * 36), wire / 36 % 36, wire % 36};
    for (int i = 0; i < 3; i++) name[i] = values[i] < 10 ? '0' + values[i] : 'a' + values[i] - 10;
    name[3] = '\0';
}

static int wire_number(char prefix, int i) {
    char name[8];
    sprintf(name, "%c%02d", prefix, i);
    return wire_id(name);
}

static int operation(int op, int a, int b) {
    if (op == AND) return a & b;
    if (op == OR) return a | b;
    return a ^ b;
}

static int value(int wire) {
    // There are no loops, so a wire's value can be worked out by first working
    // out the inputs of the gate that drives it
    if (wires[wire] < 0) {
        int a = value(gates[wire].a), b = value(gates[wire].b);
        wires[wire] = operation(gates[wire].op, a, b);
    }
    return wires[wire];
}

static bool is_input(int wire) {
    return first_letter(wire) == 'x' || first_letter(wire) == 'y';
}

static bool first_bit(int a, int b) {
    int x00 = wire_id("x00"), y00 = wire_id("y00");
    return (a == x00 && b == y00) || (a == y00 && b == x00);
}

// Fills suspects in sorted order and returns how many there are
static int find_suspects(int *suspects) {
    // wire -> operations of the gates that read it, one bit each
    static int readers[WIRES];
    for (int out = 0; out < WIRES; out++) {
        if (!gates[out].exists) continue;
        readers[gates[out].a] |= 1 << gates[out].op;
        readers[gates[out].b] |= 1 << gates[out].op;
    }

    int count = 0;
    for (int out = 0; out < WIRES; out++) {
        if (!gates[out].exists) continue;
        int a = gates[out].a, op = gates[out].op, b = gates[out].b;
        bool is_z = first_letter(out) == 'z';
        bool suspect = false;
        // Every output bit is an XOR except the last one, which is the final carry
        if (is_z && out != last_z && op != XOR) suspect = true;
        if (out == last_z && op != OR) suspect = true;
        // An XOR of two internal wires can only be the one producing a z bit
        if (op == XOR && !is_input(a) && !is_z) suspect = true;
        // The partial sum of x_i and y_i has to go into the XOR of the next level
        if (op == XOR && is_input(a) && !first_bit(a, b) && !(readers[out] & 1 << XOR)) suspect = true;
        // Both carry halves are only combined by an OR (except bit 0, whose
        // carry goes straight into bit 1)
        if (op == AND && !first_bit(a, b) && readers[out] != 1 << OR) suspect = true;
        if (suspect) suspects[count++] = out;
    }
    return count;
}

// A bad swap can create a loop, which a correct adder never has: -1 reports it
static int evaluate(signed char *values, int wire, int depth) {
    if (values[wire] >= 0) return values[wire];
    if (depth > num_gates) return -1;
    int a = evaluate(values, gates[wire].a, depth + 1);
    if (a < 0) return -1;
    int b = evaluate(values, gates[wire].b, depth + 1);
    if (b < 0) return -1;
    values[wire] = operation(gates[wire].op, a, b);
    return values[wire];
}

static ll add(ll x, ll y) {
    static signed char values[WIRES];
    memset(values, -1, sizeof(values));
    for (int i = 0; i < num_x_wires; i++) {
        values[wire_number('x', i)] = x >> i & 1;
        values[wire_number('y', i)] = y >> i & 1;
    }
    ll total = 0;
    for (int i = 0; i <= num_x_wires; i++) {
        int bit = evaluate(values, wire_number('z', i), 0);
        if (bit < 0) return -1;
        total |= (ll)bit << i;
    }
    return total;
}

// xorshift, as any source of test numbers will do
static unsigned long long next_random(unsigned long long *state) {
    *state ^= *state << 13;
    *state ^= *state >> 7;
    *state ^= *state << 17;
    return *state;
}

static bool adds_correctly(void) {
    unsigned long long state = 88172645463325252ULL;
    ll limit = (1LL << num_x_wires) - 1;
    ll tests[33][2] = {{limit, 1}, {limit, limit}, {0, 0}};
    for (int i = 3; i < 33; i++) {
        tests[i][0] = next_random(&state) & limit;
        tests[i][1] = next_random(&state) & limit;
    }
    for (int i = 0; i < 33; i++) {
        if (add(tests[i][0], tests[i][1]) != tests[i][0] + tests[i][1]) return false;
    }
    return true;
}

static void swap_gates(int a, int b) {
    Gate tmp = gates[a];
    gates[a] = gates[b];
    gates[b] = tmp;
}

// Tries every way of splitting the wires into pairs, swapping them on top of the circuit
static bool some_pairing_works(const int *items, int count) {
    if (count == 0) return adds_correctly();
    int first = items[0];
    for (int i = 1; i < count; i++) {
        int rest[16];
        int rest_count = 0;
        for (int j = 1; j < count; j++) {
            if (j != i) rest[rest_count++] = items[j];
        }
        swap_gates(first, items[i]);
        bool works = some_pairing_works(rest, rest_count);
        swap_gates(first, items[i]);
        if (works) return true;
    }
    return false;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    memset(wires, -1, sizeof(wires));
    bool reading_values = true;
    for (int i = 0; i < num_lines; i++) {
        if (file_content[i][0] == '\0') {
            reading_values = false;
        } else if (reading_values) {
            // "x00: 1"
            wires[wire_id(file_content[i])] = atoi(file_content[i] + 5);
            if (file_content[i][0] == 'x') num_x_wires++;
        } else {
            // "x00 AND y00 -> z00"
            char a[8], op[8], b[8], out[8];
            sscanf(file_content[i], "%7s %7s %7s -> %7s", a, op, b, out);
            int op_id = strcmp(op, "AND") == 0 ? AND : strcmp(op, "OR") == 0 ? OR : XOR;
            gates[wire_id(out)] = (Gate){wire_id(a), op_id, wire_id(b), true};
            num_gates++;
        }
    }

    // z00 is the least significant bit
    int z_count = 0;
    ll part_1_res = 0;
    for (int wire = 0; wire < WIRES; wire++) {
        if (gates[wire].exists && first_letter(wire) == 'z') {
            char name[4];
            wire_text(wire, name);
            part_1_res |= (ll)value(wire) << atoi(name + 1);
            z_count++;
        }
    }
    printf("Part 1 res: %lld\n", part_1_res);

    // Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
    // is built from the same five gates:
    //   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
    //   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
    //   direct carry OR chained carry -> carry_out
    // A swapped output wire breaks that pattern, so look for gates whose output
    // isn't used the way its type requires.
    last_z = wire_number('z', num_x_wires);

    // An adder has one output bit per input bit plus the final carry; the
    // examples don't, so there's nothing to fix in them
    if (z_count != num_x_wires + 1) {
        printf("Part 2: this circuit isn't an adder\n");
        return 0;
    }

    int suspects[WIRES];
    int num_suspects = find_suspects(suspects);

    // Double check the suspects by finding the swaps that make it add correctly
    if (some_pairing_works(suspects, num_suspects)) {
        printf("Part 2 res: ");
        for (int i = 0; i < num_suspects; i++) {
            char name[4];
            wire_text(suspects[i], name);
            printf("%s%s", i > 0 ? "," : "", name);
        }
        printf("\n");
    } else {
        printf("Part 2: no pairing of the suspicious wires makes the circuit add correctly\n");
    }
    return 0;
}
