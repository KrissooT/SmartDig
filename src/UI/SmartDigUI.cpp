#include "SmartDigUI.h"

SmartDigUI::SmartDigUI()
	:font_("Content/Fonts/SmartDigUIFont.ttf"),
	 text_(font_)
{

	text_.setCharacterSize(24);
	text_.setFillColor(sf::Color::Yellow);

}

void SmartDigUI::updateDepth(float depth) {
	text_.setString(std::to_string(depth));
}

void SmartDigUI::draw(sf::RenderWindow& window) {

	const sf::Vector2u windowSize = window.getSize();
	const sf::FloatRect textBounds = text_.getLocalBounds();

	text_.setPosition({
		windowSize.x - textBounds.size.x - 20.0f,
		20.0f
		});


	window.draw(text_);
}