// Recursive Descent Parsing
#pragma once
#include "operation_struct.hpp"
#include <vector>
#include <stdexcept>
class parser
{
private:
    std::vector<Token> tokens;
    uint32_t position = 0;

private:
    double parseExpr() // Process +/-
    {
        double left = parseTerm();
        while (!isAtEnd() && peek().type == TokenType::Operation && (peek().text == "+" || peek().text == "-"))
        {
            std::string op_ = advance().text;
            double right_ = parseTerm(); // let the pointer jumpt to next +/-, when executing this function, the _pos pointer would jumpt ot next +/-
            if (op_ == "+")
            {
                left += right_;
            }
            else if (op_ == "-")
            {
                left -= right_;
            }
        }
        return left;
    }
    double parseTerm() // Process * /
    {
        double left_ = parseUnary();
        while (!isAtEnd() && peek().type == TokenType::Operation && (peek().text == "*" || peek().text == "/"))
        {
            std::string op_ = advance().text;
            double right_ = parseUnary();
            if (op_ == "*")
            {
                left_ *= right_;
            }
            else if (op_ == "/")
            {
                if (right_ == 0.0)
                {
                    throw std::runtime_error("Division by zero");
                }
                left_ /= right_;
            }
        }
        return left_;
    }
    double parseUnary() // Process +,/
    {
        if (!isAtEnd() && peek().type == TokenType::Operation && (peek().text == "+" || peek().text == "-"))
        {
            std::string op_ = advance().text;
            double val = parseUnary();
            if (op_ == "-")
            {
                return -val;
            }
            else
                return val;
        }
        return parsePrimary();
    }
    double parsePrimary() // Process Parens and numbers
    {
        if (isAtEnd())
            throw std::runtime_error("Unexpected end of expression");
        Token tok_ = peek();
        if (tok_.type == TokenType::Number)
        {
            return advance().value;
        }
        else if (tok_.type == TokenType::LParen)
        {
            advance(); // Consume "("
            double val = parseExpr();
            if (isAtEnd() || peek().type != TokenType::RParen)
            {
                throw std::runtime_error("Invalid expressions.");
            }
            advance(); // Consume ")"
            return val;
        }
        else
        {
            throw std::runtime_error("Unexpected token: " + tok_.text);
        }
    }

public:
    parser(const std::vector<Token> &input)
    {
        tokens = input;
    }

    bool isAtEnd()
    {
        return position >= tokens.size();
    }

    Token peek()
    {
        return tokens[position];
    }

    Token advance()
    {
        Token currentToken = tokens[position];
        position++;
        return currentToken;
    }

public:
    double parse()
    {
        if (tokens.empty())
        {
            throw std::runtime_error("Token is empty!");
        }
        double result = parseExpr();
        if (!isAtEnd())
        {
            throw std::runtime_error("Illegal Token: " + peek().text);
        }
        return result;
    }
};
