/*
 * Created by Bruen Smith on 11/18/2026.
 *
 * i spent an uncomfortable amount of time
 * trying to do it the set wall way and i
 * think i am just gonna continue down the tutorial
 * because a room or two is manageable but a
 * dungeon is just not
 *
 */

// imports
#include "libtcod.hpp"
#include "Map.hpp"

// globals
static const int ROOM_MAX_SIZE = 12;
static const int ROOM_MIN_SIZE = 6;

Map::Map(int width, int height) : width(width),height(height) {
    tiles = new Tile[width * height];
    set_wall(30,22);
    set_wall(50,22);
    set_wall(60,22);
    set_wall(60, 23);
}

// new function to help create rooms by digging
// them out of an all wall map should be less time
// consuming and more automatic
void Map::dig(int x1, int y1, int x2, int y2) {
    // allows us to set x2 smaller than x1
    // this is helpful but not rly possible otherwise
    if (x2 < x1) {
        int tmp = x2;
        x2 = x1;
        x1 = tmp;
    }
    // should help with thin "rooms" aka walkways
    // same with Ys instead of Xs
    if (y2 < y1) {
        int tmp=y2;
        y2 = y1;
        y1 = tmp;
    }
    // this is the actual "dig" it just sets rectangles
    // to not wall so that i can easily set up rooms
    // simple nested for loop really
    for (int tile_x = x1; tile_x <= x2; tile_x++) {
        for (int tile_y = y1; tile_y <= y2; tile_y++) {
            tiles[tile_x + tile_y * width].can_walk = true;
        }
    }
}

// add the creat room function next

// delete the stuff we did above this
// aparrently super important dont want mem leaks
// ik its bad with mc so ig it makes sense
Map::~Map() {
    delete [] tiles;
}

// helps us with things like collision
// literally just checks if its a wall
bool Map::is_wall(int x, int y) const {
    return !tiles[x+y * width].can_walk;
}

// displays all the things we made above it
void Map::render() const {
    // define colors
    static const TCODColor dark_wall(0,0,100);
    static const TCODColor dark_ground(50,50,150);

    // scan the map and convert it to a 2d plane and set colors
    // for this we need a nested for loop for the width and height
    // pretty similar to python
    for (int x=0; x < width; x++) {
        for (int y=0; y < height; y++) {
            //finally write some shit to the console
            //still dont understand this the best but its how tcod
            // works so ig thats how i got to do it
            TCODConsole::root->setCharBackground(x,y, is_wall(x,y)
                ? dark_wall : dark_ground);
            // used ternary uh idk why tbh but i need the practice
            // ig it is shorter tho
        }
    }
}

