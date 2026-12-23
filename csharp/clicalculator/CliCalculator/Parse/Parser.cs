using CsF.CliCalculator.Exceptions;
using CsF.CliCalculator.Parse.Ast;

namespace CsF.CliCalculator.Parse;

/**
 * Grammar:
 * - expr_list -> expr (',' expr)*
 * - expr -> term (('+' | '-') term)*
 * - term -> unary (('*' | '/' | 'div' | 'mod') unary)*
 * - unary -> ('-' | '+')? power
 * - power -> unit ('^' unary)?
 * - unit -> '(' expr ')' | NUM | ID | ID '(' expr_list ')'
 */
public class Parser
{
    private readonly string _input;
    private Lexer _lexer;

    public Parser(string input)
    {
        _input = input;
        _lexer = new Lexer(input);
    }

    public Node Parse()
    {
        Node expr = ParseExpr();
        Token token = _lexer.Peek();
        if (token.Category != TokenCategory.EndOfInput)
        {
            throw new UnexpectedException(token.Range, token.Snippet(_input), TokenCategory.EndOfInput);
        }
        return expr;
    }

    // expr_list -> expr (',' expr)*
    List<Node> ParseExprList()
    {
        List<Node> buildup = [];

        Node expr = ParseExpr();
        
        buildup.Add(expr);

        while (true)
        {
            Token token0 = _lexer.Peek();

            switch (token0.Category)
            {
                case TokenCategory.Comma:
                    _lexer.Advance();
                    expr = ParseExpr();
                    buildup.Add(expr);
                    break;
                default:
                    return buildup;
            }
        }
    }

    // expr -> term (('+' | '-') term)*
    private Node ParseExpr()
    {
        Node buildup = ParseTerm();

        while (true)
        {
            Token token0 = _lexer.Peek();

            switch (token0.Category)
            {
                case TokenCategory.Plus:
                    {
                        _lexer.Advance();
                        Node next = ParseTerm();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinaryAdd(range, token0.Range, buildup, next);
                        break;
                    }
                case TokenCategory.Minus:
                    {
                        _lexer.Advance();
                        Node next = ParseTerm();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinarySub(range, token0.Range, buildup, next);
                        break;
                    }
                default:
                    return buildup;
            }
        }
    }

    // term -> unary (('*' | '/' | 'div' | 'mod') unary)*
    private Node ParseTerm()
    {
        Node buildup = ParseUnary();

        while (true)
        {
            Token token0 = _lexer.Peek();

            switch (token0.Category)
            {
                case TokenCategory.Star:
                    {
                        _lexer.Advance();
                        Node next = ParseUnary();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinaryMul(range, token0.Range, buildup, next);
                        break;
                    }
                case TokenCategory.Slash:
                    {
                        _lexer.Advance();
                        Node next = ParseUnary();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinaryDiv(range, token0.Range, buildup, next);
                        break;
                    }
                case TokenCategory.KwDiv:
                    {
                        _lexer.Advance();
                        Node next = ParseUnary();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinaryIntDiv(range, token0.Range, buildup, next);
                        break;
                    }
                case TokenCategory.KwMod:
                    {
                        _lexer.Advance();
                        Node next = ParseUnary();
                        Range range = buildup.Range.Sup(next.Range);
                        buildup = new BinaryMod(range, token0.Range, buildup, next);
                        break;
                    }
                default:
                    return buildup;
            }
        }
    }

    // unary -> ('-' | '+')? power
    private Node ParseUnary()
    {
        Token token0 = _lexer.Peek();
        switch (token0.Category)
        {
            case TokenCategory.Minus:
                _lexer.Advance();
                Node power = ParsePower();
                Range range = token0.Range.Sup(power.Range);
                return new UnaryMinus(range, power);
            case TokenCategory.Plus:
                _lexer.Advance();
                goto default;
            default:
                return ParsePower();
        }
    }

    // power -> unit ('^' unary)?
    private Node ParsePower()
    {
        Node unit = ParseUnit();
        Token token0 = _lexer.Peek();
        if (token0.Category == TokenCategory.Circumflex)
        {
            _lexer.Advance();
            Node unary = ParseUnary();
            Range range = unit.Range.Sup(unary.Range);
            return new BinaryPow(range, token0.Range, unit, unary);
        }
        return unit;
    }

    // unit -> '(' expr ')' | NUM | ID | ID '(' expr_list ')'
    private Node ParseUnit()
    {
        Token token0 = _lexer.Get();
        switch (token0.Category)
        {
            case TokenCategory.LeftParenthesis:
                {
                    Node subexpr = ParseExpr();
                    ConsumeToken(TokenCategory.RightParenthesis);
                    return subexpr;
                }
            case TokenCategory.Number:
                {
                    return new NumberNode(token0.Range, token0.Snippet(_input));
                }
            case TokenCategory.Id:
                {
                    Token token1 = _lexer.Peek();
                    if (token1.Category == TokenCategory.LeftParenthesis)
                    {
                        _lexer.Advance();
                        List<Node> list = ParseExprList();
                        Token closing = ConsumeToken(TokenCategory.RightParenthesis);
                        Range range = token0.Range.Sup(closing.Range);
                        return new Function(range, token0.Snippet(_input), list);
                    }
                    return new IdNode(token0.Range, token0.Snippet(_input));
                }
            default:
                throw new UnexpectedException(token0.Range, token0.Snippet(_input),
                    TokenCategory.LeftParenthesis,
                    TokenCategory.Number,
                    TokenCategory.Id);
        }
    }

    private Token ConsumeToken(TokenCategory category)
    {
        Token token = _lexer.Get();
        if (token.Category != category)
        {
            throw new UnexpectedException(token.Range, token.Snippet(_input), category);
        }
        return token;
    }
}
