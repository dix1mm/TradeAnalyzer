#pragma once

#include <cstdint>
#include <vector>
#include <string_view>
#include <functional>

#include <data/metric.hpp>

namespace TradeAnalyzer {
	class accumulator { // Вычисляет метрику по данным из csv файла
	public:
		accumulator(std::string_view input_file_path_, const metric);

		metric_results run() const noexcept(false); // Получить результат метрики - пары временных меток и значений

	private:
		std::string_view _file;
		const metric _metric;
		
		template <typename, typename, typename... Textractor_params>
		metric_results _call_accumulate_metric(std::function<double(double)> = nullptr, Textractor_params...) const noexcept(false);
	};
} // namespace TradeAnalyzer
