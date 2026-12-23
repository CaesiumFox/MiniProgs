namespace CsF.CliCalculator.Parse.Ast;

public abstract class BinaryOperation(Range range, Range opRange, Node left, Node right) : Node(range)
{
    public Range OpRange { get => opRange; }
    public override double Evaluate() => Operation(left.Evaluate(), right.Evaluate());
    public override string ToString() => $"({left} {OperationSymbol()} {right})";
    protected abstract double Operation(double left, double right);
    protected virtual string OperationSymbol() => "binary";
}
