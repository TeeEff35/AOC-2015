#include <iostream>
#include <fstream>
#include <set>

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
    std::set<std::pair<int, int>> visited_positions;
    std::pair new_pos(0,0);
    visited_positions.insert(new_pos);

    while (std::getline(input_file, line))
    {
        for (const char& c : line)
        {
            switch (c)
            {
                case '>':
                    new_pos.first++;
                    break;
                case '^':
                    new_pos.second++;
                    break;
                case '<':
                    new_pos.first--;
                    break;
                case 'v':
                    new_pos.second--;
                    break;
                default:
                    break;
            }
            visited_positions.insert(new_pos);
        }
    }

    std::cout << "Answer: " << visited_positions.size() << "\n";

    input_file.close();
    return 0;
}