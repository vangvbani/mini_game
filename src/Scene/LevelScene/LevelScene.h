#ifndef LEVEL_SCENE_H
#define LEVEL_SCENE_H


#include <random>
#include <memory>

#include "../Scene.h"
#include "./Room/Room.h"


namespace Scenery
{

/*! 
 * @class LevelScene
 * @brief Manages the layout and connectivity of rooms in a dungeon level.
 *
 * Responsibilities:
 * - Places rooms on a logical grid with guaranteed row/column coverage.
 * - Connects rooms by marking door openings.
 * - Provides textual visualization of the logical grid and final tilemap.
 */
class LevelScene : public Scene
{
public:
	/*! 
	 * @brief Constructs a level scene with a logical room grid and tile dimensions.
	 * @param gridCols   Number of room slots horizontally (columns in the logical grid).
	 * @param gridRows   Number of room slots vertically (rows in the logical grid).
	 * @param cellWidth  Width in tiles of each logical grid cell.
	 * @param cellHeight Height in tiles of each logical grid cell.
	 * @param seed       Random seed for reproducible generation (default: random device).
	 */
	LevelScene(int gridCols, int gridRows, int cellWidth, int cellHeight,
	    unsigned seed = std::random_device{}());

	/*! 
	 * @brief Prints the final tile-level map (walls, floors, doors) to the console.
	 */
	void print() const override;

	/*!
	 * @brief Prints the logical room grid to the console.
	 * @details Displays 'R' for a room cell and '.' for an empty cell,
	 *          followed by grid dimensions and the random seed.
	 */
	std::string grid_str() const;

private:
	/*! @var Dimensions of the logical room grid (columns × rows). */
	int _gridCols;
	int _gridRows;

	/*! @var */
	int _cellW, _cellH;

	/*! @var Logical grid holding Room instances (nullptr where no room exists). */
	vec2D<std::unique_ptr<Room>> _map;

	/*! @var Final tile-level representation of the entire level (walls, floors, doors). */
	vec2D<Assets> _tileMap;

	/*! @var Random number engine for reproducible generation. */
	std::mt19937 _rng;

	/*! @var Master seed used to initialize the random engine. */
	unsigned _seed;

	/*!
	 * @brief Initializes the logical room grid to the correct dimensions.
	 * @details Resizes `_map` to `_gridRows` × `_gridCols` and fills it with nullptr.
	 */
	void initMap();

	/*!
	 * @brief Populates the logical grid with rooms, ensuring full connectivity potential.
	 *
	 * The placement follows a three-step process:
	 * 1. Guarantees at least one room in every row (random column).
	 * 2. Guarantees at least one room in every column (random row).
	 * 3. Fills remaining empty cells with probability @p density.
	 *
	 * @param density Probability (0.0 ~ 1.0) of placing an extra room in each empty cell.
	 */
	void placeRandomRoom(float density);

	/*!
	 * @brief Connects all placed rooms into a single navigable graph.
	 *
	 * Uses a greedy distance-based algorithm (similar to Prim) to build a spanning tree
	 * over the room positions. For each connection, determines the appropriate door
	 * directions and marks the corresponding openings on the involved Room objects.
	 */
	void connectRoom();

	/*!
	 * @brief Marks door openings between two adjacent rooms.
	 *
	 * Determines the relative direction (N/S/E/W) based on the logical grid
	 * coordinates (@p x1, @p y1) and (@p x2, @p y2), then calls Room::setOpen()
	 * on both rooms. Diagonal connections will open two perpendicular doors.
	 *
	 * @param x1, y1 Logical coordinates of the first room.
	 * @param x2, y2 Logical coordinates of the second room.
	 */
	void addConnection(int x1, int y1, int x2, int y2);

	/*!
	* @brief draw all element to _tileMap for show on console.
	*
	*/
	void drawToTileMap();
};

} // namespace Scenery

#endif // LEVEL_SCENE_H
