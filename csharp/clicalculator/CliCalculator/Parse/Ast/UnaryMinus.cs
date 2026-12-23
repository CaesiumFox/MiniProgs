namespace CsF.CliCalculator.Parse.Ast;

public class UnaryMinus(Range range, Node subExpr) : UnaryOperation(range, subExpr)
{
    protected override double Operation(double value) => -value;
    protected override string OperationSymbol() => "-";
}
