#include "metric_packager.hpp"

#include <future>
#include <algorithm>
#include <iterator>
#include <execution>

#include "spdlog/spdlog.h"

#include "accumulator.hpp"

using namespace TradeAnalyzer;

static std::string _create_metric_log_message(const metric& metric_) {
	return std::string(metric_.name) + ((metric_.min_value_notify) ?
		"(" + std::to_string(*metric_.min_value_notify) + ")" :
		"");
}

// Собираем метрику по одному файлу
static metric_results _run_accumulator(const std::string& input_file_, const metric& metric_) {
	spdlog::info(" - Запуск сбора метрики {0} в файле {1}", _create_metric_log_message(metric_), input_file_);
	accumulator acc(input_file_, metric_);
	return acc.run();
}

metric_results metric_packager::run(const std::vector<std::string>& input_files_, const metric& metric_) {
	if (input_files_.size() == 0)
	{
		return {}; // Нет файлов
	}

	std::vector<std::future<metric_results>> metric_futures; // Результаты метрик
	metric_futures.reserve(input_files_.size());

	// Запускаем сбор метрики во всех файлах
	for (const auto& input_file : input_files_)
	{
		metric_futures.emplace_back(std::async(std::launch::async, _run_accumulator, std::cref(input_file), std::cref(metric_)));
	}

	// Собираем метрику с единственного файла
	if (metric_futures.size() == 1)
	{
		try
		{
			return metric_futures[0].get();
		}
		catch (const std::exception& e)
		{
			spdlog::error("Ошибка при сборе метрики {0}: {1}", _create_metric_log_message(metric_), e.what());
			return {};
		}
	}

	// Объединяем результаты сбора метрики
	metric_results merged_result;
	for (auto& metric_future : metric_futures)
	{
		// Объединяем все результаты метрик в одну большую коллекцию
		// Возможно быстрее чем std::merge по парам (но все еще медленно в целом)
		try
		{
			auto extracted_result = metric_future.get();
			// Возможно тут лучше сработает boost::join для объединения итераторов векторов, чтобы избежать перекладывания
			std::move(extracted_result.begin(), extracted_result.end(), std::back_inserter(merged_result));
		}
		catch(const std::exception& e)
		{
			spdlog::error("Ошибка при сборе метрики {0}: {1}", _create_metric_log_message(metric_), e.what());
		}
	}
	std::sort(std::execution::par, merged_result.begin(), merged_result.end(), [](const auto& a, const auto& b)
	{
		return a.first < b.first; // Сортируем по отметке времени
	});

	return merged_result;
}
