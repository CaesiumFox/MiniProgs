using CsF.CliCalculator.Util;

namespace CsF.CliCalculator.Exceptions;

public class ParseNumberException : CalculatorException
{
    public ParseNumberException(Parse.Range range, string num)
        : base(range, $"At {range.Position}: failed to parse number: {Formatting.Quote(num)}")
    { }
}
