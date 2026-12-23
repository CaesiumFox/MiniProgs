namespace CsF.CliCalculator.Parse;

public struct Range
{
    public int Position;
    public int Length;

    public Range Sup(Range rhs)
    {
        return new Range
        {
            Position = Math.Min(Position, rhs.Position),
            Length = Math.Max(Position + Length, rhs.Position + rhs.Length) - Math.Min(Position, rhs.Position)
        };
    }
}
