#ifndef SMARTDIG_UI_H
#define SMARTDIG_UI_H

#include <SFML/Graphics.hpp>

#include "SystemStatus.h"

class SmartDigUI {

	private:
		
		sf::Font font_;

		//Current Depth
		sf::Text currentDepthTitle_;
		sf::Text currentDepth_;

		//Target Depth
		sf::Text targetDepthTitle_;
		sf::Text targetDepth_;

		//Deviation
		sf::Text deviationTitle_;
		sf::Text deviation_;

		// Sensor Status
		sf::Text sensorStatusTitle_;
		sf::Text sensorStatus_;

		void updateMeasurement(sf::Text& textObject, float value);

	public:

		SmartDigUI();

		void updateDepth(float depth);
		void updateDeviation(float deviation);
		void setTargetDepth(float targetDepth);
		void setSensorStatus(SystemStatus status);
		void setMeasurementsAvailable(bool available);
		void draw(sf::RenderWindow& window);

};

#endif // !SMARTDIG_UI_H
