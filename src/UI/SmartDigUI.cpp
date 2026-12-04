#include "SmartDigUI.h"

#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

SmartDigUI::SmartDigUI()
	:font_("Content/Fonts/SmartDigUIFont.ttf"),
	currentDepthTitle_(font_),
	currentDepth_(font_),
	targetDepthTitle_(font_),
	targetDepth_(font_),
	deviationTitle_(font_),
	deviation_(font_)
{
	//Current Depth
	currentDepthTitle_.setCharacterSize(24);
	currentDepthTitle_.setFillColor(sf::Color::White);
	currentDepthTitle_.setString("CURRENT DEPTH");

	currentDepth_.setCharacterSize(24);
	currentDepth_.setFillColor(sf::Color::Yellow);

	//Target Depth
	targetDepthTitle_.setCharacterSize(24);
	targetDepthTitle_.setFillColor(sf::Color::White);
	targetDepthTitle_.setString("TARGET DEPTH");

	targetDepth_.setCharacterSize(24);
	targetDepth_.setFillColor(sf::Color::Yellow);

	//Deviation
	deviationTitle_.setCharacterSize(24);
	deviationTitle_.setFillColor(sf::Color::White);
	deviationTitle_.setString("DEVIATION");

	deviation_.setCharacterSize(24);
	deviation_.setFillColor(sf::Color::Yellow);

}

void SmartDigUI::updateMeasurement(sf::Text& textObject, float value) {
	std::ostringstream ostr;

	ostr << std::fixed << std::setprecision(2);


	if (std::abs(value) < 1000) {
		value /= 10;
		ostr << value << " cm";
	}
	else {
		value /= 1000;
		ostr << value << " m";
	}

	std::string text = ostr.str();

	textObject.setString(text);
}

void SmartDigUI::updateDepth(float depth) {
	updateMeasurement(currentDepth_, depth);
}

void SmartDigUI::setTargetDepth(float targetDepth) {
	updateMeasurement(targetDepth_, targetDepth);
}

void SmartDigUI::updateDeviation(float deviation) {
	updateMeasurement(deviation_, deviation);
}

void SmartDigUI::draw(sf::RenderWindow& window) {

	const sf::Vector2u windowSize = window.getSize();

	//Current Depth
	const sf::FloatRect currentDepthTitleBounds = currentDepthTitle_.getLocalBounds();
	const sf::FloatRect currentDepthBounds = currentDepth_.getLocalBounds();

	//TargetDepth
	const sf::FloatRect targetDepthTitleBounds = targetDepthTitle_.getLocalBounds();
	const sf::FloatRect targetDepthBounds = targetDepth_.getLocalBounds();
	
	//Deviation
	const sf::FloatRect deviationTitleBounds = deviationTitle_.getLocalBounds();
	const sf::FloatRect deviationBounds = deviation_.getLocalBounds();

	//Current Depth
	currentDepthTitle_.setPosition({
		windowSize.x - currentDepthTitleBounds.size.x - 20.0f,
		5.0f
		});

	currentDepth_.setPosition({
		windowSize.x - currentDepthBounds.size.x - 50.0f,
		35.0f
		});


	//Target Depth
	targetDepthTitle_.setPosition({
	windowSize.x - targetDepthTitleBounds.size.x - 20.0f,
	70.0f
		});

	targetDepth_.setPosition({
		windowSize.x - targetDepthBounds.size.x - 35.0f,
		105.0f
		});

	//Deviation

	deviationTitle_.setPosition({
	windowSize.x - deviationTitleBounds.size.x - 20.0f,
	140.0f
		});

	deviation_.setPosition({
		windowSize.x - deviationBounds.size.x - 35.0f,
		175.0f
		});

	//Current Depth
	window.draw(currentDepthTitle_);
	window.draw(currentDepth_);

	//Target Depth
	window.draw(targetDepthTitle_);
	window.draw(targetDepth_);

	//Deviation
	window.draw(deviationTitle_);
	window.draw(deviation_);
}