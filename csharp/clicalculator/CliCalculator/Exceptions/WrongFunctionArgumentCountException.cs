namespace CsF.CliCalculator.Exceptions;

public class WrongFunctionArgumentCountException : CalculatorException
{
    public WrongFunctionArgumentCountException(Parse.Range range, string funcName, int count)
        : base(range, $"At {range.Position}: wrong number of arguments ({count}) provided to function {funcName}")
    { }
}
