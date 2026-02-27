#pragma once

#include <fstream>
#include <vector>
#include <string>

namespace TradeAnalyzer {
	class csv_reader { // Читальщик (итератор) csv файла
	public:
		csv_reader(std::ifstream file_, const std::vector<size_t> fields_); // Параметры: открытый файл, индексы полей для чтения
		~csv_reader();

		template <typename T = std::string>
		std::vector<T> read_line() noexcept(false); // Получить значения полей текущей итерации, пустой вектор значит данные кончились

	private:
		std::ifstream _file;
		const std::vector<size_t> _fields;
	};
} // namespace TradeAnalyzer
