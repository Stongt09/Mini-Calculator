#include <iostream>
#include "common/operation_parser.hpp"
#include "common/operation_tokenize.hpp"
#include "assets/uti.cpp"
#include <iomanip>
int main()
{
    printHeader();
    std::string input;
    while (true)
    {
        std::cout << ">";
        if (!std::getline(std::cin, input))
        {
            break;
        }
        if (input == "q" || input == "quit")
        {
            break;
        }
        if (input.empty())
        {
            continue;
        }
        try
        {
            auto token = Tokenizer(input);
            parser analysis(token);
            double res = analysis.parse();
            std::cout << std::setprecision(15) << res << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    return 0;
}