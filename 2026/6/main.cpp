#include <array>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>

constexpr int max_node_edges{4};
constexpr int max_corner_node_edges{2};
constexpr int square_corners_count{4};

struct GridNode
{
    std::array<int, max_node_edges> edges{};
    std::uint8_t edge_count{};
    bool used{}; // could be separated in separate DS for more clear representation
};

// could be replaced with std::vector<int> assuming input dense IDs distribution
using GridMap = std::unordered_map<int, GridNode>;

// Collects all row nodes and creates bidirectional map entries
GridMap scan_lights_grid(std::ifstream &ifs)
{
    GridMap lights_grid{};

    std::string grid_row;
    while (ifs >> grid_row)
    {
        auto dash{std::find(grid_row.begin(), grid_row.end(), '-')};
        auto dash_distance{static_cast<std::size_t>(std::distance(grid_row.begin(), dash))};
        auto value{std::stoi(grid_row.substr(0, dash_distance))};

        auto &grid{lights_grid[value]};

        constexpr char delim{','};
        auto edge_views{grid_row.substr(dash_distance + 1, grid_row.size()) | std::views::split(delim)};
        for (const auto edge_str : edge_views)
        {
            auto edge{std::stoi(std::string{std::string_view(edge_str.begin(), edge_str.end())})};
            grid.edges[grid.edge_count] = edge;
            ++grid.edge_count;
            lights_grid[edge].edges[lights_grid[edge].edge_count] = value;
            ++lights_grid[edge].edge_count;
        }
    }
    return lights_grid;
}

constexpr std::size_t to_index(std::size_t row, std::size_t column, std::size_t side)
{
    return row * side + column;
}
static_assert(to_index(0, 5, 9) == 5);
static_assert(to_index(1, 0, 9) == 9);
static_assert(to_index(1, 5, 9) == 14);

inline std::size_t square_side(std::size_t elements_count)
{
    return static_cast<std::size_t>(std::sqrt(elements_count));
}

int find_next_edge(const GridMap &grid_map, int curr, int prev)
{
    const auto &node{grid_map.at(curr)};

    for (std::size_t i{}; i < node.edge_count; ++i)
    {
        if (node.edges[i] == prev || grid_map.at(node.edges[i]).edge_count == max_node_edges)
        { // Every outer node is connected with previous node, next node and single inner node.
            continue;
        }
        return node.edges[i];
    }
    throw std::runtime_error("no connected next node found");
}

bool fill_grid_outer_line(std::vector<int> &grid, std::size_t start, std::size_t stride, GridMap &grid_map, std::size_t square_side)
{
    std::size_t index{};
    for (std::size_t i{2}; i < square_side; ++i)
    {
        index = start + i * stride;
        const auto next_edge{find_next_edge(grid_map, grid[index - stride],
                                            grid[index - 2 * stride])};
        if (grid_map.at(next_edge).used)
        {
            return false;
        }
        grid[index] = next_edge;
        grid_map.at(next_edge).used = true;
    }
    return grid_map.at(grid[index]).edge_count == max_corner_node_edges;
}

inline int select_corner_node_next_edge_value(const GridNode &node, int prev)
{
    return node.edges[0] == prev ? node.edges[1] : node.edges[0];
}

bool is_corner(const std::pair<int, GridNode> &entry)
{
    return entry.second.edge_count == max_corner_node_edges;
}

