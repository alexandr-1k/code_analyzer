#include "metric_impl/naming_style.hpp"

#include <filesystem>
#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static inline auto test_root = "src/metric_impl/tests";

struct NamingStyleParam {
    std::string_view filename;
    std::string_view expected_case;

    std::string GetRealPath() const { return std::filesystem::path(test_root) / filename; }
};

class NamingStyleMetricTest : public ::testing::TestWithParam<NamingStyleParam> {
protected:
    NamingStyleMetric metric_;
    function::FunctionExtractor extractor_;
};

TEST_P(NamingStyleMetricTest, Calculate) {
    const auto case_p = GetParam();
    auto functions = extractor_.Get(case_p.GetRealPath());

    ASSERT_EQ(functions.size(), 1);

    auto &func = functions.front();
    auto result = metric_.Calculate(func);
    auto style = std::get<std::string>(result.value);
    EXPECT_EQ(style, case_p.expected_case);
}

// clang-format off
INSTANTIATE_TEST_CASE_P(
    NamingStyleMetricTests,
    NamingStyleMetricTest,
    ::testing::Values(
        NamingStyleParam{.filename="files/comments.py", .expected_case="Unknown"},
        NamingStyleParam{.filename="files/exceptions.py", .expected_case="Unknown"},
        NamingStyleParam{.filename="files/if.py", .expected_case="Camel Case"},
        NamingStyleParam{.filename="files/loops.py", .expected_case="Pascal Case"},
        NamingStyleParam{.filename="files/many_lines.py", .expected_case="Lower Case"},
        NamingStyleParam{.filename="files/many_parameters.py", .expected_case="Snake Case"},
        NamingStyleParam{.filename="files/match_case.py", .expected_case="Unknown"},
        NamingStyleParam{.filename="files/nested_if.py", .expected_case="Pascal Case"},
        NamingStyleParam{.filename="files/simple.py", .expected_case="Snake Case"},
        NamingStyleParam{.filename="files/ternary.py", .expected_case="Unknown"}
    )
);

}  // namespace analyzer::metric::metric_impl
