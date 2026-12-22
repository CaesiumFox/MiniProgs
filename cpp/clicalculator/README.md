# CLI Calculator

## IO

Input: stdin
Output: stdout/stderr

## Grammar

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
  -> expr '%' expr
  -> expr 'div' expr
  -> expr 'mod' expr
  -> expr '^' expr
  -> ID '(' exprlist? ')'

exprlist
  -> expr ',' exprlist
```