void fill_grid_outer_lines(std::vector<int> &grid, GridMap &grid_map, std::size_t square_side)
{
    for (auto corner{std::find_if(grid_map.begin(), grid_map.end(), is_corner)};
         corner != grid_map.end();
         corner = std::find_if(std::next(corner), grid_map.end(), is_corner))
    {
        for (std::size_t corner_edge{0}; corner_edge < max_corner_node_edges; ++corner_edge)
        {
            // reset state for previos failures
            std::fill(std::next(grid.begin()), grid.end(), 0);
            for (auto &[_, node] : grid_map)
            {
                node.used = false;
            }
            grid[0] = corner->first;

            // fill X0 to Y0
            grid[1] = grid_map.at(grid[0]).edges[corner_edge];
            grid_map.at(grid[0]).used = true;
            if (!fill_grid_outer_line(grid, 0, 1, grid_map, square_side))
            {
                continue;
            }

            // fill X0 to Xs
            const auto &x0_node{grid_map.at(grid[0])};
            auto x1_node_value{select_corner_node_next_edge_value(x0_node, grid[1])};
            grid[to_index(1, 0, square_side)] = x1_node_value;
            grid_map.at(x1_node_value).used = true;
            if (!fill_grid_outer_line(grid, 0, square_side, grid_map, square_side))
            {
                continue;
            }

            // fill Y0 to Ys
            auto y0{to_index(0, square_side - 1, square_side)};
            auto y0_prev_node_value{grid[y0 - 1]};
            const GridNode &y0_node{grid_map.at(grid[y0])};

            auto y1{to_index(1, square_side - 1, square_side)};
            auto y1_node_value{select_corner_node_next_edge_value(y0_node, y0_prev_node_value)};
            grid[y1] = y1_node_value;
            grid_map.at(y1_node_value).used = true;
            if (!fill_grid_outer_line(grid, square_side - 1, square_side, grid_map, square_side))
            {
                continue;
            }

            // fill Xs to Ys
            auto xs{to_index(square_side - 1, 0, square_side)};
            auto xs_prev_node_value{grid[to_index(square_side - 2, 0, square_side)]};
            const GridNode &xs_node{grid_map.at(grid[xs])};

            auto xs1{to_index(square_side - 1, 1, square_side)};
            auto xs1_node_value{xs_node.edges[0] == xs_prev_node_value ? xs_node.edges[1] : xs_node.edges[0]};
            grid[xs1] = xs1_node_value;
            grid_map.at(xs1_node_value).used = true;
            if (!fill_grid_outer_line(grid, to_index(square_side - 1, 0, square_side), 1, grid_map, square_side))
            {
                continue;
            }

            auto ys{to_index(square_side - 1, square_side - 1, square_side)};
            auto ys_value{grid[ys]};
            auto ys_top{to_index(square_side - 2, square_side - 1, square_side)};
            const GridNode &ys_top_node{grid_map.at(grid[ys_top])};
            if (std::find(ys_top_node.edges.begin(), ys_top_node.edges.end(), ys_value) == ys_top_node.edges.end())
            { // last candidate doesn't fit for y0_yS path
                continue;
            }
            return;
        }
    }
}

int select_inner_edge_from(int left, int top, const GridMap &grid_map)
{
    int candidate{};
    const auto &left_node{grid_map.at(left)};
    const auto &top_node{grid_map.at(top)};

    for (std::size_t i{}; i < top_node.edge_count; ++i)
    {
        if (top_node.edges[i] == left)
        {
            throw std::runtime_error("top and left nodes should never connect");
        }

        const auto &i_node{grid_map.at(top_node.edges[i])};
        if (i_node.edge_count < max_node_edges || i_node.used)
        { // skip non-inner nodes
            continue;
        }
        for (std::size_t j{}; j < left_node.edge_count; ++j)
        {
            if (left_node.edges[j] == top)
            {
                throw std::runtime_error("top and left nodes should never connect");
            }

            const auto &j_node{grid_map.at(left_node.edges[j])};
            if (j_node.edge_count < max_node_edges || j_node.used)
            { // skip non-inner nodes
                continue;
            }

            if (top_node.edges[i] == left_node.edges[j])
            {
                if (candidate)
                {
                    throw std::runtime_error("only one candidate should exist for non-intersecting nodes");
                }
                candidate = top_node.edges[i];
                break;
            }
        }
    }
    return candidate;
}

void fill_grid_inner_line(std::vector<int> &grid, GridMap &grid_map, std::size_t row, std::size_t square_side)
{
    for (std::size_t column{1}; column < square_side - 1; ++column)
    {
        auto left_idx{to_index(row, column - 1, square_side)};
        auto top_idx{to_index(row - 1, column, square_side)};
        auto candidate{select_inner_edge_from(grid[left_idx], grid[top_idx], grid_map)};
        grid[to_index(row, column, square_side)] = candidate;
        grid_map.at(candidate).used = true;
    }
}

std::vector<int> fill_grid(GridMap &grid_map, std::size_t square_side)
{
    std::vector<int> grid(grid_map.size());
    fill_grid_outer_lines(grid, grid_map, square_side);
    for (std::size_t row{1}; row < square_side - 2; ++row)
    {
        fill_grid_inner_line(grid, grid_map, row, square_side);
    }
    return grid;
}

