namespace CsF.CliCalculator;

internal class Options
{
    private static Options? _instance;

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
        // TODO: parse options
    }

    public static Options? GetOptions() => _instance;

    public bool IsHelpRequested { get => _optionHelp; } 
    public bool IsVersionRequested { get => _optionVersion; }
    public bool IsColorEnabled { get => _optionColor; }
    public string HelpText { get => _helpString; }
    public string VersionText { get => _versionString; }
}
