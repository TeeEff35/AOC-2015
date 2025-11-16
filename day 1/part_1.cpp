#include <iostream>
#include <fstream>
#include <vector>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "NO INPUT FILE!\n";
        std::cerr << "Program usage: " << argv[0] << " <PATH TO INPUT FILE>\n";
        exit(1);
    }

    std::fstream input_file(argv[1]);

    if (!input_file.is_open())
    {
        std::cerr << "COULDN'T OPEN INPUT FILE!\n";
        exit(1);
    }

    std::string line;
    int floor = 0;

    while (std::getline (input_file, line)) {
        for (const char& c : line)
        {
            floor = c == '(' ? floor + 1 : floor - 1;        
        }
    }

    std::cout << "Answer: " << floor << "\n";
    input_file.close();
    return 0;
}