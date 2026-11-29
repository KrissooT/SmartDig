#pragma once

#include <SFML/System/Vector2.hpp>

#include <string>

struct ApplicationConfig {
	std::string windowTitle;
	sf::Vector2u windowSize;

	ApplicationConfig();
};

inline ApplicationConfig gConfig;