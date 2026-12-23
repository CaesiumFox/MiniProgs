# CLI Calculator

## IO

Input: stdin
Output: stdout/stderr

## Build

```bash
dotnet build clicalculator.slnx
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
