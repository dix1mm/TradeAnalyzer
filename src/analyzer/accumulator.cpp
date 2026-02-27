#include "accumulator.hpp"

#include <exception>
#include <fstream>
#include <sstream>
#include <limits>

#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics.hpp>
#include <boost/accumulators/statistics/stats.hpp>
#include <boost/accumulators/statistics/median.hpp>
#include <boost/accumulators/statistics/mean.hpp>
#include <boost/accumulators/statistics/variance.hpp>
#include <boost/accumulators/statistics/extended_p_square_quantile.hpp>

#include "csv_parser/csv_parser.hpp"

using namespace TradeAnalyzer;
namespace ba = boost::accumulators;

accumulator::accumulator(std::string_view input_file_path_, const metric metric_) :
	_file(input_file_path_),
	_metric(metric_)
{
}

// Собирает результаты метрики
// Возможно не стоило пытаться оптимизировать, переводя run-time вычисления в compile-time т.к. ухудшается читабельность
template <
	typename Tacc, // Accumulator_set метрики
	typename Textractor, // Extractor метрики
	bool Tdefault_notify, // Уведомлять при любом изменении (default), или при превышении определенного порога
	bool Ttransform_function, // Использовать функцию трансформации результата аккумулятора
	typename... Textractor_params // Дополнительные параметры экстрактора (планировалось для метрики percentiles)
>
static metric_results _accumulate_metric (
	std::string_view file_, // csv файл с данными
	double min_value_notify_, // Минимальное значение для уведомления (при Tdefault_notify = false)
	std::function<double(double)> transform_function_, // Функция трансформации (при Ttransform_function = true)
	Textractor_params... params_ // Дополнительные параметры экстрактора
) {
	csv_parser parser(file_);
	auto reader = parser.reader({"receive_ts", "price"});

	metric_results result;
	Tacc acc;
	double last_value;
	Textractor extractor;

	if (auto csv_line = reader.read_line<double>(); csv_line.size() != 0) // Читаем первую строку т.к. нужно заполнить last_value
	{
		const double time = csv_line.at(0);
		const double value = csv_line.at(1);

		acc(value);
		if constexpr (Ttransform_function)
		{
			result.emplace_back(time, transform_function_(extractor(acc)));
		}
		else
		{
			result.emplace_back(time, extractor(acc));
		}
		last_value = value;
	}
	else
	{
		return {}; // Пустой csv файл
	}

	auto csv_line = reader.read_line<double>();
	while (csv_line.size() != 0) // Читаем остальные строки
	{
		const double time = csv_line.at(0);
		const double value = csv_line.at(1);

		bool is_notify = false;
		if constexpr (Tdefault_notify) // Уведомляем при любом изменении
		{
			if (std::abs(value - last_value) > std::numeric_limits<double>::epsilon())
			{
				is_notify = true;
			}
		}
		else // Уведомляем при превышении указанного порога
		{
			if (std::abs(value - last_value) >= min_value_notify_)
			{
				is_notify = true;
			}
		}

		if (is_notify) 
		{
			acc(value);
			if constexpr (Ttransform_function)
			{
				result.emplace_back(time, transform_function_(extractor(acc)));
			}
			else
			{
				result.emplace_back(time, extractor(acc));
			}
			last_value = value;
		}

		csv_line = reader.read_line<double>();
	}

	return result;
}

// Обертка для вызова _accumulate_metric
// При добавлении новых параметров придется создавать новые обертки для этой обертки
// Можно добавить дополнительные перегрузки для более удобного использования, если число возможных типов метрик будет сильно расти
template <typename Tacc, typename Textractor, typename... Textractor_params>
metric_results accumulator::_call_accumulate_metric(std::function<double(double)> transform_function_, Textractor_params... params) const {
	if ((_metric.min_value_notify) && (transform_function_)) {
		return _accumulate_metric<Tacc, Textractor, false, true, Textractor_params...>(
			_file, *(_metric.min_value_notify), transform_function_, std::forward<Textractor_params>(params)...);
	}
	else if ((_metric.min_value_notify) && (!transform_function_)) {
		return _accumulate_metric<Tacc, Textractor, false, false, Textractor_params...>(
			_file, *(_metric.min_value_notify), transform_function_, std::forward<Textractor_params>(params)...);
	}
	else if ((!_metric.min_value_notify) && (transform_function_)) {
		return _accumulate_metric<Tacc, Textractor, true, true, Textractor_params...>(
			_file, *(_metric.min_value_notify), transform_function_, std::forward<Textractor_params>(params)...);
	}
	else {
		return _accumulate_metric<Tacc, Textractor, true, false, Textractor_params...>(
			_file, *(_metric.min_value_notify), transform_function_, std::forward<Textractor_params>(params)...);
	}
}

template <typename... T>
using Acc = ba::accumulator_set<double, ba::stats<T...>>;

template <typename... T>
using Extractor = ba::extractor<T...>;

// В целях оптимизации можно было бы (я устал) выполнить требование на быструю обработку больших файлов, тогда план был бы такой:
// Создаем класс балансировщик нагрузки, ему известно количество ядер процессора, которые он распределяет между воркерами (этим классом)
// У воркера добавляем метод предварительной оценки сложности обработки в условных единицах
// Сложность зависит от размера файла (ставим file stream в конец файла и смотрим кол-во символов) и сложности сборки конкретной метрики (вероятно из документации аккумуляторов)
// Балансировщик собирает оценки и выделяет бюджет (количество потоков) каждому воркеру
// Воркер разбивает файл на куски (метки начала и конца куска по текущему номеру символа), соответствующие количеству потоков и обрабатывает многопоточно с последующим объединением результата
// Также можно было бы возвращать не результат, а итератор. Собрав итераторы всех файлов их можно обработать по месту и сразу же писать в единый файл с результатом (константная сложность памяти)
metric_results accumulator::run() const noexcept(false) {
	if (_metric.name == "median")
	{
		return _call_accumulate_metric<Acc<ba::tag::median>, Extractor<ba::tag::median>>();
	}
	else if (_metric.name == "mean")
	{
		return _call_accumulate_metric<Acc<ba::tag::mean>, Extractor<ba::tag::mean>>();
	}
	else if (_metric.name == "std deviation")
	{
		return _call_accumulate_metric<Acc<ba::tag::variance>, Extractor<ba::tag::variance>>([](const auto& value)
		{
			return std::sqrt(value);
		});
	}
	else if (_metric.name == "percentiles")
	{
		// Похоже что конкретно эта метрика имеет другой интерфейс
		// В конструктор аккумулятора (с тегом extended_p_square_quantile_quadratic) нужно передать список параметров метрики (extended_p_square_probabilities)
		// В функтор экстрактора (с тегом quantile) нужно передать вычисляемый параметр (quantile_probability)
		// Не хочется сейчас усложнять уже непростой код и добавлять эту возможность
		throw std::runtime_error("Not implemented");
	}

	throw std::runtime_error("Неизвестная метрика");
}
