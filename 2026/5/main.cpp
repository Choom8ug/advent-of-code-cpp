#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

// [0->3] [/2] [9] [bksp] [oct] [*5] [1->9] [4] [*7]

enum class OperationType
{
    replace,
    divide,
    append,
    pop,
    convert_octal,
    multiply,
};

struct Operation
{
    std::string op1{};
    std::string op2{};
    OperationType type;
};
constexpr char zero{'0'};

std::vector<Operation> read_available_operations(std::ifstream &ifs)
{
    std::vector<Operation> operations;
    std::string operation_str;
    while (ifs >> operation_str)
    {
        std::string_view value{operation_str.substr(1, operation_str.length() - 2)};
        if (value[0] == '*')
        {
            operations.emplace_back(std::string{value.substr(1, value.length() - 1)}, "", OperationType::multiply);
        }
        else if (value[0] == '/')
        {
            operations.emplace_back(std::string(value.substr(1, value.length() - 1)), "", OperationType::divide);
        }
        else if (value == "bksp")
        {
            operations.emplace_back("", "", OperationType::pop);
        }
        else if (value == "oct")
        {
            operations.emplace_back("", "", OperationType::convert_octal);
        }
        else if (value.length() == 1)
        {
            operations.emplace_back(std::string{value[0]}, "", OperationType::append);
        }
        else // OperationType::replace
        {
            auto op{std::find(value.begin(), value.end(), '>')};
            std::string a{value.substr(0, static_cast<std::size_t>(op - value.begin() - 1))};
            std::string b{value.substr(static_cast<std::size_t>(value.end() - op + 1), value.length() - 1)};
            operations.emplace_back(a, b, OperationType::replace);
        }
    }
    return operations;
}

constexpr std::size_t parse(const std::string &value)
{
    if (value.empty())
    {
        return 0;
    }

    std::size_t result{};
    for (char c : value)
    {
        result = result * 10 + (c - '0');
    }

    return result;
}

constexpr std::string to_str(std::size_t value)
{
    std::array<char, 10> buffer{};
    std::size_t pos{buffer.size()};

    do
    {
        buffer[--pos] = '0' + static_cast<char>(value % 10);
        value /= 10;
    } while (value > 0);

    return std::string{buffer.data() + pos, buffer.size() - pos};
}

constexpr bool applies_to_zero(const Operation &operation)
{
    return operation.type == OperationType::append || (operation.type == OperationType::replace && parse(operation.op1) == 0);
}

constexpr std::string replace_all(const std::string &value, const std::string &from, const std::string &to)
{
    if (from.empty())
    {
        return "";
    }

    std::size_t pos{};
    std::string copy{value};
    while ((pos = copy.find(from, pos)) != std::string::npos)
    {
        copy.replace(pos, from.length(), to);
        pos += to.length();
    }
    return copy;
}

constexpr std::string to_octal(std::size_t decimal)
{
    std::size_t octal{};
    std::size_t place{1};

    while (decimal > 0)
    {
        octal += (decimal % 8) * place;
        decimal /= 8;
        place *= 10;
    }

    return to_str(octal);
}

constexpr std::string append_operand(const std::string &value, const std::string &operand)
{
    if (value.empty())
    {
        return value;
    }
    else if (value.length() == 1 && value[0] == '0')
    {
        return operand;
    }

    return std::string{value.substr(0, value.length())} + operand;
}

constexpr std::string evaluate_operation(const std::string &value, const Operation &operation)
{
    using enum OperationType;
    switch (operation.type)
    {
    case divide:
        return to_str(parse(value) / parse(operation.op1));
    case multiply:
        return to_str(parse(value) * parse(operation.op1));
    case pop:
        return std::string{value.substr(0, value.length() - 1)};
    case replace:
        return replace_all(value, operation.op1, operation.op2);
    case append:
        return append_operand(value, operation.op1);
    case convert_octal:
        return to_octal(parse(value));
    default:
        return "";
    }
}
constexpr std::array example_input{
    "0",
    "123",
    "118",
    "16",
    "101",
    "123",
    "173",
    "26",
    "9",
};
constexpr std::array example_operations{
    Operation{"3", "", OperationType::append},
    Operation{"11", "", OperationType::multiply},
    Operation{"7", "", OperationType::divide},
    Operation{"1", "8", OperationType::replace},
    Operation{"0", "8", OperationType::replace},
    Operation{"", "", OperationType::convert_octal},
    Operation{"", "", OperationType::pop},
};

static_assert(evaluate_operation(example_input[0], example_operations[0]) == "3");
static_assert(evaluate_operation(example_input[8], example_operations[1]) == "99");
static_assert(evaluate_operation(example_input[1], example_operations[2]) == "17");
static_assert(evaluate_operation(example_input[4], example_operations[3]) == "808");
static_assert(evaluate_operation(example_input[4], example_operations[4]) == "181");
static_assert(evaluate_operation(example_input[5], example_operations[5]) == "173");
static_assert(evaluate_operation(example_input[6], example_operations[5]) == "255");
static_assert(evaluate_operation(example_input[7], example_operations[6]) == "2");
static_assert(evaluate_operation(example_input[8], example_operations[6]) == "");

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_reach{std::chrono::steady_clock::now()};
    auto available_operations{read_available_operations(ifs)};
    for (auto a : available_operations)
    {
        std::cout << a.op1 << ' ' << a.op2 << " when applied to '0' result is: " << evaluate_operation("0", a) << '\n';
    }
    auto elapsed_reach{std::chrono::steady_clock::now() - start_reach};
    std::cout << "Answer part I is: '" << 0 << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_reach).count() << " ms. \n";

    // ifs.clear();
    // ifs.seekg(0);

    // auto start_long{std::chrono::steady_clock::now()};
    // auto barcode{read_barcode(ifs)};
    // auto min_reproduction_instructions_long{count_min_reproduction_instructions(barcode)};
    // auto elapsed_long{std::chrono::steady_clock::now() - start_long};
    // std::cout << "Answer part II is: '" << min_reproduction_instructions_long << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_long).count() << " ms. \n";
    return 0;
}
