using CsF.CliCalculator.Exceptions;
using System.Collections.Frozen;

namespace CsF.CliCalculator;

internal class MathRepository
{
    private static void AssureArgCount(Parse.Range range, string funcName, int expectedArgCount, IReadOnlyList<double> args)
    {
        if (args.Count != expectedArgCount)
        {
            throw new WrongFunctionArgumentCountException(range, funcName, expectedArgCount);
        }
    }

    public static readonly FrozenDictionary<string, double> Constants = new Dictionary<string, double>()
    {
        ["e"] = System.Math.E,
        ["phi"] = (1.0 + System.Math.Sqrt(5.0)) / 2.0,
        ["pi"] = System.Math.PI,
    }.ToFrozenDictionary();

    public static readonly FrozenDictionary<string, Func<Parse.Range, IReadOnlyList<double>, double>> Functions = new Dictionary<string, Func<Parse.Range, IReadOnlyList<double>, double>>
    {
        ["sin"] = (range, args) =>
        {
            AssureArgCount(range, "sin", 1, args);
            return Math.Sin(args[0]);
        },
        ["cos"] = (range, args) =>
        {
            AssureArgCount(range, "cos", 1, args);
            return Math.Cos(args[0]);
        },
        ["tan"] = (range, args) =>
        {
            AssureArgCount(range, "tan", 1, args);
            return Math.Tan(args[0]);
        },
        ["asin"] = (range, args) =>
        {
            AssureArgCount(range, "asin", 1, args);
            return Math.Asin(args[0]);
        },
        ["acos"] = (range, args) =>
        {
            AssureArgCount(range, "acos", 1, args);
            return Math.Acos(args[0]);
        },
        ["atan"] = (range, args) =>
        {
            AssureArgCount(range, "atan", 1, args);
            return Math.Atan(args[0]);
        },
        ["sinh"] = (range, args) =>
        {
            AssureArgCount(range, "sinh", 1, args);
            return Math.Sinh(args[0]);
        },
        ["cosh"] = (range, args) =>
        {
            AssureArgCount(range, "cosh", 1, args);
            return Math.Cosh(args[0]);
        },
        ["tanh"] = (range, args) =>
        {
            AssureArgCount(range, "tanh", 1, args);
            return Math.Tanh(args[0]);
        },
        ["asinh"] = (range, args) =>
        {
            AssureArgCount(range, "asinh", 1, args);
            return Math.Asinh(args[0]);
        },
        ["acosh"] = (range, args) =>
        {
            AssureArgCount(range, "acosh", 1, args);
            return Math.Acosh(args[0]);
        },
        ["atanh"] = (range, args) =>
        {
            AssureArgCount(range, "atanh", 1, args);
            return Math.Atanh(args[0]);
        },
        ["sqrt"] = (range, args) =>
        {
            AssureArgCount(range, "sqrt", 1, args);
            return Math.Sqrt(args[0]);
        },
        ["cbrt"] = (range, args) =>
        {
            AssureArgCount(range, "cbrt", 1, args);
            return Math.Cbrt(args[0]);
        },
        ["log"] = (range, args) =>
        {
            AssureArgCount(range, "log", 2, args);
            return Math.Log(args[1]) / Math.Log(args[0]);
        },
        ["ln"] = (range, args) =>
        {
            AssureArgCount(range, "ln", 1, args);
            return Math.Log(args[0]);
        },
        ["lg"] = (range, args) =>
        {
            AssureArgCount(range, "lg", 1, args);
            return Math.Log10(args[0]);
        },
        ["lb"] = (range, args) =>
        {
            AssureArgCount(range, "lb", 1, args);
            return Math.Log2(args[0]);
        },
    }.ToFrozenDictionary();
}
