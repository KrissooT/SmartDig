#ifndef EXCAVATOR_RENDERER_H
#define EXCAVATOR_RENDERER_H

#include <SFML/Graphics.hpp>
#include "Excavator.h"

class ExcavatorRenderer {

	public:
		explicit ExcavatorRenderer(const Excavator& excavator);

		void Draw(sf::RenderWindow& window);


	private:
		const Excavator& m_excavator;
};

#endif // !EXCAVATOR_RENDERER_H
