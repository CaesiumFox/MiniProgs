using CsF.CliCalculator.Util;

namespace CsF.CliCalculator.Exceptions;

public class UnknownFunctionException : CalculatorException
{
    public UnknownFunctionException(Parse.Range range, string id)
        : base(range, $"At {range.Position}: unknown function: {Formatting.Quote(id)}")
    { }
}
