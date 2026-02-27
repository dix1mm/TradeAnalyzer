#include "csv_reader.hpp"

#include <sstream>
#include <exception>
#include <algorithm>
#include <iterator>

using namespace TradeAnalyzer;

csv_reader::csv_reader(std::ifstream file_, const std::vector<size_t> fields_) : 
	_file(std::move(file_)),
	_fields(std::move(fields_))
{
}

csv_reader::~csv_reader()
{
	_file.close();
}

template <>
std::vector<std::string> csv_reader::read_line() {
	std::string line;
	std::string value;
	std::getline(_file, line);
	std::stringstream ss(line);
	size_t file_field_index = 0;
	size_t internal_field_index = 0;

	std::vector<std::string> values;
	while (std::getline(ss, value, ';'))
	{
		if (file_field_index == _fields[internal_field_index])
		{
			values.push_back(std::move(value));
			++internal_field_index;
		}
		++file_field_index;
	}

	if (values.empty()) // Данные кончились
	{
		_file.seekg(0, std::ios_base::beg); // Читаем файл повторно (если того требует бизнес логика)
		return {};
	}

	if (internal_field_index != _fields.size())
	{
		throw std::runtime_error("Отсутствует запрашиваемое значение поля");
	}

	return values;
}

template <>
std::vector<double> csv_reader::read_line() {
	const auto string_data = read_line();
	std::vector<double> result;
	std::transform(string_data.begin(), string_data.end(), std::back_inserter(result), [](const std::string& data)
	{
		return std::stod(data);
	});
	return result;
}

template std::vector<std::string> csv_reader::read_line();
template std::vector<double> csv_reader::read_line();
