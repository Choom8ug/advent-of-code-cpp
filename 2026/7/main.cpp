#include <algorithm>
#include <chrono>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include <unordered_map>

struct Coordinates
{
    int x;
    int y;
};

using NamePoint = std::string;
struct Offset
{
    int x;
    int y;
    NamePoint point;
};

struct Midpoint
{
    NamePoint a;
    NamePoint b;
};

using Instruction = std::variant<Coordinates, Offset, Midpoint>;
using InstructionsMap = std::unordered_map<NamePoint, Instruction>;

constexpr char delim{','};
constexpr std::string name_point_id{"is"};
constexpr std::string coordinates_id{"at"};
constexpr std::string offset_id{"from"};
constexpr std::string midpoint_id{"between"};
constexpr std::string midpoint_delim{"and"};

Instruction read_instruction(const std::string_view instruction)
{
    if (auto start{instruction.find(coordinates_id)}; start < instruction.length())
    {
        auto coordinates_start{start + coordinates_id.length() + 1};
        auto coordinates_str{instruction.substr(coordinates_start)};
        auto delim_idx{coordinates_str.find(delim)};
        auto x_str{coordinates_str.substr(0, delim_idx)};
        auto y_str{coordinates_str.substr(delim_idx + 1)};
        return Coordinates{std::stoi(std::string{x_str}), std::stoi(std::string{y_str})};
    }

    if (auto start{instruction.find(offset_id)}; start < instruction.length())
    {
        NamePoint center{instruction.substr(start + offset_id.length() + 1)};
        std::string x_sv{instruction.substr(instruction.find_first_of("+-"), instruction.find(delim))};
        std::string y_sv{instruction.substr(instruction.find_last_of("+-"), start - 1)};
        return Offset{std::stoi(x_sv), std::stoi(y_sv), center};
    }

    if (auto start{instruction.find(midpoint_id)}; start < instruction.length())
    {
        auto a_begin{start + midpoint_id.length() + 1};
        auto delim_pos{instruction.find(midpoint_delim, a_begin)};
        std::string a{instruction.substr(a_begin, delim_pos - a_begin - 1)};
        std::string b{instruction.substr(delim_pos + midpoint_delim.length() + 1)};
        return Midpoint{a, b};
    }

    throw std::runtime_error("not able to parse instruction");
}

InstructionsMap read_instructions(std::ifstream &ifs)
{
    InstructionsMap instructions{};

    std::string instruction_str;
    while (std::getline(ifs, instruction_str))
    {
        auto name_point_end{instruction_str.find(name_point_id)};
        auto name_point{instruction_str.substr(0, name_point_end - 1)};
        std::string_view sv{instruction_str};
        auto instruction_start{name_point_end + name_point_id.length()};
        auto instruction{read_instruction(sv.substr(instruction_start))};
        instructions[name_point] = instruction;
    }
    return instructions;
}

std::pair<int, int> find_target_coordinates(const InstructionsMap &instructions, const std::string &target)
{
    const auto &target_instruction{instructions.at(target)};
    if (std::holds_alternative<Coordinates>(target_instruction))
    {
        const auto &coordinates{std::get<Coordinates>(target_instruction)};
        return {coordinates.x, coordinates.y};
    }
    if (std::holds_alternative<Offset>(target_instruction))
    {
        const auto &offset{std::get<Offset>(target_instruction)};
        const auto &point{offset.point};
        const auto point_coordinates{find_target_coordinates(instructions, point)};
        return {point_coordinates.first + offset.x, point_coordinates.second + offset.y};
    }
    const auto &midpoint{std::get<Midpoint>(target_instruction)};
    const auto &point_coordinates_a{find_target_coordinates(instructions, midpoint.a)};
    const auto &point_coordinates_b{find_target_coordinates(instructions, midpoint.b)};
    return {(point_coordinates_a.first + point_coordinates_b.first) / 2, (point_coordinates_a.second + point_coordinates_b.second) / 2};
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_part1{std::chrono::steady_clock::now()};
    auto instructions_map{read_instructions(ifs)};
    std::string part1_target{"SHOVEL"};
    auto target_coordinates{find_target_coordinates(instructions_map, part1_target)};
    auto elapsed_part1{std::chrono::steady_clock::now() - start_part1};
    std::cout << "Answer part I is: '" << target_coordinates.first << ',' << target_coordinates.second << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_part1).count() << " ms. \n";

    // ifs.clear();
    // ifs.seekg(0);

    // auto start_part2{std::chrono::steady_clock::now()};
    // auto instructions_map_part2{read_instructions(ifs)};
    // std::string part_2_target{"X"};
    // auto target_coordinates_part2{find_target_coordinates(instructions_map, part_2_target)};
    // auto elapsed_part2{std::chrono::steady_clock::now() - start_part2};
    // std::cout << "Answer part II is: '" << target_coordinates_part2.first << ',' << target_coordinates_part2.second << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_part2).count() << " ms. \n";

    return 0;
}
