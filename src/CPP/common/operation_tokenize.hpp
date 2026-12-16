#pragma once
#include "operation_struct.hpp"
#include <vector>
#include <stdexcept>
constexpr char ADD = '+';
constexpr char SUB = '-';
constexpr char MUL = '*';
constexpr char DIV = '/';
inline double StringToNumberDependency(uint32_t Leftptr, uint32_t Rightptr, const std::string &input)
{
    double res = 0.0;
    uint32_t idx = Leftptr;
    if (idx < Rightptr && input[idx] == '-')
    {
        ++idx;
    }
    for (; idx < Rightptr; idx++)
    {
        res = res * 10 + (input[idx] - '0');
    }
    return res;
}
inline double StringToNumber(uint32_t Leftptr, uint32_t Rightptr, const std::string &input)
{
    double res = 0.0;
    bool isNegtive = false;
    if (input[Leftptr] == '-')
    {
        isNegtive = true;
    }
    res = StringToNumberDependency(Leftptr, Rightptr, input);
    if (isNegtive)
    {
        res = res * -1;
    }
    return res;
}

inline double StringToDoubleNumber(uint32_t Leftptr, uint32_t Rightptr, const std::string &input)
{
    uint32_t mid = Leftptr;
    bool isNegtive = false;
    for (; mid < Rightptr && input[mid] != '.'; mid++)
        ;
    if (input[Leftptr] == '-')
    {
        isNegtive = true;
    }
    uint32_t doublePtr = mid + 1;
    double integerNum = StringToNumberDependency(Leftptr, mid, input);
    double doubleNum = StringToNumberDependency(doublePtr, Rightptr, input);
    uint32_t doubleDigits = Rightptr - (mid + 1);
    for (uint32_t i = 0; i < doubleDigits; i++)
    {
        doubleNum /= 10;
    }
    double res = integerNum + doubleNum;
    if (isNegtive)
    {
        res = res * -1;
    }
    return res;
}
inline std::vector<Token> Tokenizer(const std::string &input)
{
    std::vector<Token> tokens;
    uint32_t length = input.length();
    uint32_t left = 0;
    while (left < length)
    {
        char ch = input[left];
        if (ch == ' ' || ch == '\t')
        {
            left++;
        }
        else if ((ch >= '0' && ch <= '9') || ch == '.')
        {
            uint32_t right;
            bool containDot = false;
            right = left;
            while (right < length && ((input[right] >= '0' && input[right] <= '9') || input[right] == '.'))
            {
                if (input[right] == '.')
                {
                    if (containDot)
                    {
                        throw std::invalid_argument("Invalid number: multiple decimal points");
                    }

                    containDot = true;
                }
                right++;
            }
            double currentCastNumber;
            if (containDot)
            {
                currentCastNumber = StringToDoubleNumber(left, right, input);
            }
            else
            {
                currentCastNumber = StringToNumber(left, right, input);
            }
            left = right;
            tokens.push_back(Token{TokenType::Number, currentCastNumber});
        }
        else if (ch == ADD || ch == SUB || ch == MUL || ch == DIV)
        {
            if (ch == ADD)
            {
                tokens.push_back(Token{TokenType::Operation, 0.0, "+"});
            }
            else if (ch == SUB)
            {
                tokens.push_back(Token{TokenType::Operation, 0.0, "-"});
            }
            else if (ch == MUL)
            {
                tokens.push_back(Token{TokenType::Operation, 0.0, "*"});
            }
            else
            {
                tokens.push_back(Token{TokenType::Operation, 0.0, "/"});
            }
            left++;
        }
        else if (ch == '(' || ch == ')')
        {
            if (ch == '(')
            {
                tokens.push_back(Token{TokenType::LParen, 0.0, "("});
            }
            else
            {
                tokens.push_back(Token{TokenType::RParen, 0.0, ")"});
            }
            left++;
        }
        else
        {
            throw std::invalid_argument(std::string("Unexpected character: '") + ch + "'");
        }
    }

    return tokens;
}