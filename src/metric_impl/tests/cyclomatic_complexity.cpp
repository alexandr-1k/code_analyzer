#include "metric_impl/cyclomatic_complexity.hpp"

#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct CaseValue {
    std::string filename;
    int expected_complexity;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class CyclomaticComplexityMetricTest : public ::testing::TestWithParam<CaseValue> {
protected:
    CyclomaticComplexityMetric metric_;
    function::FunctionExtractor extractor_;
    std::string cwd_ = std::filesystem::current_path().string();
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
        CaseValue{.filename="files/comments.py", .expected_complexity=1},
        CaseValue{.filename="files/exceptions.py", .expected_complexity=3},
        CaseValue{.filename="files/if.py", .expected_complexity=1},
        CaseValue{.filename="files/loops.py", .expected_complexity=1},
        CaseValue{.filename="files/many_lines.py", .expected_complexity=2},
        CaseValue{.filename="files/many_parameters.py", .expected_complexity=1},
        CaseValue{.filename="files/match_case.py", .expected_complexity=1},
        CaseValue{.filename="files/nested_if.py", .expected_complexity=1},
        CaseValue{.filename="files/simple.py", .expected_complexity=1},
        CaseValue{.filename="files/ternary.py", .expected_complexity=1}
    )
);

}  // namespace analyzer::metric::metric_impl
