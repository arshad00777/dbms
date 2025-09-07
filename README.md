# Lex/Yacc (Flex/Bison) Assignment: Two Grammars

This project contains lexical analyzers and parsers for two grammars, built using Flex (Lex) and Bison (Yacc).

- Grammar 1: Arithmetic expressions with identifiers and numbers
- Grammar 2: A tiny imperative language with declarations, control flow, I/O, and expressions

Each parser prints `Valid` if the input is accepted; otherwise, a parse error is reported.

## Prerequisites

Install Flex, Bison, and a C compiler.

- Ubuntu/Debian:
  - `sudo apt update && sudo apt install -y flex bison build-essential`
- Fedora/RHEL:
  - `sudo dnf install -y flex bison gcc make`
- macOS (Homebrew):
  - `brew install flex bison`

Ensure your `PATH` finds the Homebrew bison/flex if on macOS (you may need to use absolute paths or adjust `PATH`).

## Build

From the project root:

```bash
make g1   # build Grammar 1
make g2   # build Grammar 2
make      # build both
```

The Makefile runs the equivalent of:

```bash
# Grammar 1
bison -d -o g1/g1.tab.c g1/g1.y
flex -o g1/lex.yy.c g1/g1.l
cc -o g1/g1 g1/g1.tab.c g1/lex.yy.c -lfl

# Grammar 2
bison -d -o g2/g2.tab.c g2/g2.y
flex -o g2/lex.yy.c g2/g2.l
cc -o g2/g2 g2/g2.tab.c g2/lex.yy.c -lfl
```

## Run

You can run the parsers by redirecting a sample file or typing input interactively.

```bash
./g1/g1 < samples/g1_valid_1.txt      # expected: Valid
./g1/g1 < samples/g1_invalid_1.txt    # expected: parse error

./g2/g2 < samples/g2_valid_1.txt      # expected: Valid
./g2/g2 < samples/g2_invalid_1.txt    # expected: parse error
```

You can also type input directly and press Ctrl+D (Linux/macOS) to end input.

## Grammar Definitions

### Grammar 1

Non-terminals: `E, T, F` (start symbol: `E`)  
Terminals: `id, num, (, ), +, -, *, /`

```
E → E + T | E − T | T
T → T ∗ F | T / F | F
F → ( E ) | id | num
```

### Grammar 2

Start symbol: `P`

```
P  → start DL SL end
DL → D DL | ε
D  → TY VL ;
TY → int | float | char | bool
VL → id VL | id
SL → S SL | ε
S  → ES | IS | WS | IOS
ES → id := E ;
IS → if BE then SL end | if BE then SL else SL end
WS → while BE do SL end
IOS→ out PE | read id
PE → E | str
BE → BE or AE | AE
AE → AE and NE | NE
NE → not NE | { BE } | RE
RE → E = E | E < E | E > E
E  → E + T | E − T | T
T  → T ∗ F | T / F | F
F  → ( E ) | id | ic | fc
```

## Notes

- Keywords are reserved in Grammar 2 (`start,end,int,float,char,bool,if,then,else,while,do,out,read,and,or,not`).
- `:=` is assignment; `=`, `<`, `>` are relational operators.
- Strings are double-quoted (e.g., "hello world").
- Whitespace and newlines are ignored by the lexers.

## File Layout

- `g1/g1.l` – Flex lexer for Grammar 1
- `g1/g1.y` – Bison parser for Grammar 1 (prints `Valid` on success)
- `g2/g2.l` – Flex lexer for Grammar 2
- `g2/g2.y` – Bison parser for Grammar 2 (prints `Valid` on success)
- `samples/` – Example input files (valid/invalid)
- `Makefile` – Build targets

## Troubleshooting

- If `bison` or `flex` are not found, install them (see prerequisites).
- On macOS, you may need to use the Homebrew-installed bison/flex via absolute paths, e.g., `/opt/homebrew/opt/bison/bin/bison` and `/opt/homebrew/opt/flex/bin/flex`.
- If linking fails with `-lfl`, try replacing with `-ll` or link `libfl` explicitly based on your system.