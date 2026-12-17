using System.Diagnostics.Tracing;
using System.Globalization;
using MiniCalculator.Core;
namespace MiniCalculator.Core;

public static class Tokenizer
{
    public static List<Token> Tokenize(string input)
    {
        ArgumentNullException.ThrowIfNull(input);

        var tokens = new List<Token>();//Empty
        int left = 0;
        while (left < input.Length)
        {
            char ch = input[left];
            if (char.IsWhiteSpace(ch))
            {
                left++;
                continue;
            }
            else if (char.IsAsciiDigit(ch) || ch == '.')
            {
                int right = left;
                bool containDot = false;
                while (right < input.Length && (char.IsAsciiDigit(input[right]) || input[right] == '.'))
                {
                    if (input[right] == '.')
                    {
                        if (containDot)
                        {
                            throw new ArgumentException("Invalid number: multiple decimal points");
                        }
                        containDot = true;
                    }
                    right++;
                }
                //ASCII 2 double
                ReadOnlySpan<char> numberSlices = input.AsSpan(left, right - left);
                if (!double.TryParse(numberSlices, CultureInfo.InvariantCulture, out double value))//InvariantCulture means standard english format
                {
                    throw new ArgumentException($"Invalid number : {numberSlices}");
                }
                tokens.Add(new Token(TokenType.Number, Value: value, Text: ""));
                left = right;
            }
            else if (ch is '+' or '-' or '*' or '/')
            {
                tokens.Add(new Token(TokenType.Operation, Value: 0.0, Text: ch.ToString()));
                left++;
            }
            else if (ch == '(')
            {
                tokens.Add(new Token(TokenType.LParen, Value: 0.0, Text: ch.ToString()));
                left++;
            }
            else if (ch == ')')
            {
                tokens.Add(new Token(TokenType.RParen, Value: 0.0, Text: ch.ToString()));
                left++;
            }
            else
            {
                throw new ArgumentException($"Unexpected character : {ch}");
            }
        }

        return tokens;
    }
}
