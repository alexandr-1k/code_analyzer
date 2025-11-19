#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct ArgCountParam {
    std::string_view filename;
    int expected_params_num;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class ParamCountTest : public ::testing::TestWithParam<ArgCountParam> {
protected:
    CountParametersMetric metric_;
    function::FunctionExtractor extractor_;
};

TEST_P(ParamCountTest, Calculate) {
    const auto case_p = GetParam();
    auto functions = extractor_.Get(case_p.GetRealPath());

    ASSERT_EQ(functions.size(), 1);

    auto &func = functions.front();
    auto result = metric_.Calculate(func);
    int param_count = std::get<int>(result.value);
    EXPECT_EQ(param_count, case_p.expected_params_num);
}

// clang-format off
INSTANTIATE_TEST_CASE_P(
    ParamCountTests,
    ParamCountTest,
    ::testing::Values(
        ArgCountParam{.filename="files/comments.py", .expected_params_num=3},
        ArgCountParam{.filename="files/exceptions.py", .expected_params_num=0},
        ArgCountParam{.filename="files/if.py", .expected_params_num=1},
        ArgCountParam{.filename="files/loops.py", .expected_params_num=1},
        ArgCountParam{.filename="files/many_lines.py", .expected_params_num=0},
        ArgCountParam{.filename="files/many_parameters.py", .expected_params_num=5},
        ArgCountParam{.filename="files/match_case.py", .expected_params_num=1},
        ArgCountParam{.filename="files/nested_if.py", .expected_params_num=2},
        ArgCountParam{.filename="files/simple.py", .expected_params_num=0},
        ArgCountParam{.filename="files/ternary.py", .expected_params_num=1}
    )
);
// clang-format on

}  // namespace analyzer::metric::metric_impl
