#include <algorithm>
#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <string_view>
#include <vector>

std::vector<std::string> read_barcodes(std::ifstream &ifs)
{
    std::vector<std::string> barcodes;
    std::string barcode;
    while (ifs >> barcode)
    {
        barcodes.push_back(barcode);
    }
    return barcodes;
}

std::string read_barcode(std::ifstream &ifs)
{
    std::string barcode;
    std::string str_input;
    while (ifs >> str_input)
    {
        barcode += str_input;
    }
    return barcode;
}

std::size_t count_min_reproduction_instructions(std::string_view barcode)
{
    std::vector<std::size_t> positions{};
    for (std::size_t i{}; i < barcode.length(); ++i)
    {
        if (barcode[i] != '?')
        {
            positions.push_back(i);
        }
    }

    std::set<std::size_t> distances{};
    for (auto pos1 : positions)
    {
        for (auto pos2 : positions)
        {
            if (pos2 <= pos1)
            {
                continue;
            }
            auto distance{pos2 - pos1};
            if (distance > 0 && barcode[pos2] != barcode[pos1])
            {
                distances.insert(distance);
            }
        }
    }
    for (std::size_t period{1}; period < barcode.length(); ++period)
    {
        auto collision_distance{std::find_if(distances.begin(), distances.end(), [period](std::size_t distance)
                                             { return distance % period == 0; })};
        if (collision_distance == distances.end())
        {
            return period;
        }
    }
    return barcode.length();
}

std::size_t count_min_reproduction_instructions(const std::vector<std::string> &barcodes)
{
    std::size_t sum{};
    for (const auto &barcode : barcodes)
    {
        sum += count_min_reproduction_instructions(barcode);
    }
    return sum;
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_min{std::chrono::steady_clock::now()};
    auto barcodes{read_barcodes(ifs)};
    auto min_reproduction_instructions{count_min_reproduction_instructions(barcodes)};
    auto elapsed_min{std::chrono::steady_clock::now() - start_min};
    std::cout << "Answer part I is: '" << min_reproduction_instructions << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_min).count() << " ms. \n";

    ifs.clear();
    ifs.seekg(0);

    auto start_long{std::chrono::steady_clock::now()};
    auto barcode{read_barcode(ifs)};
    auto min_reproduction_instructions_long{count_min_reproduction_instructions(barcode)};
    auto elapsed_long{std::chrono::steady_clock::now() - start_long};
    std::cout << "Answer part II is: '" << min_reproduction_instructions_long << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_long).count() << " ms. \n";
    return 0;
}
