using CsF.CliCalculator.Exceptions;
using System.Globalization;

namespace CsF.CliCalculator.Parse.Ast;

public class NumberNode(Range range, string num) : Node(range)
{
    public override double Evaluate()
    {
        if (double.TryParse(num, CultureInfo.InvariantCulture, out double value))
        {
            return value;
        }
        throw new ParseNumberException(Range, num);
    }

    public override string ToString() => $"(number {num})";
}
