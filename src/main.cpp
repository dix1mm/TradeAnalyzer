#include "spdlog/spdlog.h"

#include "analyzer/analyzer.hpp"
#include "args_parser.hpp"
#include "cfg_parser.hpp"

using namespace TradeAnalyzer;

int main(int argc, char** argv)
{
	spdlog::info("Запуск приложения TradeAnalyzer v1.0.0");

	try
	{
		spdlog::info("Запуск парсера входящих параметров");
		args_parser args;
		auto cfg_path = args.cfg(argc, argv);

		spdlog::info("Запуск парсера конфигурации по пути: " + cfg_path);
		cfg_parser cfg(std::move(cfg_path));
		auto parsed_cfg = cfg.parsed_cfg();

		spdlog::info("Запуск анализатора конфигурации");
		analyzer a(std::move(parsed_cfg));
		a.run();
	}
	catch (const std::exception& e)
	{
		spdlog::error(e.what());
	}

	spdlog::info("Завершение работы");
	return 0;
}
