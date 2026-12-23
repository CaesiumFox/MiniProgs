namespace CsF.CliCalculator.Exceptions;

public class ArithmeticException : CalculatorException
{
    public ArithmeticException(Parse.Range range, string funcName)
        : base(range, $"At {range.Position}: function {funcName} failed")
    { }
}
