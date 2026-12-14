#include <iostream>
#include <algorithm>
#include "../common/operation_tokenize.hpp"
int main()
{
    try
    {
        auto tokens = Tokenizer("1+3*$$");
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error :" << e.what() << '\n';
    }
    try
    {
        auto tokens = Tokenizer("1+3*1.2.3");
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
    }
    try
    {
        auto tokens = Tokenizer("1+3*4");
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error :" << e.what() << '\n';
    }
}