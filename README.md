# c-temp-converter

A tiny single-file C command-line tool that converts temperatures between
**Celsius**, **Fahrenheit** and **Kelvin**. No dependencies, no build system
needed — just a C compiler.

## What it does

Give it a value, a source unit and a target unit, and it prints the converted
temperature rounded to two decimals.

```
./temp <value> <from> <to>
```

Units: `c` = Celsius, `f` = Fahrenheit, `k` = Kelvin (case-insensitive).

### Examples

```bash
./temp 100 c f     # 212.00 F
./temp 32 f c      # 0.00 C
./temp 0 c k       # 273.15 K
./temp 273.15 k c  # 0.00 C
```

## Build

```bash
gcc -Wall -Wextra -O2 -o temp temp.c
```

Or with `clang`:

```bash
clang -Wall -Wextra -O2 -o temp temp.c
```

## How it works

1. Parses the numeric value with `strtod` (rejects garbage input).
2. Parses the two unit letters with `parse_unit`.
3. Converts the input to Celsius, then Celsius to the target unit.
4. Rejects anything below absolute zero (`-273.15 °C`).

All conversion logic lives in `temp.c` — the file is intentionally small and
readable.

## Exit codes

| Code | Meaning |
| ---- | ------- |
| `0`  | Success |
| `1`  | Bad arguments, invalid number, invalid unit, or below absolute zero |
