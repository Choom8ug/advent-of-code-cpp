#include <array>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>
#include <utility>
#include <unordered_map>
#include <string>

using IdEntryT = std::pair<std::string, std::size_t>;

auto count_ids(std::ifstream &ifs)
{
    std::unordered_map<std::string, std::size_t> id_map{};
    std::string str_input{};
    while (ifs >> str_input)
    {
        ++id_map[str_input];
    }
    return id_map;
}

unsigned long long multiply_common(const std::unordered_map<std::string, std::size_t> &id_map, bool most = true)
{
    const auto beats = [most](std::size_t a, std::size_t b)
    { return most ? a > b : a < b; };

    std::array<IdEntryT, 3> common{};
    common.fill({"", most ? 0 : std::numeric_limits<std::size_t>::max()});

    for (const std::pair<const std::string, std::size_t> &entry : id_map)
    {
        if (beats(entry.second, common[0].second))
        {
            common[0] = entry;
            std::sort(common.begin(), common.end(), [&](IdEntryT const &a, IdEntryT const &b)
                      { return beats(b.second, a.second); });
        }
    }
    unsigned long long answer{1};
    for (const auto &entry : common)
    {
        answer *= std::stoull(entry.first);
    }
    return answer;
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_most{std::chrono::steady_clock::now()};
    auto id_map_most{count_ids(ifs)};
    auto answer_most{multiply_common(id_map_most)};
    auto elapsed_most{std::chrono::steady_clock::now() - start_most};
    std::cout << "Answer part I is: '" << answer_most << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_most).count() << " ms. \n";

    // rewind input file to be parsed for part II
    ifs.clear();
    ifs.seekg(0);

    auto start_least{std::chrono::steady_clock::now()};
    auto id_map_least{count_ids(ifs)};
    auto answer_least{multiply_common(id_map_least, false)};
    auto elapsed_least{std::chrono::steady_clock::now() - start_least};
    std::cout << "Answer part II is: '" << answer_least << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_least).count() << " ms. \n";
    return 0;
}
