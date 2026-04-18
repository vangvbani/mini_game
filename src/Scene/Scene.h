#ifndef SCENE_H
#define SCENE_H

#include <string>
#include <vector>


template<typename T>
using vec2D = std::vector<std::vector<T>>;

namespace Scenery
{

class Scene
{
public:
	Scene(int w, int h)
	: _width(w), _height(h) {}
	virtual ~Scene() = default;

	virtual void print() const = 0;

	int width () const { return _width; }
	int height() const { return _height; }

	enum class Dir
	{
		N,
		S,
		E,
		W,
	};

protected:
	
	enum class Assets
	{
		EMPTY = 0,
		WALL,
		SWITCH_OFF,
		SWITCH_ON,
		DOOR_PIVOT,
		DOOR_ROW,
		DOOR_COL,
	};

	std::string assets = 
	" #/\\+-|";   
	// (/ -> not open, \ -> open) 

	int _width;
	int _height;

};

}

#endif


