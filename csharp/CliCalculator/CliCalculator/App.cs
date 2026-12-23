using CsF.CliCalculator.Exceptions;
using CsF.CliCalculator.Parse;
using System.Globalization;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace CsF.CliCalculator;

class App
{
    static int Main(string[] args)
    {
        Options.InitOptions(args);
        var options = Options.GetOptions();

        if (options?.IsHelpRequested ?? false)
        {
            Console.WriteLine(options?.HelpText ?? "");
            return 0;
        }

        if (options?.IsVersionRequested ?? false)
        {
            Console.WriteLine(options?.VersionText ?? "");
            return 0;
        }

        bool color = options?.IsColorEnabled ?? true;

        while(Console.ReadLine() is string line)
        {
            if (string.IsNullOrWhiteSpace(line))
            {
                continue;
            }

            Parser parser = new(line);

            try
            {
                var tree = parser.Parse();
                double result = tree.Evaluate();
                Console.WriteLine(result.ToString(CultureInfo.InvariantCulture));
            }
            catch (CalculatorException e)
            {
                if (color)
                {
                    Console.Error.WriteLine("\e[31mError\e[m: " + e.Message);
                    Console.Error.WriteLine(e.RenderPretty(line, "\e[33m|\e[m "));
                }
                else
                {
                    Console.Error.WriteLine("Error: " + e.Message);
                    Console.Error.WriteLine(e.RenderPretty(line, "| "));
                }
            }
            catch (Exception e)
            {
                if (color)
                {
                    Console.Error.WriteLine("\e[31mError\e[m: " + e.Message);
                }
                else
                {
                    Console.Error.WriteLine("Error: " + e.Message);
                }
            }
        }

        return 0;
    }
}
