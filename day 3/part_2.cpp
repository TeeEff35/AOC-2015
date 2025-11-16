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
    std::pair<int, int> santa_pos(0,0);
    std::pair<int, int> robo_santa_pos(0,0);
    visited_positions.insert(santa_pos);
    visited_positions.insert(robo_santa_pos);
    bool robo_santa_turn = false;

    
    while (std::getline(input_file, line))
    {
        for (const char& c : line)
        {
            std::pair<int, int>& pos_to_change = robo_santa_turn ? robo_santa_pos : santa_pos;
            switch (c)
            {
                case '>':
                    pos_to_change.first += 1;
                    break;
                case '^':
                    pos_to_change.second += 1;
                    break;
                case '<':
                    pos_to_change.first -= 1;
                    break;
                case 'v':
                    pos_to_change.second -= 1;
                    break;
                default:
                    break;
            }
            visited_positions.insert(pos_to_change);
            robo_santa_turn = !robo_santa_turn;
        }
    }
    

    std::cout << "Answer: " << visited_positions.size() << "\n";

    input_file.close();
    return 0;
}