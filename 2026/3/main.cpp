#include <algorithm>
#include <bitset>
#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr char tree{'#'};

// Optimization opportunity:
// could flatten the vector to get rid of the indirections and overhead on allocations.
// That would make code very sophisticated and hard to maintain if variable line width input is received.
std::vector<std::vector<bool>> read_forest_map(std::ifstream &ifs)
{
    std::string row{};
    ifs >> row;
    const std::size_t row_width{row.length()};
    std::vector<std::vector<bool>> map{};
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
                map[idx][i] = true;
            }
        }
        ++idx;
    }
    return map;
}

// #.#.#
// .....
// #.#.#
// .....
// #.#.#
// idx {0} => <#>.#.#
// look for all distances horizontally, write them down
// #.#.# => 2 4
// look for all distances vertically, write them down
// #
// .
// #
// .
// #
// => 2 4
// select all matching distances (2, 4), (2, 4) and check for closing tree:
//   map[2][2] == '#' => ++squares
//   map[4][4] == '#' => ++squares
// ++idx

std::size_t calculate_squares(const std::vector<std::vector<bool>> &forest_map)
{
    std::size_t squares{0};
    for (std::size_t i{0}; i < forest_map.size(); ++i)
    {
        // std::size_t {offset};
        // here should make while (std::find(forest_map[i].begin() + offset, forest_map[i].end(), true) != forest_map[i].end())
        // or this loop:
        auto end{forest_map[i].end()};
        for (auto it = std::find(forest_map[i].begin(), end, true);
             it != end;
             it = std::find(std::next(it), end, true))
        {
            std::vector<std::size_t> sides{};
            if (it == forest_map[i].end())
            { // no trees found
                continue;
            }
            auto base_idx{static_cast<size_t>(it - forest_map[i].begin())};
            for (std::size_t j{base_idx + 1}; j < forest_map[i].size(); ++j)
            {
                if (forest_map[i][j])
                {
                    sides.push_back(j - base_idx);
                }
            }
            for (auto side : sides)
            {
                std::size_t target_row{i + side};
                if (target_row >= forest_map.size())
                {
                    continue;
                }
                std::size_t target_column{base_idx + side};
                if (target_column >= forest_map[target_row].size())
                {
                    continue;
                }
                if (forest_map[target_row][base_idx] && forest_map[target_row][target_column])
                {
                    ++squares;
                }
            }
        }
    }

    return squares;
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
    auto answer{calculate_squares(forest_map)};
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
