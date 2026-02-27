#include "args_parser.hpp"

#include <boost/program_options.hpp>

using namespace TradeAnalyzer;

std::string args_parser::cfg(int argc, char** argv) {
	namespace po = boost::program_options;
	po::options_description desc("Options");
	desc.add_options()
		("cfg,config,c", po::value<std::string>(), "set configuration file path")
	;
	boost::program_options::variables_map vm;
	po::store(po::parse_command_line(argc, argv, desc), vm);
	po::notify(vm);

	return (vm.count("cfg")) ? vm["cfg"].as<std::string>() : "config.toml";
}
