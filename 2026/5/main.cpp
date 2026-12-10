#include <cstddef>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_set>

// could be placed into Operation class with encapsulation on behavior.
// that would hide internals on which operands exists for which operations.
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
    std::size_t op1{};
    std::size_t op2{};
    OperationType type;
};

std::vector<Operation> read_available_operations(std::ifstream &ifs)
{
    std::vector<Operation> operations;
    std::string operation_str;
    while (ifs >> operation_str)
    {
        std::string_view value{operation_str.substr(1, operation_str.length() - 2)};
        if (value[0] == '*')
        {
            operations.emplace_back(std::stoul(std::string{value.substr(1, value.length() - 1)}), 0, OperationType::multiply);
        }
        else if (value[0] == '/')
        {
            operations.emplace_back(std::stoul(std::string{value.substr(1, value.length() - 1)}), 0, OperationType::divide);
        }
        else if (value == "bksp")
        {
            operations.emplace_back(0, 0, OperationType::pop);
        }
        else if (value == "oct")
        {
            operations.emplace_back(0, 0, OperationType::convert_octal);
        }
        else if (auto convert_op{std::find(value.begin(), value.end(), '>')}; convert_op != value.end())
        {
            std::string a{value.substr(0, static_cast<std::size_t>(convert_op - value.begin() - 1))};
            std::string b{value.substr(static_cast<std::size_t>(value.end() - convert_op + 1), value.length() - 1)};
            operations.emplace_back(std::stoul(a), std::stoul(b), OperationType::replace);
        }
        else
        {
            operations.emplace_back(std::stoul(std::string{value.substr(0, value.length())}), 0, OperationType::append);
        }
    }
    return operations;
}

constexpr bool applies_to_zero(const Operation &operation)
{
    return operation.type == OperationType::append || (operation.type == OperationType::replace && operation.op1 == 0);
}

constexpr std::size_t replace_all(std::size_t value, std::size_t seek, std::size_t replacement)
{
    if (value == seek)
    {
        return replacement;
    }
    std::size_t replaced{0};
    std::size_t place{1};
    while (value > 0)
    {
        auto rem{value % 10};
        auto operand{rem == seek ? replacement : rem};
        replaced += operand * place;
        value /= 10;
        place *= 10;
    }
    return replaced;
}
static_assert(replace_all(456, 4, 9) == 956);
static_assert(replace_all(456, 5, 9) == 496);
static_assert(replace_all(456, 6, 9) == 459);
static_assert(replace_all(11021, 1, 5) == 55025);

constexpr std::size_t to_octal(std::size_t decimal)
{
    std::size_t octal{};
    std::size_t place{1};

    while (decimal > 0)
    {
        octal += (decimal % 8) * place;
        decimal /= 8;
        place *= 10;
    }

    return octal;
}
static_assert(to_octal(123) == 173);
static_assert(to_octal(173) == 255);

constexpr std::size_t append_operand(std::size_t value, std::size_t operand)
{
    if (value == 0)
    {
        return operand;
    }
    return value * 10 + operand;
}
static_assert(append_operand(0, 9) == 9);
static_assert(append_operand(10, 9) == 109);
static_assert(append_operand(200, 9) == 2009);

constexpr std::size_t pop(std::size_t value)
{
    return value / 10;
}
static_assert(pop(0) == 0);
static_assert(pop(10) == 1);
static_assert(pop(101) == 10);
static_assert(pop(1009) == 100);

constexpr bool increasing_operation(const Operation &operation)
{
    using enum OperationType;
    switch (operation.type)
    {
    case append:
    case multiply:
    case convert_octal:
        return true;
    case replace:
        return operation.op1 < operation.op2;
    default:
        return false;
    }
}

constexpr std::size_t apply(std::size_t value, const Operation &operation)
{
    switch (operation.type)
    {
    case OperationType::divide:
        return value / operation.op1;
    case OperationType::multiply:
        return value * operation.op1;
    case OperationType::pop:
        return pop(value);
    case OperationType::replace:
        return replace_all(value, operation.op1, operation.op2);
    case OperationType::append:
        return append_operand(value, operation.op1);
    case OperationType::convert_octal:
        return to_octal(value);
    default:
        return 0;
    }
}

