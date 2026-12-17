using MiniCalculator.Core;
namespace MiniCalculator.Tests;

public class ParserTests
{
    [Theory]
    [InlineData("3*4+7", 17)]
    [InlineData("(6+2)*30-60/4", 225)]
    [InlineData("-5 + 3 * 2", 1)]
    [InlineData("0.1 + 0.2", 0.3)]

    public void Parse_ValidExpression_ReturnsExpectedResult(string expr, double expected)
    {
        var tokens = Tokenizer.Tokenize(expr);
        var parser = new Parse(tokens);

        double actual = parser.parse();

        Assert.Equal(expected, actual, precision: 10);
    }

    [Theory]
    [InlineData("3+4*(")]
    [InlineData("300/0")]
    [InlineData("")]
    [InlineData("1 + 2 )")]
    [InlineData("1.2.3")]
    public void Parse_InvalidExpression_ThrowsArgumentException(string expr)
    {
        Assert.Throws<ArgumentException>(() =>
        {
            var tokens = Tokenizer.Tokenize(expr);
            var parser = new Parse(tokens);
            parser.parse();
        });
    }
}