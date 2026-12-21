namespace CsF.CliCalculator.Parse.Ast;

public abstract class Node(Range range)
{
    public Range Range { get => range; }
    public abstract double Evaluate();
    public override string ToString() => "(node)";
}
