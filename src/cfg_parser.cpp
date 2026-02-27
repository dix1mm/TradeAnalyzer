#include "cfg_parser.hpp"

#include <vector>

#include <toml++/toml.hpp>

using namespace TradeAnalyzer;
using namespace std::literals;

cfg_parser::cfg_parser(std::string_view cfg_file_path_) : 
	_file(cfg_file_path_)
{
}

cfg cfg_parser::parsed_cfg() const {
	auto table = toml::parse_file(_file.data());
	cfg result;

	result.input = table["main"]["input"].value_or(""sv);
	result.output = table["main"]["output"].value_or("output"sv);
	
	const auto masks = table["main"]["filename_mask"].as_array();
	if (masks == nullptr)
	{
		return result;
	}

	masks->for_each([&](const auto& mask){
		if (auto maskValue = mask.value_or(""sv); maskValue != "")
		{
			result.filename_mask.push_back(maskValue);
		}
	});

	const auto metrics = table["main"]["metrics"].as_array();
	if (metrics == nullptr)
	{
		return result;
	}

	for (const auto& node : *metrics)
	{
		if (auto metric = node.as_table()) {
			auto name = (*metric)["name"].value<std::string_view>();
			if (!name)
			{
				continue; // Если у метрики не указано имя, то не имеет смысла разбирать дальше
			}
			auto& resultMetric = result.metrics.emplace_back();

			resultMetric.name = *name;
			if (auto min_value_notify = (*metric)["min_value_notify"].value<double>())
			{
				resultMetric.min_value_notify = *min_value_notify;
			}

			const auto metric_params = (*metric)["params"].as_array();
			if (metric_params == nullptr)
			{
				continue;
			}

			metric_params->for_each([&](const auto& metric_param){
				if (auto param_value = metric_param.value_or(""sv); param_value != "")
				{
					resultMetric.params.push_back(param_value);
				}
			});
		}
	}

	return result;
}
