namespace CsF.CliCalculator.Parse.Ast;

public class BinaryIntDiv(Range range, Range opRange, Node left, Node right) : BinaryOperation(range, opRange, left, right)
{
    protected override double Operation(double left, double right)
    {
        if (right == 0)
        {
            throw new Exceptions.DivisonByZeroException(Range, OpRange.Position);
        }
        return Util.Math.RealDiv(left, right);
    }
    protected override string OperationSymbol() => "div";
}
