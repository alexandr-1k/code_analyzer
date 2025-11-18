#include "metric.hpp"

#include <unistd.h>

#include <algorithm>
#include <vector>

#include "function.hpp"

namespace analyzer::metric {
void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) { metrics.push_back(std::move(metric)); }

/**
 * @brief Вычисляет все зарегистрированные метрики для заданной функции.
 *
 * Эта функция применяет каждый метрический объект из контейнера `metrics`
 * к переданной функции `func` и собирает результаты в вектор.
 */
MetricResults MetricExtractor::Get(const function::Function &func) const {
    MetricResults results;
    std::ranges::transform(metrics, std::back_inserter(results),
                           [&func](const auto &metric) { return metric->Calculate(func); });
    return results;
}

}  // namespace analyzer::metric
