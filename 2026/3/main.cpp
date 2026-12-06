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
    for (std::size_t j{column + 1}; j < forest_map[row].size(); ++j)
    {
        if (forest_map[row][j])
        {
            std::size_t side{j - column};
            std::size_t target_row{row + side};
            if (target_row >= forest_map.size())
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

std::size_t calculate_distance(const std::pair<std::size_t, std::size_t> &p1, const std::pair<std::size_t, std::size_t> &p2)
{
    auto x_d{static_cast<int>(p2.first) - static_cast<int>(p1.first)};
    auto y_d{static_cast<int>(p2.second) - static_cast<int>(p1.second)};
    return static_cast<std::size_t>(x_d * x_d + y_d * y_d);
}

std::size_t calculate_rotated_squares_from_point(const ForestMap &forest_map, std::size_t row, std::size_t column)
{
    std::vector<std::pair<std::size_t, std::size_t>> candidates{};
    for (std::size_t i{row + 1}; i < forest_map.size(); ++i)
    {
        for (std::size_t j{0}; j < forest_map[row].size(); ++j)
        {
            if (forest_map[i][j])
            {
                candidates.emplace_back(i, j);
            }
        }
    }
    std::size_t squares{0};
    std::pair<std::size_t, std::size_t> p0{row, column};
    for (std::size_t x{0}; x < candidates.size(); ++x)
    {
        auto distance_x_0{calculate_distance(candidates[x], p0)};
        for (std::size_t y{x + 1}; y < candidates.size(); ++y)
        {
            auto distance_y_0{calculate_distance(candidates[y], p0)};
            if (distance_x_0 != distance_y_0)
            {
                continue;
            }
            auto distance_y_x{calculate_distance(candidates[y], candidates[x])};
            if (distance_y_x != (distance_y_0 + distance_x_0))
            {
                continue;
            }
            for (std::size_t z{y + 1}; z < candidates.size(); ++z)
            {
                auto distance_z_y{calculate_distance(candidates[z], candidates[y])};
                if (distance_z_y != distance_y_0)
                {
                    continue;
                }
                auto distance_z_x{calculate_distance(candidates[z], candidates[x])};
                if (distance_z_x == distance_z_y)
                {
                    ++squares;
                }
            }
        }
    }
    return squares;
}

std::size_t calculate_squares_sum(const ForestMap &forest_map, const bool include_rotated = true)
{
    std::size_t squares_sum{0};
    auto map_size{forest_map.size()};
    for (std::size_t row{0}; row < map_size; ++row)
    {
        const std::vector<std::uint8_t> &row_map{forest_map[row]};
        auto map_row_size{row_map.size()};
        for (std::size_t column{0}; column < map_row_size; ++column)
        {
            if (row_map[column])
            {
                squares_sum += calculate_squares_from_point(forest_map, row, column);
                if (!include_rotated)
                {
                    squares_sum += calculate_rotated_squares_from_point(forest_map, row, column);
                }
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

    auto start_aligned{std::chrono::steady_clock::now()};
    auto forest_map_aligned{read_forest_map(ifs)};
    auto grid_aligned_squares{calculate_squares_sum(forest_map_aligned)};
    auto elapsed_aligned{std::chrono::steady_clock::now() - start_aligned};
    std::cout << "Answer part I is: '" << grid_aligned_squares << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_aligned).count() << " ms. \n";

    // rewind input file to be parsed for part II
    ifs.clear();
    ifs.seekg(0);

    auto start{std::chrono::steady_clock::now()};
    auto forest_map{read_forest_map(ifs)};
    auto squares{calculate_squares_sum(forest_map, false)};
    auto elapsed{std::chrono::steady_clock::now() - start};
    std::cout << "Answer part II is: '" << squares << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed).count() << " ms. \n";
    return 0;
}
