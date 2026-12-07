#include <algorithm>
#include <array>
#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

constexpr std::array colors{
    'r',
    'o',
    'y',
    'g',
    'b',
    'v',
};
constexpr std::array examples{
    "rgbrgbrgbr",
    "?rv",
    "o??v???y",
    "??bg?v??",
    "??b?????",
    "???",
    "v?bb?",
    "??y???b?",
    "??vgr??o", // len 8, oovg_rroo
};
constexpr std::array<std::size_t, std::size(examples)> examples_costs{
    3,
    2,
    5,
    4,
    1,
    1,
    4,
    3,
    6,
};
constexpr char wildcard{'?'};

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

constexpr bool candidate_substr_match(std::string_view candidate, std::string_view barcode, std::size_t pos, std::size_t count)
{
    const std::string_view target{barcode.substr(pos, count)};
    for (std::size_t i{0}; i < target.size(); ++i)
    {
        if (target[i] == wildcard || candidate[i] == target[i])
        {
            continue;
        }
        return false;
    }
    return true;
}

constexpr bool candidate_match(std::string_view candidate, std::string_view barcode)
{
    std::size_t pos{0};
    const std::size_t candidate_length{candidate.length()};
    while (candidate_substr_match(candidate, barcode, pos, candidate_length))
    {
        pos += candidate_length;
        if (pos >= barcode.length())
        {
            return true;
        }
        auto left_uncompared{barcode.length() - pos};
        if (left_uncompared < candidate_length && candidate_substr_match(candidate, barcode, pos, left_uncompared))
        {
            return true;
        }
    }
    return false;
}

constexpr bool brute_force_candidate_match(std::string_view candidate, std::string_view barcode, const std::vector<std::size_t> &positions)
{
    std::string candidate_str{candidate};
    for (auto pos : positions)
    {
        candidate_str[pos] = colors[0];
    }
    while (true)
    {
        if (candidate_match(candidate_str, barcode))
        {
            return true;
        }
        bool incremented{false};
        for (std::size_t i = positions.size(); i > 0; --i)
        {
            const std::size_t pos = positions[i - 1];
            if (candidate_str[pos] != colors.back())
            {
                for (std::size_t j = 0; j < colors.size(); ++j)
                {
                    if (candidate_str[pos] == colors[j])
                    {
                        candidate_str[pos] = colors[j + 1];
                        break;
                    }
                }

                incremented = true;
                break;
            }

            candidate_str[pos] = colors[0];
        }
        if (!incremented)
        {
            return false;
        }
    }
}

constexpr std::size_t count_min_reproduction_instructions(std::string_view barcode)
{
    std::size_t wildcard_count{static_cast<std::size_t>(std::count(barcode.begin(), barcode.end(), wildcard))};
    if (wildcard_count == barcode.length())
    {
        return 1;
    }

    std::size_t min_instructions{1};
    while (min_instructions < barcode.length())
    {
        std::string_view candidate(barcode.data(), min_instructions);
        std::vector<std::size_t> wildcard_positions{};
        for (std::size_t i{0}; i < candidate.length(); ++i)
        {
            if (candidate[i] == wildcard)
            {
                wildcard_positions.push_back(i);
            }
        }
        if (wildcard_positions.size())
        {
            if (brute_force_candidate_match(candidate, barcode, wildcard_positions))
            {
                return min_instructions;
            }
        }
        if (candidate_match(candidate, barcode))
        {
            return min_instructions;
        }

        ++min_instructions;
    }

    if (barcode.back() == wildcard)
    {
        return barcode.length() - 1;
    }
    return barcode.length();
}

static_assert(count_min_reproduction_instructions(examples[0]) == examples_costs[0]);
static_assert(count_min_reproduction_instructions(examples[1]) == examples_costs[1]);
static_assert(count_min_reproduction_instructions(examples[2]) == examples_costs[2]);
static_assert(count_min_reproduction_instructions(examples[3]) == examples_costs[3]);
static_assert(count_min_reproduction_instructions(examples[4]) == examples_costs[4]);
static_assert(count_min_reproduction_instructions(examples[5]) == examples_costs[5]);
static_assert(count_min_reproduction_instructions(examples[6]) == examples_costs[6]);
static_assert(count_min_reproduction_instructions(examples[7]) == examples_costs[7]);
static_assert(count_min_reproduction_instructions(examples[8]) == examples_costs[8]);

constexpr std::size_t count_min_reproduction_instructions(const std::vector<std::string> &barcodes)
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
    std::cout << barcode;
    auto min_reproduction_instructions_long{count_min_reproduction_instructions(barcode)};
    auto elapsed_long{std::chrono::steady_clock::now() - start_long};
    std::cout << "Answer part II is: '" << min_reproduction_instructions_long << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_long).count() << " ms. \n";
    return 0;
}
