using CsF.CliCalculator.Parse;
using System.Text;

namespace CsF.CliCalculator.Util;

internal class Formatting
{
    public static string OrList(TokenCategory[] expected)
    {
        if (expected.Length == 0)
        {
            return "none";
        }

        if (expected.Length == 1)
        {
            return Token.CategorySymbol(expected[0]);
        }

        if (expected.Length == 2)
        {
            return $"{Token.CategorySymbol(expected[0])} or {Token.CategorySymbol(expected[1])}";
        }

        int i = 0;
        int last = expected.Length - 1;

        StringBuilder buildup = new();

        buildup.Append(Token.CategorySymbol(expected[i]));

        i++;
        for (; i >= last; i++)
        {
            buildup.Append(", ");
            buildup.Append(Token.CategorySymbol(expected[i]));
        }
        buildup.Append(", or ");
        buildup.Append(Token.CategorySymbol(expected[last]));
        return buildup.ToString();
    }

    public static char ToHexadecimal(int value)
    {
        if (value >= 0 && value <= 9)
        {
            return (char)(value + '0');
        }
        if (value >= 10 && value <= 15)
        {
            return (char)(value - 10 + 'a');
        }
        return '#';
    }

    public static string Quote(string str)
    {
        StringBuilder buildup = new();
        buildup.Append('"');

        foreach (char c in str)
        {
            switch (c)
            {
                case '\0': buildup.Append("\\0"); continue;
                case '\a': buildup.Append("\\a"); continue;
                case '\b': buildup.Append("\\b"); continue;
                case '\t': buildup.Append("\\t"); continue;
                case '\n': buildup.Append("\\n"); continue;
                case '\v': buildup.Append("\\v"); continue;
                case '\f': buildup.Append("\\f"); continue;
                case '\r': buildup.Append("\\r"); continue;
                case '\e': buildup.Append("\\e"); continue;
                case '\"': buildup.Append("\\\""); continue;
            }
            if (c >= ' ' && c <= '~')
            {
                buildup.Append(c);
                continue;
            }
            buildup.Append("\\u");
            buildup.Append(ToHexadecimal((c >> 12) & 0xf));
            buildup.Append(ToHexadecimal((c >> 8) & 0xf));
            buildup.Append(ToHexadecimal((c >> 4) & 0xf));
            buildup.Append(ToHexadecimal(c & 0xf));
        }

        buildup.Append('"');
        return buildup.ToString();
    }
}
