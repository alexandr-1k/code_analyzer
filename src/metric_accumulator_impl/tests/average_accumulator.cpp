#include "metric_accumulator_impl/average_accumulator.hpp"
#include "analyse.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_impl/metrics.hpp"
#include <gtest/gtest.h>
#include <numeric>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

struct AvParam {
    std::vector<int> lines_count;
};

class AverageAccumulatorTest : public ::testing::TestWithParam<AvParam> {
protected:
    void SetUp() override {
        accumulator.RegisterAccumulator(analyzer::metric::metric_impl::CodeLinesCountMetric::kName,
                                        std::make_unique<AverageAccumulator>());
    }
    MetricsAccumulator accumulator;
};

TEST_P(AverageAccumulatorTest, ComputesAverageCorrectly) {
    // Arrange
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

    auto &avg_accumulator = accumulator.template GetFinalizedAccumulator<AverageAccumulator>(
        analyzer::metric::metric_impl::CodeLinesCountMetric::kName);

    // Assert
    double expected_average =
        static_cast<double>(std::accumulate(param.lines_count.begin(), param.lines_count.end(), 0)) /
        param.lines_count.size();

    EXPECT_DOUBLE_EQ(avg_accumulator.Get(), expected_average);
}
// clang-format off
INSTANTIATE_TEST_CASE_P(
    AverageAccumulatorTests,
    AverageAccumulatorTest,
    ::testing::Values(
        AvParam{.lines_count={2, 4, 6}},
        AvParam{.lines_count={1, 3, 5, 7, 9}},
        AvParam{.lines_count={10, 20, 30}},
        AvParam{.lines_count={0, 0, 0}},
        AvParam{.lines_count={100, 200, 300, 400}}
    )
);
// clang-format on

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
