namespace CsF.CliCalculator.Util;

internal class Math
{
    public static double RealMod(double x, double y)
    {
        double m = x % y;
        if (m < 0)
        {
            m += System.Math.Abs(y);
        }
        if (double.IsNegative(m) && m == 0.0)
        {
            m = 0.0;
        }
        return m;
    }

    public static double RealDiv(double x, double y)
    {
        double m = RealMod(x, y);
        return System.Math.Round((x - m) / y);
    }
}
