using CsF.CliCalculator.Parse;
using System.Text;

namespace CsF.CliCalculator.Exceptions;

public class DivisonByZeroException : CalculatorException
{
    public DivisonByZeroException(Parse.Range range, int slashPosition)
        : base(range, $"At {slashPosition}: division by zero")
    {
        _slashPosition = slashPosition;
    }

    private readonly int _slashPosition;

    public override string RenderPretty(string input, string indent = "")
    {
        bool color = Options.GetOptions()?.IsColorEnabled ?? true;

        StringBuilder buildup = new();
        buildup.Append(indent);
        buildup.Append(input);
        buildup.Append('\n');
        buildup.Append(indent);

        int linePosition = 0;
        if (color)
        {
            buildup.Append("\e[31m");
        }

        for (int i = 0; i < Range.Position; i++, linePosition++)
        {
            if (linePosition == _slashPosition)
            {
                buildup.Append('^');
            }
            else
            {
                buildup.Append(' ');
            }
        }
        for (int i = 0; i < Range.Length; i++, linePosition++)
        {
            if (linePosition == _slashPosition)
            {
                buildup.Append('^');
            }
            else
            {
                buildup.Append('~');
            }
        }
        if (color)
        {
            buildup.Append("\e[m");
        }
        return buildup.ToString();
    }
}
