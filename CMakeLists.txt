cmake_minimum_required(VERSION 3.23)
project(TradeAnalyzer)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SOURCES
	src/analyzer/accumulator.cpp
	src/analyzer/analyzer.cpp
	src/analyzer/metric_packager.cpp
	src/csv_parser/csv_parser.cpp
	src/csv_parser/csv_reader.cpp
    src/args_parser.cpp
	src/cfg_parser.cpp
    src/main.cpp
)

include(FetchContent)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(tomlplusplus)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog
    GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(spdlog)

find_package(Boost REQUIRED COMPONENTS program_options)

add_executable(TradeAnalyzer ${SOURCES})
target_include_directories(TradeAnalyzer PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(TradeAnalyzer Boost::program_options)
target_link_libraries(TradeAnalyzer tomlplusplus::tomlplusplus)
target_link_libraries(TradeAnalyzer spdlog::spdlog)
