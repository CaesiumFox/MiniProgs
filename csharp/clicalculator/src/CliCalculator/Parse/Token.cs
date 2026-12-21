namespace CsF.CliCalculator.Parse;

public struct Token
{
    public TokenCategory Category;
    public int Position;
    public int Size;
    public string Input;

    public readonly string Symbol { get => CategorySymbol(Category); }
    public Range Range { get => new() { Position = Position, Length = Size };  }

    public string Snippet(string input) => input.Substring(Position, Size);

    public static string CategorySymbol(TokenCategory category)
    {
        return category switch
        {
            TokenCategory.Error => "<error>",
            TokenCategory.EndOfInput => "<end>",
            TokenCategory.LeftParenthesis => "'('",
            TokenCategory.RightParenthesis => "')'",
            TokenCategory.Plus => "'+'",
            TokenCategory.Minus => "'-'",
            TokenCategory.Star => "'*'",
            TokenCategory.Slash => "'/'",
            TokenCategory.Circumflex => "'^'",
            TokenCategory.Comma => "','",
            TokenCategory.KwDiv => "'div'",
            TokenCategory.KwMod => "'mod'",
            TokenCategory.Number => "<number>",
            TokenCategory.Id => "<id>",
            TokenCategory.InvalidAlnum => "<invalid alphanumeric>",
            _ => "<unknown>",
        };
    }
}
