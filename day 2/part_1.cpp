#include <iostream>
#include <fstream>
#include <vector>
#include <string>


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
    size_t total_wp = 0;

    while (std::getline (input_file, line))
    {
        std::vector<int> dimensions;
        parse_dimensions(line, dimensions);
        // l, w, h
        // 2*l*w + 2*w*h + 2*h*l
        int d1 = 2*dimensions[0]*dimensions[1];
        int d2 = 2*dimensions[1]*dimensions[2];
        int d3 = 2*dimensions[2]*dimensions[0];
        int smallest = std::min(dimensions[0]*dimensions[1], std::min(dimensions[1]*dimensions[2], dimensions[2]*dimensions[0]));
        total_wp += smallest + d1 + d2 + d3;
    }

    std::cout << "Answer: " << total_wp << "\n";

    input_file.close();
    return 0;
}