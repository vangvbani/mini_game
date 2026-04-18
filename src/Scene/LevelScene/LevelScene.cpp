#include <iostream>
#include <memory>

#include <json/json.hpp>
#include "../../Utils/Logger/Logger.h"

#include "./LevelScene.h"

namespace Scenery
{

class LevelScene;

// Public
LevelScene::LevelScene(int gridCols, int gridRows, int cellW, int cellH, unsigned seed)
	: Scene(gridCols * cellW, gridRows * cellH), 
	_cellW(cellW), _cellH(cellH),
	_seed(seed), _rng(seed),
	_gridCols(gridCols), _gridRows(gridRows)
{
	auto& logger = Utils::Logger::getInstance();

	if (gridCols < 2 || gridRows < 2)
	{
		logger.error("Grid dimensions too small! Minimum is 2x2.");
		throw std::invalid_argument("\n");
	}

	if (cellW < 14 || cellH < 14)
	{
		logger.error("Rooms' size too small! Minimum is 10x10.");
		throw std::invalid_argument("\n");
	}


	logger.info("LevelScene constructor called. Grid:\n" +
		std::to_string(_gridCols) + "x" + 
	        std::to_string(_gridRows) +
		"\n, Tile size:\n" + 
	        std::to_string(cellW) + "x" + 
	        std::to_string(cellH) +
		"\n, Seed: " + std::to_string(_seed));



	initMap();
	placeRandomRoom(0.3f);
	connectRoom();
	drawToTileMap();

	logger.info("LevelScene generation completed!");
}

void LevelScene::print() const 
{
	auto& logger = Utils::Logger::getInstance();
	logger.info("Start print LevelScene!");

	for (const auto& row : _tileMap)
	{
		for (auto& cell : row)
			std::cout << assets[static_cast<int>(cell)];
		std::cout << '\n';
	}

	logger.info('\n' + grid_str() + "End of print!");
}

std::string LevelScene::grid_str() const 
{
	std::string str;
	for (int y = 0; y < _gridRows; ++ y)
	{
		for (int x = 0; x < _gridCols; ++ x)
		{
			if (_map[y][x])
			{
				str += 'R';
			}
			else
			{
				str += '.';
			}
		}
		str += '\n';
	}
	std::cout << "Room 网格：" << _gridCols << " * " << _gridRows << '\n';
	std::cout << "Level尺寸：" << _width << " * " << _height<< '\n';
	std::cout << "种子："      << _seed  << '\n';

	return str;
}

// Private


void LevelScene::initMap()
{
	_map.resize(_gridRows);
	for (int y = 0; y < _gridRows; ++ y)
	{
		_map[y].resize(_gridCols);
	}
}


void LevelScene::placeRandomRoom(float density)
{
	auto& logger = Utils::Logger::getInstance();
	logger.debug("placeRandomRoom started. density = " + std::to_string(density));

	std::uniform_real_distribution<float> prob(0.0f, 1.0f);
	std::uniform_int_distribution<int>    roomW(10, _cellW-4);
	std::uniform_int_distribution<int>    roomH(10, _cellH-4);

	auto createRoomAt = [&](int x, int y)
		{
			if (_map[y][x]) return ;
			int w = roomW(_rng);
			int h = roomH(_rng);

			unsigned seed = _rng();
			_map[y][x] = std::make_unique<Room> (w, h, x, y, seed);
		};

	// ----- step 1: least one Room for each Row -----

	// count how many Rooms for test.
	int count = 0;
	int rowCount = 0;
	for (int y = 0; y < _gridRows; ++ y)
	{
		bool hasRoom = false;
		for (int x = 0; x < _gridCols; ++ x)
		{
			if (_map[y][x]) { hasRoom = true; break; }
		}

		if (!hasRoom)
		{
			int x = std::uniform_int_distribution<int>(0, _gridCols - 1)(_rng);
			createRoomAt(x, y);
			rowCount ++, count ++;
		}
	}
	logger.debug("Row coverage ensured: " + std::to_string(rowCount));

	// ----- step 2: least one Room for each Col -----
	int colCount = 0;
	for (int x = 0; x < _gridCols; ++ x)
	{
		bool hasRoom = false;
		for (int y = 0; y < _gridRows; ++ y)
		{
			if (_map[y][x]) { hasRoom = true; break; }
		}

		if (!hasRoom)
		{
			int y = std::uniform_int_distribution<int>(0, _gridRows - 1)(_rng);
			createRoomAt(x, y);
			colCount ++, count ++;
		}
	}
	logger.debug("Col coverage ensured: " + std::to_string(colCount));

	// ----- step 3:  least (density * _gridRows * _gridCols) for whole map ----- 
	int extraRooms = 0;
	for (int y = 0; y < _gridRows; ++ y) {
		for (int x = 0; x < _gridCols; ++ x)
		{
			if (!_map[y][x] && prob(_rng) < density)
			{
				createRoomAt(x, y);
				extraRooms ++;
				count ++;
			}
		}
	}
	logger.debug("Extra Rooms placed by density: " + std::to_string(extraRooms));
	logger.debug("Total Rooms placed: " + std::to_string(count));
}

/* connectedRoom(): after use placeRandomRoom(float density), connected these Rooms S.T.
 * 1. each Room can get other Room on _tileMap.
 * 2. 
 *
 */
void LevelScene::connectRoom()
{
	auto& logger = Utils::Logger::getInstance();
	logger.debug("connectRoom started.");

	std::vector<std::pair<int, int>> rooms;
	for (int y = 0; y < _gridRows; ++ y)
		for (int x = 0; x < _gridCols; ++ x)
			if (_map[y][x])
				rooms.emplace_back(x, y);

	if (rooms.size() < 2) 
	{
		logger.warn("Not enough Rooms to connect (found " + std::to_string(rooms.size()) + "). Skipping connection!");
		return ;
	}

	logger.info("Connecting " + std::to_string(rooms.size()) + " Rooms...");

	std::vector<bool> connected(rooms.size(), false);
	connected[0] = true;

	size_t connectionCount = 0;
	for (size_t connectedCount = 1; connectedCount < rooms.size(); ++ connectedCount)
	{
		int minDist = std::numeric_limits<int>::max();
		int fromIdx = -1, toIdx = -1;

		for (size_t i = 0; i < rooms.size(); ++ i)
		{
			if (!connected[i]) continue;
			for (size_t j = 0; j < rooms.size(); ++ j)
			{
				if (connected[j]) continue;
				int dx = rooms[i].first   -   rooms[j].first;
				int dy = rooms[i].second  -   rooms[j].second;

				int dist = abs(dx) + abs(dy);
				if (dist < minDist)
				{
					minDist = dist;
					fromIdx = i;
					toIdx   = j;
				}
			}
		}

		if (fromIdx == -1) break;
		connected[toIdx] = true;

		addConnection(rooms[fromIdx].first,     rooms[fromIdx].second,
		rooms[toIdx  ].first,  	rooms[toIdx  ].second);

		connectionCount ++;
	}

	logger.debug("connectRoom finished. Connections established: " + std::to_string(connectionCount));
}

void LevelScene::addConnection(int x1, int y1,
			       int x2, int y2)
{
	auto& logger = Utils::Logger::getInstance();
	logger.debug("addConnection started.");

	if (x1 == x2 && y1 == y2)
	{
		logger.error("Cannot connect 2 same point!");
	}

	if (x1 < x2)
	{
		_map[y1][x1]->setOpen(Dir::E, true);
		_map[y2][x2]->setOpen(Dir::W, true);
	} else 
	if (x2 < x1)
	{
		_map[y1][x1]->setOpen(Dir::W, true);
		_map[y2][x2]->setOpen(Dir::E, true);
	}  

	if (y1 < y2)
	{
		_map[y1][x1]->setOpen(Dir::S, true);
		_map[y2][x2]->setOpen(Dir::N, true);

	} else
	if (y2 < y1)
	{
		_map[y1][x1]->setOpen(Dir::N, true);
		_map[y2][x2]->setOpen(Dir::S, true);
	}

}

void LevelScene::drawToTileMap()
{
	_tileMap.assign(_height, std::vector<Assets> (_width, Assets::EMPTY));

	for (int y = 0; y < _gridRows; ++ y) {
		for (int x = 0; x < _gridCols; ++ x)
		{
			if (_map[y][x])
			{
				if (_map[y][x])
				{
					int offsetX = x * (_width  / _gridCols);
					int offsetY = y * (_height / _gridRows);
					_map[y][x]->drawTo(_tileMap, offsetX, offsetY);
				}
			}
		}
	}
}


} // namespace Scenery












