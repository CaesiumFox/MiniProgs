using CsF.CliCalculator.Util;

namespace CsF.CliCalculator.Exceptions;

public class UnknownIdException : CalculatorException
{
    public UnknownIdException(Parse.Range range, string id)
        : base(range, $"At {range.Position}: unknown id: {Formatting.Quote(id)}")
    { }
}
