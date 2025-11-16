#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

void parse_dimensions(std::string text_dimensions, std::vector<int>& number_dimensions)
{
    std::string num = "";
    for(const char& c : text_dimensions)
    {
        if (c == 'x')
        {
            number_dimensions.push_back(std::stoi(num));
            num = "";
        }
        else 
        {
            num += c;
        }
    }
    number_dimensions.push_back(std::stoi(num));
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "NO INPUT FILE!\n";
        std::cerr << "Program usage: " << argv[0] << "<PATH TO INPUT FILE>\n";
        exit(1);
    }

    std::fstream input_file(argv[1]);

    if (!input_file.is_open())
    {
        std::cerr << "COULDN'T OPEN INPUT FILE!\n";
        exit(1);
    }

    std::string line;
    size_t total_ribbon = 0;

    while (std::getline (input_file, line))
    {
        std::vector<int> dimensions;
        parse_dimensions(line, dimensions);

        std::sort(dimensions.begin(), dimensions.end(), [](int a, int b)
        {
            return a < b;
        });

        total_ribbon += dimensions[0]*2 + dimensions[1]*2 + dimensions[0] * dimensions[1] * dimensions[2];
    }

    std::cout << "Answer: " << total_ribbon << "\n";

    input_file.close();
    return 0;
}