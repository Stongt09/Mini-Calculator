using MiniCalculator.Core;
namespace MiniCalculator.Core;

public readonly record struct Token(
    TokenType Type,
    double Value = 0.0,
    string Text = ""
);