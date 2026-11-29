#ifndef SMARTDIG_UI_H
#define SMARTDIG_UI_H

#include <string>

#include <SFML/Graphics.hpp>

class SmartDigUI {

	private:
		
		sf::Font font_;
		sf::Text text_;

	public:

		SmartDigUI();

		void updateDepth(float depth);
		void draw(sf::RenderWindow& window);

};

#endif // !SMARTDIG_UI_H
