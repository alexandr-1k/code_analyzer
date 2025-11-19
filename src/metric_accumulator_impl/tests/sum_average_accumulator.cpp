#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include "analyse.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_impl/metrics.hpp"
#include "gtest/gtest.h"
#include <cmath>
#include <gtest/gtest.h>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

struct SumAvParam {
    std::vector<int> lines_count;
    SumAverageAccumulator::SumAverage expected;
};

class SumAverageAccumulatorTest : public ::testing::TestWithParam<SumAvParam> {
protected:
    void SetUp() override {
        accumulator.RegisterAccumulator(analyzer::metric::metric_impl::CodeLinesCountMetric::kName,
                                        std::make_unique<SumAverageAccumulator>());
    }
    MetricsAccumulator accumulator;
};

TEST_P(SumAverageAccumulatorTest, ComputesSumAvCorrectly) {
    auto param = GetParam();

    auto results = param.lines_count | rv::transform([](int line_count) {
                       analyzer::metric::MetricResult result;
                       result.metric_name = analyzer::metric::metric_impl::CodeLinesCountMetric::kName;
                       result.value = line_count;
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

    auto &sum_avg_accumulator = accumulator.template GetFinalizedAccumulator<SumAverageAccumulator>(
        analyzer::metric::metric_impl::CodeLinesCountMetric::kName);

    // Assert
    auto actual = sum_avg_accumulator.Get();
    EXPECT_EQ(actual.sum, param.expected.sum);
    EXPECT_DOUBLE_EQ(actual.average, param.expected.average);
}

// clang-format off
INSTANTIATE_TEST_CASE_P(
    SumAverageAccumulatorTests, SumAverageAccumulatorTest,
    ::testing::Values(
        SumAvParam{{10, 20, 30}, SumAverageAccumulator::SumAverage{60, 20.0}},
        SumAvParam{{0, 0, 0}, SumAverageAccumulator::SumAverage{0, 0.0}},
        SumAvParam{{5}, SumAverageAccumulator::SumAverage{5, 5.0}},
        SumAvParam{{}, SumAverageAccumulator::SumAverage{0, 0.0}},
        SumAvParam{{1, 0, 3, 0, 5}, SumAverageAccumulator::SumAverage{9, 1.8}}
    )
);
// clang-format on

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
