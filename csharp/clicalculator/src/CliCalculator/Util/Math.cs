namespace CsF.CliCalculator.Util;

internal class Math
{
    public static double RealMod(double x, double y) {
        double m = x % y;
        if (m < 0) m += System.Math.Abs(y);
        return m;
    }

    public static double RealDiv(double x, double y)
    {
        double m = RealMod(x, y);
        return System.Math.Round((x - m) / y);
    }
}
