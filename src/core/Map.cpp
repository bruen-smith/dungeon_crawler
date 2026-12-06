/*
 * Created by Bruen Smith on 11/18/2026.
 *
 * I spent an uncomfortable amount of time
 * trying to do it the set wall way and I
 * think I am just going to continue down the tutorial
 * because a room or two is manageable but a
 * dungeon isn't.
 *
 */

// imports
#include "libtcod.hpp"
#include "core/Map.hpp"
#include "core/Actor.hpp"
#include "core/Engine.hpp"

// globals
static const int ROOM_MAX_SIZE = 12;
static const int ROOM_MIN_SIZE = 6;

// helper class
// has to be above everything that uses it
class BspListener : public ITCODBspCallback {
private:
    Map &map; // map for digging
    int room_num; // room # like a hotel
    int last_x, last_y;
public:
    BspListener(Map &map):map(map), room_num(0) {}
    bool visitNode(TCODBsp *node, void *user_data) {
        if (node->isLeaf()) {
            int x,y,w,h;
            // dig that thing
            TCODRandom *rng=TCODRandom::getInstance();
            w=rng->getInt(ROOM_MIN_SIZE, node->w-2);
            h=rng->getInt(ROOM_MIN_SIZE, node->h-2);
            x=rng->getInt(node->x+1, node->x+node->w-w-1);
            y=rng->getInt(node->y+1, node->y+node->h-h-1);
            map.create_room(room_num == 0, x, y, x+w-1, y+h-1);
            if (room_num != 0) {
                // dig the hallways
                map.dig(last_x, last_y, x+w/2, last_y);
                map.dig(x+w/2, last_y, x+w/2, y+h/2);
            }
            last_x = x+w/2;
            last_y = y+h/2;
            room_num++;
        }
        return true;
    }
};

Map::Map(int width, int height) : width(width),height(height) {
    tiles=new Tile[width*height];
    TCODBsp bsp(0,0,width,height);
    bsp.splitRecursive(nullptr,8,
        ROOM_MAX_SIZE,ROOM_MAX_SIZE,
        1.5f,1.5f);
    BspListener listener(*this);
    bsp.traverseInvertedLevelOrder(&listener,nullptr);
}

// new function to help create rooms by digging
// them out of an all wall map should be less time-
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
    // to not wall so that I can easily set up rooms
    // simple nested for loop really
    for (int tile_x = x1; tile_x <= x2; tile_x++) {
        for (int tile_y = y1; tile_y <= y2; tile_y++) {
            tiles[tile_x + tile_y * width].can_walk = true;
        }
    }
}

// function uses dig to actually make the room
void Map::create_room(bool first, int x1, int y1, int x2, int y2) {
    dig(x1, y1, x2,y2);
    if (first) {
        // put the player in the first room
        engine.player->x=(x1+x2)/2;
        engine.player->y=(y1+y2)/2;
    } else {
        TCODRandom *rng=TCODRandom::getInstance();
        if (rng->getInt(0,3)==0) {
            engine.actors.push(new Actor((x1+x2)/2,
                (y1+y2)/2, '@',
                tcod::ColorRGB{255, 255, 0}));
        }
    }
}

// delete the stuff we did above this
// apparently super important don't want mem leaks
// ik its bad with mc so ig it makes sense
Map::~Map() {
    delete [] tiles;
}

// helps us with things like collision
// literally just checks if it's a wall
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
            //still don't understand this the best, but it's how tcod
            // works so ig that's how I got to do it
            TCODConsole::root->setCharBackground(x,y, is_wall(x,y)
                ? dark_wall : dark_ground);
            // used ternary uh I don't know why tbh, but I need the practice
            // ig it is shorter tho
        }
    }
}

