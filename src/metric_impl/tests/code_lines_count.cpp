#include "metric_impl/code_lines_count.hpp"

#include "gtest/gtest.h"
#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct CaseValue {
    std::string filename;
    int expected_code_lines;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class CodeLinesCountTest : public ::testing::TestWithParam<CaseValue> {
protected:
    CodeLinesCountMetric metric_;
    function::FunctionExtractor extractor_;
    std::string cwd_ = std::filesystem::current_path().string();
};

TEST_P(CodeLinesCountTest, Calculate) {
    const auto case_p = GetParam();
    auto functions = extractor_.Get(case_p.GetRealPath());

    ASSERT_EQ(functions.size(), 1);

    auto &func = functions.front();
    auto result = metric_.Calculate(func);
    int code_lines_count = std::get<int>(result.value);
    EXPECT_EQ(code_lines_count, case_p.expected_code_lines);
}

// clang-format off
INSTANTIATE_TEST_CASE_P(
    CodeLinesCountTests,
    CodeLinesCountTest,
    ::testing::Values(
        CaseValue{.filename="files/comments.py", .expected_code_lines=3},
        CaseValue{.filename="files/exceptions.py", .expected_code_lines=7},
        CaseValue{.filename="files/if.py", .expected_code_lines=3},
        CaseValue{.filename="files/loops.py", .expected_code_lines=6},
        CaseValue{.filename="files/many_lines.py", .expected_code_lines=11},
        CaseValue{.filename="files/many_parameters.py", .expected_code_lines=1},
        CaseValue{.filename="files/match_case.py", .expected_code_lines=7},
        CaseValue{.filename="files/nested_if.py", .expected_code_lines=8},
        CaseValue{.filename="files/simple.py", .expected_code_lines=5},
        CaseValue{.filename="files/ternary.py", .expected_code_lines=1}
    )
);
// clang-format on

}  // namespace analyzer::metric::metric_impl
