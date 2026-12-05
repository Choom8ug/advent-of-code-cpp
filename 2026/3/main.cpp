#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr char tree{'#'};

using ForestMap = std::vector<std::vector<std::uint8_t>>;

// Optimization opportunity:
// could flatten the vector to get rid of the indirections and overhead on allocations.
// That would make code very sophisticated and hard to maintain if variable line width input is received.
ForestMap read_forest_map(std::ifstream &ifs)
{
    std::string row{};
    ifs >> row;
    auto row_width{row.length()};
    ForestMap map{};
    map.emplace_back(row_width);
    for (std::size_t i{0}; i < row_width; ++i)
    {
        if (row[i] == tree)
        {
            map[0][i] = true;
        }
    }
    std::size_t idx{1};
    while (ifs >> row)
    {
        map.emplace_back(row_width);
        for (std::size_t i{0}; i < row_width; ++i)
        {
            if (row[i] == tree)
            {
                map[idx][i] = 1;
            }
        }
        ++idx;
    }
    return map;
}

std::size_t calculate_squares_from_point(const ForestMap &forest_map, std::size_t row, std::size_t column)
{
    std::size_t squares{0};
    auto map_size{forest_map.size()};
    auto map_row_size{forest_map[row].size()};
    for (std::size_t j{column + 1}; j < map_row_size; ++j)
    {
        if (forest_map[row][j])
        {
            std::size_t side{j - column};
            std::size_t target_row{row + side};
            if (target_row >= map_size)
            {
                return squares;
            }
            std::size_t target_column{column + side};
            if (forest_map[target_row][column] && forest_map[target_row][target_column])
            {
                ++squares;
            }
        }
    }
    return squares;
}

std::size_t calculate_squares_sum(const ForestMap &forest_map)
{
    std::size_t squares_sum{0};
    auto map_size{forest_map.size()};
    for (std::size_t row{0}; row < map_size; ++row)
    {
        auto row_map{forest_map[row]};
        auto map_row_size{row_map.size()};
        for (std::size_t column{0}; column < map_row_size; ++column)
        {
            if (row_map[column])
            {
                squares_sum += calculate_squares_from_point(forest_map, row, column);
            }
        }
    }

    return squares_sum;
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start{std::chrono::steady_clock::now()};
    auto forest_map{read_forest_map(ifs)};
    auto answer{calculate_squares_sum(forest_map)};
    auto elapsed{std::chrono::steady_clock::now() - start};
    std::cout << "Answer part I is: '" << answer << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed).count() << " ms. \n";

    // // rewind input file to be parsed for part II
    // ifs.clear();
    // ifs.seekg(0);

    // auto start_least{std::chrono::steady_clock::now()};
    // auto id_map_least{count_ids(ifs)};
    // auto answer_least{multiply_common(id_map_least, false)};
    // auto elapsed_least{std::chrono::steady_clock::now() - start_least};
    // std::cout << "Answer part II is: '" << answer_least << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_least).count() << " ms. \n";
    return 0;
}
