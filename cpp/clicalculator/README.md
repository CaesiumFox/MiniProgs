# CLI Calculator

## IO

Input: stdin
Output: stdout/stderr

## Grammar

```
sentence
  -> expr
  -> ID ':=' expr

expr
  -> NUMBER
  -> ID
  -> 'true'
  -> 'false'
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
  -> expr '=' expr
  -> expr '/=' expr
  -> expr '<' expr
  -> expr '>=' expr
  -> expr '>' expr
  -> expr '<=' expr
  -> expr '&' expr
  -> expr '|' expr
  -> '!' expr
  -> 'if' expr 'then' expr 'else' expr
  -> ID '(' exprlist? ')'

exprlist
  -> expr ',' exprlist
```
