/*
 * temp.c — tiny temperature converter CLI
 *
 * Usage: ./temp <value> <from> <to>
 *   units: c (Celsius), f (Fahrenheit), k (Kelvin)
 *
 * Examples:
 *   ./temp 100 c f     -> 212.00 F
 *   ./temp 32 f c      -> 0.00 C
 *   ./temp 0 c k       -> 273.15 K
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

static int parse_unit(const char *s) {
    char c = (char)tolower((unsigned char)s[0]);
    if (s[1] != '\0') return -1;
    if (c == 'c') return 0;
    if (c == 'f') return 1;
    if (c == 'k') return 2;
    return -1;
}

/* Convert any unit to Celsius. Returns 0 on success, -1 on invalid input. */
static int to_celsius(double v, int unit, double *out) {
    switch (unit) {
        case 0: *out = v; break;              /* C */
        case 1: *out = (v - 32.0) * 5.0 / 9.0; break; /* F */
        case 2: *out = v - 273.15; break;     /* K */
        default: return -1;
    }
    return 0;
}

/* Convert Celsius to any unit. */
static double from_celsius(double c, int unit) {
    switch (unit) {
        case 0: return c;
        case 1: return c * 9.0 / 5.0 + 32.0;
        case 2: return c + 273.15;
        default: return 0.0;
    }
}

static const char *unit_name(int unit) {
    switch (unit) {
        case 0: return "C";
        case 1: return "F";
        case 2: return "K";
        default: return "?";
    }
}

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage: %s <value> <from> <to>\n"
        "  units: c (Celsius), f (Fahrenheit), k (Kelvin)\n"
        "Example: %s 100 c f\n", prog, prog);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        usage(argv[0]);
        return 1;
    }

    char *end = NULL;
    double value = strtod(argv[1], &end);
    if (end == argv[1] || *end != '\0') {
        fprintf(stderr, "error: '%s' is not a valid number\n", argv[1]);
        return 1;
    }

    int from = parse_unit(argv[2]);
    int to = parse_unit(argv[3]);
    if (from < 0 || to < 0) {
        fprintf(stderr, "error: invalid unit (use c, f or k)\n");
        usage(argv[0]);
        return 1;
    }

    double celsius;
    if (to_celsius(value, from, &celsius) != 0) {
        fprintf(stderr, "error: unsupported source unit\n");
        return 1;
    }
    if (celsius < -273.15) {
        fprintf(stderr, "error: temperature is below absolute zero\n");
        return 1;
    }

    double result = from_celsius(celsius, to);
    printf("%.2f %s\n", result, unit_name(to));
    return 0;
}
