using CsF.CliCalculator.Util;

namespace CsF.CliCalculator.Exceptions;

public class UnexpectedException : CalculatorException
{
    public UnexpectedException(Parse.Range range, string actual, params Parse.TokenCategory[] expected)
        : base(range, $"At {range.Position}: expected {Formatting.OrList(expected)}, but got {Formatting.Quote(actual)}")
    { }
}