constexpr std::size_t find_square_center(std::size_t square_side)
{
    return (square_side / 2) + 1;
}

constexpr std::pair<std::size_t, std::size_t> coordinates(std::size_t index, std::size_t square_side)
{
    auto row{index / square_side};
    auto column{index - row * square_side};
    return {row, column};
}

int find_square_center_node(GridMap &grid_map)
{
    auto side{square_side(grid_map.size())};
    auto grid{fill_grid(grid_map, side)};
    auto center{find_square_center(side) - 1};

    return grid.at(to_index(center, center, side));
}

// Task part 2 additional input:
// The light with ID 1 goes at coordinates 47,30.
// The light with ID 2 goes at coordinates 29,59.
// The light with ID 3 goes at coordinates 56,35.
constexpr int provided_task_id1{1};
constexpr int provided_task_id2{2};
constexpr int provided_task_id3{3};
constexpr int provided_task_target_id{2026};
constexpr std::size_t provided_task_x_offset{20};
constexpr std::size_t provided_task_y_offset{66};

bool wrong_rotation(const std::vector<int> &grid)
{
    auto begin{grid.begin()};
    auto end{grid.end()};
    auto it1{std::find(begin, end, provided_task_id1)};
    auto it2{std::find(begin, end, provided_task_id2)};
    auto it3{std::find(begin, end, provided_task_id3)};
    if (it1 == end || it2 == end || it3 == end)
    {
        throw std::runtime_error("node for rotation orientation is missing");
    }
    return it2 > it1 || it2 > it3 || it1 > it3;
}

inline std::pair<std::size_t, std::size_t> to_common_coord_system(std::pair<std::size_t, std::size_t> coords)
{
    if (coords.second > provided_task_y_offset)
    {
        throw std::runtime_error("provided coordinates are invalid for input with this square side");
    }
    return {provided_task_x_offset + coords.first, provided_task_y_offset - coords.second};
}

void rotate_grid(std::vector<int> &grid, std::size_t side)
{
    for (int rotation{1}; rotation < 4; ++rotation)
    {
        for (std::size_t layer = 0; layer < side / 2; ++layer)
        {
            auto first = layer;
            auto last = side - 1 - layer;

            for (std::size_t i = first; i < last; ++i)
            {
                auto offset = i - first;
                auto top = grid[first * side + i];

                grid[first * side + i] = grid[(last - offset) * side + first];
                grid[(last - offset) * side + first] = grid[last * side + (last - offset)];
                grid[last * side + (last - offset)] = grid[i * side + last];
                grid[i * side + last] = top;
            }
        }
        if (!wrong_rotation(grid))
        {
            break;
        }
    }
}

std::pair<int, int> find_rotated_square_target_node_coordinates(GridMap &grid_map, int target)
{
    auto side{square_side(grid_map.size())};
    auto grid{fill_grid(grid_map, side)};
    if (wrong_rotation(grid))
    {
        rotate_grid(grid, side);
    }

    auto target_it{std::find(grid.begin(), grid.end(), target)};
    if (target_it == grid.end())
    {
        throw std::runtime_error("target is not present in square");
    }
    auto target_idx{static_cast<std::size_t>(target_it - grid.begin())};
    return coordinates(target_idx, side);
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_find_center{std::chrono::steady_clock::now()};
    auto lights_grid{scan_lights_grid(ifs)};
    auto center{find_square_center_node(lights_grid)};
    auto elapsed_find_center{std::chrono::steady_clock::now() - start_find_center};
    std::cout << "Answer part I is: '" << center << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_find_center).count() << " ms. \n";

    ifs.clear();
    ifs.seekg(0);

    auto start_find_center_rotated{std::chrono::steady_clock::now()};
    auto lights_grid_rotated{scan_lights_grid(ifs)};
    auto target_coordinates{find_rotated_square_target_node_coordinates(lights_grid_rotated, provided_task_target_id)};
    auto target_common_coords{to_common_coord_system(target_coordinates)};
    auto elapsed_find_center_rotated{std::chrono::steady_clock::now() - start_find_center_rotated};
    std::cout << "Answer part II is: '" << target_common_coords.first << ',' << target_common_coords.second << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_find_center_rotated).count() << " ms. \n";

    return 0;
}
