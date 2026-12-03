#include <array>
#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace Robot
{
    constexpr std::string_view waypoints{"roygbv"};
    constexpr std::size_t waypoint_count{waypoints.size()};

    // part I
    constexpr std::size_t calculate_distance(std::string_view route)
    {
        std::size_t distance{0};
        for (char point : route)
        {
            std::size_t idx{distance % waypoint_count};
            if (point == waypoints[idx])
            {
                distance += waypoint_count;
            }
            else
            {
                while (point != waypoints[idx])
                {
                    ++distance;
                    ++idx;
                    if (idx == waypoint_count)
                    {
                        idx = 0;
                    }
                }
            }
        }
        return distance;
    }

    static_assert(calculate_distance("roygbv") == 11);
    static_assert(calculate_distance("vbgyor") == 30);
    static_assert(calculate_distance("vvvvvv") == 35);

    // part II
    constexpr std::size_t calculate_rearranged_max_distance(std::string_view route)
    {
        std::array<std::size_t, waypoint_count> counts{};
        for (char point : route)
        {
            const std::size_t counts_idx{waypoints.find(point)};
            if (counts_idx == std::string_view::npos)
            {
                throw std::invalid_argument("invalid waypoint character");
            }
            ++counts[counts_idx];
        }

        std::size_t distance{0};
        for (std::size_t i{0}; i < route.size(); ++i)
        {
            std::size_t idx{distance % waypoint_count};
            std::size_t step_distance{waypoint_count};

            while (counts[idx] == 0 && step_distance > 0)
            {
                --step_distance;
                if (idx == 0)
                {
                    idx = waypoint_count - 1;
                }
                else
                {
                    --idx;
                }
            }

            distance += step_distance;
            --counts[idx];
        }
        return distance;
    }

    static_assert(calculate_rearranged_max_distance("rybryb") == 32);
    static_assert(calculate_rearranged_max_distance("vrvbvg") == 33);
    static_assert(calculate_rearranged_max_distance("groovyyoyo") == 55);
    static_assert(calculate_rearranged_max_distance("roygbvroygbvroygbv") == 103);
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start1{std::chrono::steady_clock::now()};
    std::string route1{};
    std::string str_input1{};
    while (ifs >> str_input1)
    {
        route1 += str_input1;
    }
    auto distance{Robot::calculate_distance(route1)};
    auto elapsed1{std::chrono::steady_clock::now() - start1};
    std::cout << "Answer part I is: " << distance << " achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed1).count() << " ms.\n";

    // rewind input file to be parsed for part II
    ifs.clear();
    ifs.seekg(0);

    auto start_max{std::chrono::steady_clock::now()};
    std::string route_max{};
    std::string str_input_max{};
    while (ifs >> str_input_max)
    {
        route_max += str_input_max;
    }
    auto distance_max{Robot::calculate_rearranged_max_distance(route_max)};
    auto elapsed_max{std::chrono::steady_clock::now() - start_max};
    std::cout << "Answer part II is: " << distance_max << " achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_max).count() << " ms.\n";
    return 0;
}
