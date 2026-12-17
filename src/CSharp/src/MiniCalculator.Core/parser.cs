using System.Numerics;
using MiniCalculator.Core;
namespace MiniCalculator.Core;

public class Parse
{
    private readonly List<Token> _tokens;
    private int _pos = 0;

    public Parse(List<Token> inputs)
    {
        ArgumentNullException.ThrowIfNull(inputs);
        _tokens = inputs;
    }
    private bool isAtEnd()
    {
        return _pos >= _tokens.Count();
    }
    private Token peek()
    {
        return _tokens[_pos];
    }

    private Token advance()
    {
        Token currentVal = _tokens[_pos];
        _pos++;
        return currentVal;
    }
    private double parseExpr()
    {
        double accum = parseTerm();
        while (!isAtEnd() && peek().Type is TokenType.Operation && (peek().Text == "+" || peek().Text == "-"))
        {
            string _op = advance().Text;
            double right_ = parseTerm();// let the pointer jumpt to next +/-, when executing this function, the _pos pointer would jumpt ot next +/-
            if (_op == "+")
            {
                accum += right_;
            }
            else if (_op == "-")
            {
                accum -= right_;
            }
        }
        return accum;
    }
    private double parseTerm()
    {

        double accum = parseUnary();
        while (!isAtEnd() && peek().Type is TokenType.Operation && (peek().Text == "*" || peek().Text == "/"))
        {
            string _op = advance().Text;
            double right_ = parseUnary();// same as + or -
            if (_op == "*")
            {
                accum *= right_;
            }
            else if (_op == "/")
            {
                if (right_ == 0.0)
                {
                    throw new ArgumentException("Divided by zero!");
                }
                accum /= right_;
            }
        }
        return accum;
    }
    private double parseUnary()
    {
        if (!isAtEnd() && peek().Type is TokenType.Operation && (peek().Text == "-" || peek().Text == "+"))
        {
            string op_ = advance().Text;
            double val = parseUnary();
            if (op_ == "-")
            {
                return -1 * val;
            }
            else
            {
                return val;
            }
        }
        return parsePrimary();//if operator dose not contain -,no to primary
    }
    private double parsePrimary()
    {
        if (isAtEnd())
        {
            throw new ArgumentException("Out of Bounds.");
        }
        Token tok_ = peek();
        if (tok_.Type is TokenType.Number)
        {
            return advance().Value;
        }
        else if (tok_.Type is TokenType.LParen)
        {
            advance();// remove (
            double val = parseExpr();
            //check )
            if (isAtEnd() || peek().Type is not TokenType.RParen)
            {
                throw new ArgumentException("Incomplete expresson!");
            }
            advance();
            return val;
        }
        else
        {
            throw new ArgumentException("Unexpected expression!");
        }
    }

    public double parse()
    {
        ArgumentNullException.ThrowIfNull(_tokens);
        double result = parseExpr();

        if (!isAtEnd())
        {
            throw new ArgumentException("Contains Illegal Tokens!");
        }
        return result;
    }
}