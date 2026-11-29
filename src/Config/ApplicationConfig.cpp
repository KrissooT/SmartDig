#include "ApplicationConfig.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <cassert>

ApplicationConfig::ApplicationConfig() {
	std::ifstream file(SMARTDIG_CONFIG_PATH);
	assert(file);

	nlohmann::json json = nlohmann::json::parse(file);
	windowSize.x = json["windowSize"][0];
	windowSize.y = json["windowSize"][1];
	windowTitle = json["windowTitle"];

}