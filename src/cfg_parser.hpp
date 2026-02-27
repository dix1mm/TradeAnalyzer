#pragma once

#include <string_view>

#include "data/cfg.hpp"

namespace TradeAnalyzer {
	class cfg_parser { // Парсер файла конфигурации
	public:
		cfg_parser(std::string_view cfg_file_path_);

		cfg parsed_cfg() const noexcept(false);

	private:
		std::string_view _file;
	};
} // namespace TradeAnalyzer
