#include "metric_impl/code_lines_count.hpp"

#include "gtest/gtest.h"
#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct LineCountParam {
    std::string_view filename;
    int expected_code_lines;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class CodeLinesCountTest : public ::testing::TestWithParam<LineCountParam> {
protected:
    CodeLinesCountMetric metric_;
    function::FunctionExtractor extractor_;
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
        LineCountParam{.filename="files/comments.py", .expected_code_lines=3},
        LineCountParam{.filename="files/exceptions.py", .expected_code_lines=7},
        LineCountParam{.filename="files/if.py", .expected_code_lines=3},
        LineCountParam{.filename="files/loops.py", .expected_code_lines=6},
        LineCountParam{.filename="files/many_lines.py", .expected_code_lines=11},
        LineCountParam{.filename="files/many_parameters.py", .expected_code_lines=1},
        LineCountParam{.filename="files/match_case.py", .expected_code_lines=7},
        LineCountParam{.filename="files/nested_if.py", .expected_code_lines=8},
        LineCountParam{.filename="files/simple.py", .expected_code_lines=5},
        LineCountParam{.filename="files/ternary.py", .expected_code_lines=1}
    )
);
// clang-format on

}  // namespace analyzer::metric::metric_impl
