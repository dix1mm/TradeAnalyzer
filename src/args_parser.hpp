#pragma once

#include <string>

namespace TradeAnalyzer {
	class args_parser { // Парсер аргументов запуска
	public:
		std::string cfg(int argc, char** argv) noexcept(false);
	};
} // namespace TradeAnalyzer
