#include "csv_parser.hpp"

#include <fstream>
#include <sstream>
#include <exception>
#include <vector>

using namespace TradeAnalyzer;

csv_parser::csv_parser(std::string_view input_file_path_) :
	_file(input_file_path_)
{
}

csv_reader csv_parser::reader(const std::vector<std::string> fields_) const {
	std::ifstream file(_file.data(), std::ios::in);
	if (!file.is_open())
	{
		throw std::runtime_error("Файл " + std::string(_file) + " не может быть открыт");
	}

	std::string line;
	std::string value;
	std::getline(file, line);
	std::stringstream ss(line);
	std::vector<std::string> file_fields;
	while (std::getline(ss, value, ';'))
	{
		file_fields.push_back(std::move(value));
	}

	std::vector<size_t> field_indices; // Индексы запрашиваемых полей в файле
	for (size_t i = 0; i < fields_.size(); ++i)
	{
		for (size_t j = 0; j < file_fields.size(); ++j)
		{
			if (fields_[i] == file_fields[j])
			{
				field_indices.push_back(j);
				break;
			}
		}
	}
	if (field_indices.size() != fields_.size())
	{
		throw std::runtime_error("Не все запрашиваемые поля существуют в файле " + std::string(_file));
	}

	return csv_reader(std::move(file), std::move(field_indices));
}
