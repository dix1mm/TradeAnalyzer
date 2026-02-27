#pragma once

#include <vector>
#include <string>
#include <filesystem>

#include "data/cfg.hpp"

namespace TradeAnalyzer {
	class analyzer { // Собирает аналитику - читает csv файлы, пишет результат сбора метрики в выходные файлы
	public:
		analyzer(const cfg);

		void run() const noexcept(false); // Запустить процесс сбора аналитики

	private:
		const cfg _cfg;

		std::vector<std::string> _create_input_file_list() const;
	};
} // namespace TradeAnalyzer
