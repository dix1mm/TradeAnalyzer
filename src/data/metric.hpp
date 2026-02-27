#pragma once

#include <cstdint>
#include <string_view>
#include <vector>
#include <optional>

namespace TradeAnalyzer {
	using metric_results = std::vector<std::pair<uint64_t, double>>; // Результаты сбора метрики - пары временных меток и значений

	struct metric { // Метрика
		std::string_view name; // Название
		std::optional<double> min_value_notify; // Минимальное значение для уведомления об изменении
		std::vector<std::string_view> params; // Дополнительные параметры (планировалось для метрики percentiles)
	};
} // namespace TradeAnalyzer
