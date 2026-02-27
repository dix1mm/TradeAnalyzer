#pragma once

#include <string_view>
#include <vector>

#include "metric.hpp"

namespace TradeAnalyzer {
	struct cfg { // Конфигурация
		std::string_view input; // Путь к папке	с входящими csv файлами
		std::string_view output; // Путь к папке с результатами
		std::vector<std::string_view> filename_mask; // Маска csv файлов для обработки
		std::vector<metric> metrics; // Собираемые метрики
	};
} // namespace TradeAnalyzer
