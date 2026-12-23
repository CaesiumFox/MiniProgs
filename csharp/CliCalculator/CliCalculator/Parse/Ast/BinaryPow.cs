namespace CsF.CliCalculator.Parse.Ast;

public class BinaryPow(Range range, Range opRange, Node left, Node right) : BinaryOperation(range, opRange, left, right)
{
    protected override double Operation(double left, double right) => Math.Pow(left, right);
    protected override string OperationSymbol() => "^";
}
