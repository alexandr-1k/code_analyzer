#include "metric_impl/cyclomatic_complexity.hpp"

#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct CyclCompParam {
    std::string_view filename;
    int expected_complexity;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class CyclomaticComplexityMetricTest : public ::testing::TestWithParam<CyclCompParam> {
protected:
    CyclomaticComplexityMetric metric_;
    function::FunctionExtractor extractor_;
};

TEST_P(CyclomaticComplexityMetricTest, Calculate) {
    const auto case_p = GetParam();
    auto functions = extractor_.Get(case_p.GetRealPath());

    ASSERT_EQ(functions.size(), 1);

    auto &func = functions.front();
    auto result = metric_.Calculate(func);
    int comp = std::get<int>(result.value);
    EXPECT_EQ(comp, case_p.expected_complexity);
}

// clang-format off
INSTANTIATE_TEST_CASE_P(
    CyclomaticComplexityMetricTests,
    CyclomaticComplexityMetricTest,
    ::testing::Values(
        CyclCompParam{.filename="files/comments.py", .expected_complexity=1},
        CyclCompParam{.filename="files/exceptions.py", .expected_complexity=3},
        CyclCompParam{.filename="files/if.py", .expected_complexity=1},
        CyclCompParam{.filename="files/loops.py", .expected_complexity=1},
        CyclCompParam{.filename="files/many_lines.py", .expected_complexity=2},
        CyclCompParam{.filename="files/many_parameters.py", .expected_complexity=1},
        CyclCompParam{.filename="files/match_case.py", .expected_complexity=1},
        CyclCompParam{.filename="files/nested_if.py", .expected_complexity=1},
        CyclCompParam{.filename="files/simple.py", .expected_complexity=1},
        CyclCompParam{.filename="files/ternary.py", .expected_complexity=1}
    )
);

}  // namespace analyzer::metric::metric_impl
