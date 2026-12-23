using CsF.CliCalculator.Exceptions;
using System.Text;

namespace CsF.CliCalculator.Parse.Ast;

public class Function(Range range, string name, List<Node> args) : Node(range)
{
    public override double Evaluate()
    {
        List<double> argValues = new();
        foreach (Node arg in args)
        {
            argValues.Add(arg.Evaluate());
        }

        if (MathRepository.Functions.TryGetValue(name, out var function))
        {
            return function(Range, argValues);
        }
        throw new UnknownFunctionException(Range, name);
    }

    public override string ToString()
    {
        StringBuilder result = new();
        result.Append("(func ");
        result.Append(name);

        if (args.Count == 0)
        {
            result.Append("())");
            return result.ToString();
        }

        result.Append('(');
        result.Append(args[0].ToString());

        int argsCount = args.Count;

        for (int i = 1; i < argsCount; i++)
        {
            result.Append(", ");
            result.Append(args[i].ToString());
        }

        result.Append("))");

        return result.ToString();
    }
}
