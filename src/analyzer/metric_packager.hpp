#pragma once

#include <cstdint>
#include <vector>
#include <string>

#include "data/metric.hpp"

namespace TradeAnalyzer {
	class metric_packager { // Упаковщик результатов сбора метрик
	public:
		// Собирает метрики со всех файлов и упаковывает их в единую коллекцию
		metric_results run(const std::vector<std::string>& input_files_, const metric&) noexcept(false);
	};
} // namespace TradeAnalyzer
