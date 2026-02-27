#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "csv_reader.hpp"

namespace TradeAnalyzer {
	class csv_parser { // Парсер csv файла
	public:
		csv_parser(std::string_view input_file_path_);

		csv_reader reader(const std::vector<std::string> fields_) const noexcept(false); // # Получить итератор по необходимым полям csv файла

	private:
		std::string_view _file;
	};
} // namespace TradeAnalyzer
