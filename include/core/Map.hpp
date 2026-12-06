//
// Created by Bruen Smith on 11/16/2026.
//
// a lot of defining ideas
//

#ifndef MAP_HPP
#define MAP_HPP

struct Tile {
    bool can_walk; // tell us if we can walk through tiles
    Tile() : can_walk(false) {}
};

class Map {
public:
    int width,height;

    Map(int width, int height);
    ~Map();
    bool is_wall(int x, int y) const;
    void render() const;
protected:
    Tile *tiles;
    friend class BspListener;

    void dig(int x1, int y1, int x2, int y2);
    void create_room(bool first, int x1, int y1, int x2, int y2);
};

#endif //MAP_HPP
