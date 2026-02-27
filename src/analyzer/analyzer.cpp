#include "analyzer.hpp"

#include <filesystem>
#include <thread>
#include <fstream>
#include <exception>
#include <format>

#include "spdlog/spdlog.h"

#include "metric_packager.hpp"

using namespace TradeAnalyzer;
namespace fs = std::filesystem;

static void _create_dir(std::string_view dir_) {
	fs::path dir(dir_);
	if (!fs::exists(dir))
	{
		fs::create_directory(dir);
	}
}

// Собирает аналитику по метрике и записывает результат в файл
static void _analyze_and_write(const std::vector<std::string>& input_files_, std::string_view output_, const metric& metric_) {
	metric_results results;

	try
	{
		metric_packager packager;
		results = packager.run(input_files_, metric_);
	}
	catch (const std::exception& e)
	{
		spdlog::error(" - Ошибка сбора метрики {0}", metric_.name);
		return;
	}

	_create_dir(output_);
	_create_dir(std::format("{}/{}", output_, metric_.name));

	const std::string output_file = std::format("{}/{}/_result{}.csv", output_, metric_.name,
		metric_.min_value_notify ?
			" (" + std::to_string(*metric_.min_value_notify) + ")" :
			"");
	spdlog::info(" - Запись результатов метрики {0} в файл {1}", metric_.name, output_file);

	std::ofstream file(output_file);
	if (!file.is_open())
	{
		spdlog::error(" - Не открывается файл для записи: {0}", output_file);
		return;
	}

	file << std::fixed << std::setprecision(8);
	file << "receive_ts;price_" << metric_.name << '\n';
	for (const auto& value : results)
	{
		file << value.first << ';' << value.second << '\n';
	}

	file.close();
	spdlog::info(" - Запись в файл {0} завершена", output_file);
}

analyzer::analyzer(const cfg cfg_) :
	_cfg(std::move(cfg_))
{
}

void analyzer::run() const {
	const auto input_files = _create_input_file_list();
	spdlog::info("Найдено файлов: {0}", input_files.size());

	std::vector<std::jthread> threads;
	for (const auto& metric : _cfg.metrics)
	{
		threads.emplace_back(_analyze_and_write, std::cref(input_files), _cfg.output, std::cref(metric));
	}
}

std::vector<std::string> analyzer::_create_input_file_list() const { // Создаем список входяших csv файлов
	spdlog::info("Чтение папки {0}:", _cfg.input);
	auto input_folder = fs::path(_cfg.input);
	if ((!fs::exists(input_folder)) || (!fs::is_directory(input_folder))) {
		throw std::runtime_error("Ошибка чтения папки");
	}

	std::vector<std::string> result;

	for (const auto& entry : fs::directory_iterator(input_folder)) {
		if (entry.is_regular_file()) {
			const auto& masks = _cfg.filename_mask;
			const auto path = entry.path();

			// Проверяем файл на соответствие маске
			bool mask_match = false;

			if (masks.empty())
			{
				mask_match = true;
			}
			else if (path.extension().string() != ".csv")
			{
				mask_match = false;
			}
			else
			{
				for (const auto& mask : masks)
				{
					if (path.stem().string().find(mask) != std::string::npos)
					{
						mask_match = true;
						break;
					}
				}
			}

			if (mask_match)
			{
				result.push_back(entry.path().string());
			}
			else
			{
				spdlog::info(" - Пропускаем файл: {0}", entry.path().filename().string());
			}
		}
	}

	return result;
}
