using CsF.CliCalculator.Parse;
using System.Text;

namespace CsF.CliCalculator.Exceptions;

public class CalculatorException(Parse.Range range, string message) : Exception(message)
{
    public Parse.Range Range { get; } = range;

    public virtual string RenderPretty(string input, string indent = "")
    {
        bool color = Options.GetOptions()?.IsColorEnabled ?? true;

        StringBuilder buildup = new();
        buildup.Append(indent);
        buildup.Append(input);
        buildup.Append('\n');
        buildup.Append(indent);
        if (color)
        {
            buildup.Append("\e[31m");
        }
        for (int i = 0; i < Range.Position; i++)
        {
            buildup.Append(' ');
        }
        buildup.Append('^');
        for (int i = 1; i < Range.Length; i++)
        {
            buildup.Append('~');
        }
        if (color)
        {
            buildup.Append("\e[m");
        }
        return buildup.ToString();
    }
}
