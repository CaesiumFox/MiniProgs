using CsF.CliCalculator.Util;
using System.Text.RegularExpressions;

namespace CsF.CliCalculator;

internal class Options
{
    private static Options? _instance;

    private static readonly Regex _optionRegex = new(@"^--(\w+)(?:=(\w*))?$", RegexOptions.Compiled | RegexOptions.CultureInvariant);
    public static readonly string VersionNumber = "0.1";

    private bool _optionHelp;
    private bool _optionVersion;
    private bool _optionColor;
    private string _helpString = "";
    private string _versionString = "";

    private Options()
    {
        _optionHelp = false;
        _optionVersion = false;
        _optionColor = true;
        _helpString =
            "CLI interactive calculator\r\n" +
            "Usage:\r\n" +
            "  CLICalculator [OPTION...]\r\n" +
            "\r\n" +
            "      --help     Print help\r\n" +
            "      --version  Print version\r\n" +
            "      --color    Use color (default: true)\r\n";
        _versionString = "CLICalculator " + VersionNumber;
    }

    public static void InitOptions(string[] args)
    {
        _instance = new Options();

        int argPosition = 0;
        foreach (string arg in args)
        {
            argPosition++;

            var match = _optionRegex.Match(arg);

            if (match.Success)
            {
                var keyGroup = match.Groups[1];
                var valueGroup = match.Groups[2];

                string keyStrnig = keyGroup.ToString();
                string? valueStrnig = !valueGroup.Success ? null : valueGroup.ToString();

                if (keyStrnig.Equals("help"))
                {
                    if (valueStrnig == null || valueStrnig.Equals("true"))
                    {
                        _instance._optionHelp = true;
                    }
                    else if (valueStrnig.Equals("false"))
                    {
                        _instance._optionHelp = false;
                    }
                    else
                    {
                        throw new ArgumentException($"Invalid format of argument at position {argPosition}: {Formatting.Quote(arg)}");
                    }
                }
                else if (keyStrnig.Equals("version"))
                {
                    if (valueStrnig == null || valueStrnig.Equals("true"))
                    {
                        _instance._optionVersion = true;
                    }
                    else if (valueStrnig.Equals("false"))
                    {
                        _instance._optionVersion = false;
                    }
                    else
                    {
                        throw new ArgumentException($"Invalid format of argument at position {argPosition}: {Formatting.Quote(arg)}");
                    }
                }
                else if (keyStrnig.Equals("color"))
                {
                    if (valueStrnig == null || valueStrnig.Equals("true"))
                    {
                        _instance._optionColor = true;
                    }
                    else if (valueStrnig.Equals("false"))
                    {
                        _instance._optionColor = false;
                    }
                    else
                    {
                        throw new ArgumentException($"Invalid format of argument at position {argPosition}: {Formatting.Quote(arg)}");
                    }
                }
            }
            else
            {
                throw new ArgumentException($"Invalid argument at position {argPosition}: {Formatting.Quote(arg)}");
            }
        }
    }

    public static Options? GetOptions() => _instance;

    public bool IsHelpRequested { get => _optionHelp; } 
    public bool IsVersionRequested { get => _optionVersion; }
    public bool IsColorEnabled { get => _optionColor; }
    public string HelpText { get => _helpString; }
    public string VersionText { get => _versionString; }
}
