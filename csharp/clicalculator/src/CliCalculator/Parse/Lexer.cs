namespace CsF.CliCalculator.Parse;

public class Lexer
{
    private static readonly (string Lexem, TokenCategory Category)[] SimpleTokens =
    [
        ("(", TokenCategory.LeftParenthesis  ),
        (")", TokenCategory.RightParenthesis ),
        ("+", TokenCategory.Plus             ),
        ("-", TokenCategory.Minus            ),
        ("*", TokenCategory.Star             ),
        ("/", TokenCategory.Slash            ),
        ("^", TokenCategory.Circumflex       ),
        (",", TokenCategory.Comma            ),
    ];

    private readonly string _input;
    private int _cursor;
    private LinkedList<Token> _buffer;


    public Lexer(string input)
	{
        _input = input;
        _cursor = 0;
        _buffer = new LinkedList<Token>();
	}

    public void Reset()
    {
        _cursor = 0;
        _buffer.Clear();
    }

    public void Advance(int offset = 1)
    {
        while (offset > 0 && _buffer.Count > 0)
        {
            _buffer.RemoveFirst();
            offset--;
        }
        while (offset > 0)
        {
            Token token = Lex(_cursor);
            _cursor = token.Position + token.Size;
            offset--;
        }
    }

    public Token Get()
    {
        if (_buffer.Count > 0)
        {
            Token retval = _buffer.First!.Value;
            _buffer.RemoveFirst();
            return retval;
        }
        Token token = Lex(_cursor);
        _cursor = token.Position + token.Size;
        return token;
    }

    public Token Peek(int offset = 0)
    {
        if (offset < _buffer.Count)
        {
            return _buffer.ElementAt(offset);
        }

        while (offset >= _buffer.Count)
        {
            Token token = Lex(_cursor);
            _buffer.AddLast(token);
            _cursor = token.Position + token.Size;
        }

        return _buffer.Last!.Value;
    }

    private Token Lex(int cursor)
    {
        cursor = SkipWhitespaces(cursor);

        if (CheckEnd(cursor))
        {
            return new Token
            {
                Category = TokenCategory.EndOfInput,
                Position = cursor,
                Size = 0,
                Input = _input,
            };
        }

        {
            int scannedSize = CheckAlnum(cursor);
            if (scannedSize > 0) {
                return new Token
                {
                    Category = CategorizeAlnum(_input.AsSpan(cursor, scannedSize)),
                    Position = cursor,
                    Size = scannedSize,
                    Input = _input,
                };
            }
        }

        foreach ((string model, TokenCategory category) in SimpleTokens) {
            int scannedSize = CheckSimpleToken(cursor, model);
            if (scannedSize > 0) {
                return new Token
                {
                    Category = category,
                    Position = cursor,
                    Size = scannedSize,
                    Input = _input,
                };
            }
        }

        return new Token
        {
            Category = TokenCategory.Error,
            Position = cursor,
            Size = 1,
            Input = _input,
        };
    }

    private static bool IsWhitespace(char c) {
        return c == ' ' || c == '\n' || c == '\t';
    }

    private static bool IsAlpha(char c) {
        return (c >= 'a' && c <= 'z')
            || (c >= 'A' && c <= 'Z')
            || c == '_';
    }

    private static bool IsDigit(char c) {
        return c >= '0' && c <= '9';
    }

    private static bool IsAlnum(char c) {
        return IsAlpha(c) || IsDigit(c);
    }

    private static bool IsNumberSeparator(char c) {
        return c == '.';
    }

    private int SkipWhitespaces(int cursor)
    {
        while (cursor < _input.Length && IsWhitespace(_input[cursor]))
        {
            cursor++;
        }
        return cursor;
    }

    private int CheckSimpleToken(int cursor, string model)
    {
        int sizeLeft = _input.Length - cursor;
        int sizeModel = model.Length;

        if (sizeLeft < sizeModel)
        {
            return 0;
        }

        for (int i = 0; i < sizeModel; i++)
        {
            if (model[i] != _input[cursor + i])
            {
                return 0;
            }
        }

        return sizeModel;
    }

    private int CheckAlnum(int cursor)
    {
        int inputSize = _input.Length;

        char c = _input[cursor];

        if (!IsAlnum(c))
        {
            return 0;
        }

        bool allowNumberSeparator = IsDigit(c);

        int idSize = 1;

        for (int i = cursor + 1; i < inputSize; i++, idSize++)
        {
            c = _input[i];

            if (IsNumberSeparator(c))
            {
                if (allowNumberSeparator) // eat all decimal separators
                {
                    continue;
                }
                break;
            }

            if (!IsAlnum(c))
            {
                break;
            }
        }

        return idSize;
    }

    private TokenCategory CategorizeAlnum(ReadOnlySpan<char> snippet)
    {
        // guaranteed that snippet is either [_a-zA-Z][_a-zA-Z0-9]+ or [0-9][\._a-zA-Z0-9]+

        if (snippet.IsEmpty)
        {
            return TokenCategory.InvalidAlnum;
        }

        if (snippet.SequenceEqual("div"))
        {
            return TokenCategory.KwDiv;
        }

        if (snippet.SequenceEqual("mod"))
        {
            return TokenCategory.KwMod;
        }

        if (IsAlpha(snippet[0])) // candidate for ID: [_a-zA-Z][_a-zA-Z0-9]*
        {
            return TokenCategory.Id;
        }

        // candidate for NUMBER: [0-9][\._a-zA-Z0-9]+

        int separatorsCount = 0;
        int digitalPartSize = 1;
        for (int i = 1; i < snippet.Length; i++, digitalPartSize++)
        {
            char c = snippet[i];

            if (IsNumberSeparator(c))
            {
                separatorsCount++;
                continue;
            }

            if (!IsDigit(c))
            {
                break;
            }
        }

        if (separatorsCount > 1)
        {
            return TokenCategory.InvalidAlnum;
        }

        // For potential future implementation of complex numbers
        var suffix = snippet[digitalPartSize..];

        if (suffix.IsEmpty)
        {
            return TokenCategory.Number;
        }

        return TokenCategory.InvalidAlnum;
    }

    private bool CheckEnd(int cursor)
    {
        return cursor >= _input.Length;
    }
}
