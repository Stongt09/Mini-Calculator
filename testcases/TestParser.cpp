#include <iostream>
#include "../common/operation_parser.hpp"
#include "../common/operation_tokenize.hpp"
int main()
{
    std::vector<std::string> inputs = {"3*4 + 5", "(6+2)*30-60/4", "3+4*(", "300/0", ""};
    for (int i = 0; i < inputs.size(); i++)
    {
        try
        {
            auto token = Tokenizer(inputs[i]);
            parser analysis(token);
            double res = analysis.parse();
            std::cout << res << "\n";
        }
        catch (const std::exception &e)
        {
            std::cout << "Caught error: " << e.what() << "\n";
        }
    }

    return 0;
}
