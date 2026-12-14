#pragma once
#include <cstdint>
#include <string>
enum class TokenType
{
    Number,
    Operation, // + ， - ， * ， /
    Function,  // sin cos tan ..
    LParen,    // (
    RParen     // )
};

struct Token
{
    TokenType type;
    double value = 0.0;
    std::string text; // + - * / sin cos
};
