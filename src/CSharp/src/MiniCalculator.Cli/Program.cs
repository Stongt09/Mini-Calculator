using System.Text;
using MiniCalculator.Core;

Console.OutputEncoding = Encoding.UTF8;
MiniCalculator.Core.Utilities.printHeader();

while (true)
{
    Console.Write("> ");
    string? input = Console.ReadLine();

    if (input is null || input is "q" or "quit")
    {
        break;
    }

    if (string.IsNullOrWhiteSpace(input))
    {
        continue;
    }

    try
    {
        var tokens = Tokenizer.Tokenize(input);
        var parser = new Parse(tokens);
        double res = parser.parse();
        Console.WriteLine($"{res:G15}"); //  std::setprecision(15)
    }
    catch (Exception ex)
    {
        Console.Error.WriteLine(ex.Message);
    }
}