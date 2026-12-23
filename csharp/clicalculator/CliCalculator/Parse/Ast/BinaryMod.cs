namespace CsF.CliCalculator.Parse.Ast;

public class BinaryMod(Range range, Range opRange, Node left, Node right) : BinaryOperation(range, opRange, left, right)
{
    protected override double Operation(double left, double right)
    {
        if (right == 0)
        {
            throw new Exceptions.DivisonByZeroException(Range, OpRange.Position);
        }
        return Util.Math.RealMod(left, right);
    }
    protected override string OperationSymbol() => "mod";
}
