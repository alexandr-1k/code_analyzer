

#include "metric_accumulator_impl/categorical_accumulator.hpp"
#include "analyse.hpp"
#include "metric_impl/naming_style.hpp"
#include "gtest/gtest.h"
#include <gtest/gtest.h>

#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

struct CategParam {
    std::vector<std::string_view> naming_styles;
    std::unordered_map<std::string, int> expected_counts;
};

class CategoricalAccumulatorTest : public ::testing::TestWithParam<CategParam> {
protected:
    void SetUp() override {
        accumulator.RegisterAccumulator(analyzer::metric::metric_impl::NamingStyleMetric::kName,
                                        std::make_unique<CategoricalAccumulator>());
    }
    MetricsAccumulator accumulator;
};

TEST_P(CategoricalAccumulatorTest, CountsCategoriesCorrectly) {

    // Arrange
    auto param = GetParam();

    auto results = param.naming_styles | rv::transform([](const auto &style) {
                       analyzer::metric::MetricResult result;
                       result.metric_name = analyzer::metric::metric_impl::NamingStyleMetric::kName;
                       result.value = std::string{style};
                       return result;
                   }) |
                   rs::to<std::vector>();

    auto random_functions = std::views::iota(size_t{0}, results.size()) | rv::transform([](const auto &i) {
                                analyzer::function::Function func;
                                func.name = std::format("func_{}", i);
                                return func;
                            }) |
                            rs::to<std::vector>();

    auto analysis = std::views::iota(size_t{0}, results.size()) | rv::transform([&](const auto &i) {
                        return std::make_pair(random_functions[i], analyzer::metric::MetricResults{results[i]});
                    }) |
                    rs::to<std::vector>();

    // Act
    analyzer::AccumulateFunctionAnalysis(analysis, accumulator);

    auto &categ_accumulator = accumulator.template GetFinalizedAccumulator<CategoricalAccumulator>(
        analyzer::metric::metric_impl::NamingStyleMetric::kName);

    // Assert
    auto actual_counts = categ_accumulator.Get();

    EXPECT_EQ(actual_counts, param.expected_counts);
}

INSTANTIATE_TEST_CASE_P(
    CategAccTests, CategoricalAccumulatorTest,
    ::testing::Values(
        CategParam{
            .naming_styles = {"Snake Case", "Pascal Case", "Camel Case", "Lower Case", "Unknown", "Snake Case",
                              "Camel Case", "Lower Case", "Lower Case"},
            .expected_counts =
                {{"Snake Case", 2}, {"Pascal Case", 1}, {"Camel Case", 2}, {"Lower Case", 3}, {"Unknown", 1}},
        },
        CategParam{
            .naming_styles = {"Snake Case", "Snake Case", "Snake Case"},
            .expected_counts = {{"Snake Case", 3}},
        },
        CategParam{
            .naming_styles = {"Pascal Case", "Camel Case", "Lower Case"},
            .expected_counts = {{"Pascal Case", 1}, {"Camel Case", 1}, {"Lower Case", 1}},
        },
        CategParam{
            .naming_styles = {},
            .expected_counts = {},
        },
        CategParam{
            .naming_styles = {"Unknown", "Unknown", "Unknown", "Unknown"},
            .expected_counts = {{"Unknown", 4}},
        }));

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
