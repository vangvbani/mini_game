
#include <iostream>
#include <string>
#include <random>
#include <algorithm>

#include "./Room.h"
#include "../../../Utils/Logger/Logger.h"

namespace Scenery
{

// Public
// Other Scene use -> _grid for where it is
Room::Room(int w, int h, int gridX, int gridY, unsigned seed) 
	: Scene(w, h), _gridX(gridX), _gridY(gridY), 
	_seed(seed), _rng(_seed)
{
	auto& logger = Utils::Logger::getInstance();
	if (w < 10 || h < 10) 
	{
		logger.error("Rooms' size too small! Minimum is 10x10.");

		throw("\n");
	}

	initRoom();
	genRoom();
}

// single
Room::Room(int w, int h) 
	: Scene(w, h), 
	_seed(std::random_device{}()), _rng(_seed)
{
	auto& logger = Utils::Logger::getInstance();
	if (w < 10 || h < 10) 
	{
		logger.error("Rooms' size too small! Minimum is 10x10.");

		throw("\n");
	}

	initRoom();
	genRoom();
}

void Room::print() const 
{
	auto& logger = Utils::Logger::getInstance();

	for (const auto& row : _room)
	{
		for (auto& cell : row)
		std::cout << assets[(int)cell];
		std::cout << '\n';
	}

	logger.info(std::string("\n房间大小：\n") + 
		"      width:"  + std::to_string(_width)  + '\n' +
		"      height:" + std::to_string(_height) + '\n' +
	     	"随机种子："    + std::to_string(_seed));
}




void Room::initRoom()
{
	_room.assign(_height, std::vector<Assets> (_width, Assets::EMPTY));
	for (int x = 0; x < _width; ++ x)
	{
		for (int y = 0; y < _height; ++ y)
			if (x == 0 || x == _width-1 || 
				y == 0 || y == _height-1)
			{
				_room[y][x] = Assets::WALL;
			}
	}
}

void Room::drawTo(vec2D<Assets>& target, int offsetX, int offsetY) const
{
	for (int y = 0; y < _height; ++ y) {
		for (int x = 0; x < _width; ++ x)
		{
			int targetX = offsetX + x;
			int targetY = offsetY + y;

			if (targetY > -1 && targetY < static_cast<int>(target.size()) &&
      			    targetX > -1 && targetX < static_cast<int>(target[0].size()))
			{
				target[targetY][targetX] = _room[y][x];
			}
		}
	}
}

// private

// cut side tobe a Trapezoid
// topW -> downW : small -> big
void Room::cutSide(CutDirs dir, int height, int topW, int downW)
{
	if (height < 2) return;

	for (int y = 0; y < height; ++y) {
		int cutW = downW + (topW - downW) * y / (height - 1);
		for (int x = 0; x < cutW; ++x) {
			int _x, _y;
			switch (dir) {
				case CutDirs::TL: 
					_x = x;			_y = y; 
					break;
				case CutDirs::TR: 
					_x = _width - 1 - x; 	_y = y; 
					break;
				case CutDirs::DL: 
					_x = x;           	_y = _height - 1 - y; 
					break;
				case CutDirs::DR: 
					_x = _width - 1 - x; 	_y = _height - 1 - y; 
					break;

				default: continue;
			}
			Assets value = (x == cutW - 1) ? Assets::WALL : Assets::EMPTY;
			if (_x >= 0 && _x < _width && _y >= 0 && _y < _height)
				_room[_y][_x] = value;
		}
	}
}

void Room::genRoom()
{
	std::discrete_distribution<int> cutTimesDist({1, 5, 5, 5}); // 0 -> 3个
	int cuts = cutTimesDist(_rng);
	std::vector<CutDirs> cutDirs = 
		{
			CutDirs::TL,
			CutDirs::TR,
			CutDirs::DL,
			CutDirs::DR,
		};

	std::shuffle(cutDirs.begin(), cutDirs.end(), _rng);

	int cutSize = std::min(_width, _height) / 3;
	if (cutSize < 2) cutSize = 2;

	for (int i = 0; i < cuts; ++ i)
	{
		// topW -> downW : small -> big
		std::uniform_int_distribution<int> heightDist(3, std::min(_width, _height) / 3 * 2);
		int cutH = heightDist(_rng);

		std::uniform_int_distribution<int> topDist(1, 3);
		int topW = topDist(_rng);

		int maxDown = std::max(topW + 1, std::min(_width, _height) / 4);
		std::uniform_int_distribution<int> downDist(topW + 1, maxDown);
		int downW = downDist(_rng);

		cutSide(cutDirs[i], cutH, topW, downW);
	}
}

} // namespace Scenery



