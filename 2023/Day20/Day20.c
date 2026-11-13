#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_MODULES 128
#define MAX_LINKS 64
#define MAX_PULSES (1 << 16)
#define BUTTON (-1)

typedef struct {
    char name[16];
    char type; // '%', '&', 'b', or 0 for an untyped module, like output
    int destinations[MAX_LINKS];
    int num_destinations;
    bool on; // State of a flip-flop
    int inputs[MAX_LINKS]; // Memory of a conjunction
    bool last_pulse[MAX_LINKS];
    int num_inputs;
    long long first_high; // Inputs of the feeder: first button press in which it sends a high pulse
} Module;

typedef struct {
    int source, name;
    bool high;
} Pulse;

static Module modules[MAX_MODULES];
static int num_modules = 0;
static int feeder = -1;

static int module_id(const char *name) {
    for (int i = 0; i < num_modules; i++) {
        if (strcmp(modules[i].name, name) == 0) return i;
    }
    strcpy(modules[num_modules].name, name);
    return num_modules++;
}

static long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Adds the number of low and high pulses sent
static void push_button(long long press, long long *low, long long *high) {
    static Pulse queue[MAX_PULSES];
    int first = 0;
    int last = 0;
    queue[last++] = (Pulse){BUTTON, module_id("broadcaster"), false};

    while (first < last) {
        Pulse pulse = queue[first++];
        Module *module = &modules[pulse.name];
        if (pulse.high) {
            (*high)++;
            if (pulse.name == feeder && modules[pulse.source].first_high == 0) {
                modules[pulse.source].first_high = press;
            }
        } else {
            (*low)++;
        }

        if (module->type == 0) continue;

        bool new_pulse = pulse.high;
        if (module->type == '%') {
            if (pulse.high) continue;
            module->on = !module->on;
            new_pulse = module->on;
        } else if (module->type == '&') {
            new_pulse = false;
            for (int i = 0; i < module->num_inputs; i++) {
                if (module->inputs[i] == pulse.source) module->last_pulse[i] = pulse.high;
                new_pulse = new_pulse || !module->last_pulse[i];
            }
        }

        for (int i = 0; i < module->num_destinations; i++) {
            queue[last++] = (Pulse){pulse.name, module->destinations[i], new_pulse};
        }
    }
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    for (int i = 0; i < num_lines; i++) {
        char *name = lines[i];
        char *targets = strstr(name, " -> ");
        *targets = '\0';
        targets += strlen(" -> ");

        char type = 'b';
        if (strcmp(name, "broadcaster") != 0) type = *name++;
        int id = module_id(name);
        modules[id].type = type;

        char *target = strtok(targets, ", ");
        while (target != NULL) {
            modules[id].destinations[modules[id].num_destinations++] = module_id(target);
            target = strtok(NULL, ", ");
        }
    }

    int rx = -1;
    for (int i = 0; i < num_modules; i++) {
        if (strcmp(modules[i].name, "rx") == 0) rx = i;
    }

    for (int i = 0; i < num_modules; i++) {
        for (int j = 0; j < modules[i].num_destinations; j++) {
            Module *target = &modules[modules[i].destinations[j]];
            if (target->type == '&') target->inputs[target->num_inputs++] = i;
            if (modules[i].destinations[j] == rx) feeder = i;
        }
    }

    long long total_low = 0;
    long long total_high = 0;
    for (int press = 1; press <= 1000; press++) push_button(press, &total_low, &total_high);
    long long part_1_res = total_low * total_high;

    // The examples have no rx module
    long long part_2_res = 0;
    if (feeder >= 0) {
        long long press = 1000;
        long long ignored = 0;
        while (true) {
            int found = 0;
            for (int i = 0; i < modules[feeder].num_inputs; i++) {
                found += modules[modules[feeder].inputs[i]].first_high > 0;
            }
            if (found == modules[feeder].num_inputs) break;
            press++;
            push_button(press, &ignored, &ignored);
        }

        part_2_res = 1;
        for (int i = 0; i < modules[feeder].num_inputs; i++) {
            long long value = modules[modules[feeder].inputs[i]].first_high;
            part_2_res = part_2_res / gcd(part_2_res, value) * value;
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
