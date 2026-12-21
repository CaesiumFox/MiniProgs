namespace CsF.CliCalculator.Parse;

public enum TokenCategory
{
    Error,
    EndOfInput,
    LeftParenthesis,
    RightParenthesis,
    Plus,
    Minus,
    Star,
    Slash,
    Circumflex,
    Comma,
    KwDiv,
    KwMod,
    Number,
    Id,
    InvalidAlnum,
}
