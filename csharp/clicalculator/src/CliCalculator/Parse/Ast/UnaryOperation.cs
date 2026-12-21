namespace CsF.CliCalculator.Parse.Ast;

public abstract class UnaryOperation(Range range, Node subExpr) : Node(range)
{
    public override double Evaluate() => Operation(subExpr.Evaluate());
    public override string ToString() => $"({OperationSymbol()} {subExpr})";
    protected abstract double Operation(double value);
    protected virtual string OperationSymbol() => "unary";
}
