
/*
* start date : 26/4/16
*
* 1. to create .json to control data .
*
*
*
*/


#include <iostream>
#include <vector>

#include "./src/Scene/LevelScene/LevelScene.h"

#include "./src/Utils/Logger/Logger.h"

template<typename T>
using vec2D = std::vector<std::vector<T>>;

int main()
{
	auto& logger = Utils::Logger::getInstance();
	logger.openHistoryFile("./history/history.log");

	try
	{
		Scenery::LevelScene level(3, 4, 14, 14);
		level.print();

	} catch(const std::invalid_argument& e) 
	{
		std::cerr << "Failed!" << e.what() << std::endl;
		return 1;
	}

	return 0;
}




