#include "metric_impl/naming_style.hpp"

#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct CaseValue {
    std::string filename;
    std::string expected_case;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class NamingStyleMetricTest : public ::testing::TestWithParam<CaseValue> {
protected:
    NamingStyleMetric metric_;
    function::FunctionExtractor extractor_;
    std::string cwd_ = std::filesystem::current_path().string();
};

TEST_P(NamingStyleMetricTest, Calculate) {
    const auto case_p = GetParam();
    auto functions = extractor_.Get(case_p.GetRealPath());

    ASSERT_EQ(functions.size(), 1);

    auto &func = functions.front();
    auto result = metric_.Calculate(func);
    auto style = std::get<std::string>(result.value);
    std::cout << "Function name: " << case_p.filename << ", Detected style: " << style << std::endl;
    EXPECT_TRUE(style == case_p.expected_case);
}

using namespace std::string_literals;

// clang-format off
INSTANTIATE_TEST_CASE_P(
    NamingStyleMetricTests,
    NamingStyleMetricTest,
    ::testing::Values(
        CaseValue{.filename="files/comments.py", .expected_case="Unknown"},
        CaseValue{.filename="files/exceptions.py", .expected_case="Unknown"},
        CaseValue{.filename="files/if.py", .expected_case="Camel Case"},
        CaseValue{.filename="files/loops.py", .expected_case="Pascal Case"},
        CaseValue{.filename="files/many_lines.py", .expected_case="Lower Case"},
        CaseValue{.filename="files/many_parameters.py", .expected_case="Snake Case"},
        CaseValue{.filename="files/match_case.py", .expected_case="Unknown"},
        CaseValue{.filename="files/nested_if.py", .expected_case="Pascal Case"},
        CaseValue{.filename="files/simple.py", .expected_case="Snake Case"},
        CaseValue{.filename="files/ternary.py", .expected_case="Unknown"}
    )
);

}  // namespace analyzer::metric::metric_impl