std::size_t sum_up_to_depth3_operations(const std::vector<Operation> &operations)
{
    std::unordered_set<std::size_t> values{};
    for (const auto &operation : operations)
    {
        if (!applies_to_zero(operation))
        {
            continue;
        }
        std::size_t root_value{apply(0, operation)};
        values.insert(root_value);
        for (const auto depth2_operation : operations)
        {
            auto depth2_value{apply(root_value, depth2_operation)};
            if (depth2_value == root_value)
            {
                continue;
            }
            values.insert(depth2_value);

            for (const auto depth3_operation : operations)
            {
                auto depth3_value{apply(depth2_value, depth3_operation)};
                if (depth3_value == depth2_value)
                {
                    continue;
                }
                values.insert(depth3_value);
            }
        }
    }
    return std::accumulate(values.begin(), values.end(), std::size_t{0});
}

void sum_max_depth_from(std::size_t parent_value, std::unordered_set<std::size_t> &values,
                        const std::vector<Operation> &increasing_operations, const std::vector<Operation> &decreasing_operations)
{
    constexpr std::size_t max_microwave_value{9999};

    while (true)
    {
        bool exhausted{true};
        for (const auto &operation : increasing_operations)
        {
            auto node_value{apply(parent_value, operation)};
            if (node_value <= max_microwave_value && !values.contains(node_value))
            {
                exhausted = false;
                values.insert(node_value);
                sum_max_depth_from(node_value, values, increasing_operations, decreasing_operations);
            }
        }
        if (parent_value != 0)
        {
            for (const auto &operation : decreasing_operations)
            {
                auto node_value{apply(parent_value, operation)};
                if (node_value <= max_microwave_value && !values.contains(node_value))
                {
                    exhausted = false;
                    values.insert(node_value);
                    sum_max_depth_from(node_value, values, increasing_operations, decreasing_operations);
                }
            }
        }
        if (exhausted)
        {
            break;
        }
    }
}

std::size_t sum_up_to_max_value_outcomes(const std::vector<Operation> &operations)
{

    std::vector<Operation> root_operations;
    std::vector<Operation> increasing_operations;
    std::vector<Operation> decreasing_operations;
    for (const auto &operation : operations)
    {
        if (applies_to_zero(operation))
        {
            root_operations.push_back(operation);
        }
        if (increasing_operation(operation))
        {
            increasing_operations.push_back(operation);
        }
        else
        {
            decreasing_operations.push_back(operation);
        }
    }

    std::unordered_set<std::size_t> values{};
    for (std::size_t root{0}; root < root_operations.size(); ++root)
    {
        auto root_value{apply(0, root_operations[root])};
        values.insert(root_value);

        sum_max_depth_from(root_value, values, increasing_operations, decreasing_operations);
    }
    return std::accumulate(values.begin(), values.end(), std::size_t{0});
}

int main()
{
    std::ifstream ifs{"input.txt"};

    if (!ifs)
    {
        std::cerr << "Couldn't open input file.\n";
        return 1;
    }

    auto start_limited_depth{std::chrono::steady_clock::now()};
    auto available_operations_limited_depth{read_available_operations(ifs)};
    auto sum_limited_depth{sum_up_to_depth3_operations(available_operations_limited_depth)};
    auto elapsed_limited_depth{std::chrono::steady_clock::now() - start_limited_depth};
    std::cout << "Answer part I is: '" << sum_limited_depth << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_limited_depth).count() << " ms. \n";

    ifs.clear();
    ifs.seekg(0);

    auto start_unlimited_depth{std::chrono::steady_clock::now()};
    auto available_operations_unlimited_depth{read_available_operations(ifs)};
    auto sum_unlimited_depth{sum_up_to_max_value_outcomes(available_operations_unlimited_depth)};
    auto elapsed_unlimited_depth{std::chrono::steady_clock::now() - start_unlimited_depth};
    std::cout << "Answer part II is: '" << sum_unlimited_depth << "'. Achieved in " << std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(elapsed_unlimited_depth).count() << " ms. \n";
    return 0;
}
