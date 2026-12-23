# CLI Calculator

## IO

Input: stdin
Output: stdout/stderr

## Build & Run

```bash
meson setup build  # Requires internet to download dependencies
meson compile -C build
meson test -C build
./build/calc  # For unix-like
./build/calc.exe  # For Windows
```

## Usage

```
CLICalculator [OPTION...]

      --help     Print help
      --version  Print version
      --color    Use color (default: true)
```

## Grammar

Abstract grammar:
```
sentence -> expr

expr
  -> NUMBER
  -> ID
  -> '(' expr ')'
  -> expr '+' expr
  -> expr '-' expr
  -> '-' expr
  -> expr '*' expr
  -> expr '/' expr
  -> expr 'div' expr
  -> expr 'mod' expr
  -> expr '^' expr
  -> ID '(' exprlist? ')'

exprlist
  -> expr ',' exprlist
```

Concrete grammar:
```
sentence -> expr END_OF_LINE
expr_list -> expr (',' expr)*
expr -> term (('+' | '-') term)*
term -> unary (('*' | '/' | 'div' | 'mod') unary)*
unary -> ('-' | '+')? power
power -> unit ('^' unary)?
unit -> '(' expr ')' | NUM | ID | ID '(' expr_list ')'
```
