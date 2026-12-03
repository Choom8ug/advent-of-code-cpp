#include <array>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <utility>
#include <unordered_map>
#include <string>

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start{std::chrono::steady_clock::now()};

    std::unordered_map<std::string, std::size_t> id_map{};
    std::string str_input{};
    while (ifs >> str_input)
    {
        ++id_map[str_input];
    }
    using IdEntryT = std::pair<std::string, std::size_t>;
    std::array<IdEntryT, 3> most_common{};
    for (const std::pair<const std::string, std::size_t> &entry : id_map)
    {
        if (entry.second > most_common[0].second)
        {
            most_common[0] = entry;
            std::sort(most_common.begin(), most_common.end(), [](IdEntryT const &a, IdEntryT const &b)
                      { return a.second < b.second; });
        }
    }
    unsigned long long answer{1};
    for (const auto &entry : most_common)
    {
        answer *= std::stoul(entry.first);
    }
    auto elapsed{std::chrono::steady_clock::now() - start};
    std::cout << "Answer is: '" << answer << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed).count() << " ms. \n";
    return 0;
}
