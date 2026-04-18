#ifndef ROOM_H
#define ROOM_H

#include <random>
#include <array>

#include "../../Scene.h"

namespace Scenery
{

class Room : public Scene
{
public:

	/*!
	* @brief 		
	*
	*/
	Room(int w, int h, int gridX, int gridY, unsigned seed);
	// single
	Room(int w, int h);

	void setWidth (int width)  { _width  = width; }
	void setHeight(int height) { _height = height;}

	void setOpen(Dir dir, bool open) 
	{ 
		_isOpen[static_cast<int>(dir)] = open;
	}

	bool isOpen(Dir dir) const 
	{
		return _isOpen[static_cast<int>(dir)];
	}

	void print() const;

	void drawTo(vec2D<Assets>& target, int offsetX, int offsetY) const;

private:
	int _gridX;
	int _gridY;

	std::array<bool, 4> _isOpen = {false, false, false, false,};

	unsigned _seed;
	std::mt19937 _rng;

	vec2D<Assets> _room;
	void initRoom();

	enum class CutDirs 
	{
		TL,
		TR,
		DL,
		DR,
		CE,
	};

	// cut side tobe a Trapezoid
	// topW -> downW : small -> big
	void cutSide(CutDirs dir, int height, int topW, int downW);

	void genRoom();

};

} // namespace Scenery

#endif


