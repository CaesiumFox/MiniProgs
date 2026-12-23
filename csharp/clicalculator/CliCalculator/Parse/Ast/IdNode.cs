using CsF.CliCalculator.Exceptions;

namespace CsF.CliCalculator.Parse.Ast;

public class IdNode(Range range, string id) : Node(range)
{
    public override double Evaluate()
    {
        if (MathRepository.Constants.TryGetValue(id, out var value))
        {
            return value;
        }
        throw new UnknownIdException(Range, id);
    }

    public override string ToString() => $"(id {id})";
}
