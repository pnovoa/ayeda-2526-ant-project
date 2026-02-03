#pragma once
#include <iostream>

#include "Tape.h"

enum class Direction { Left, Right, Up, Down };

class Ant {
public:
    Ant(int x, int y, Direction dir) : x_(x), y_(y), dir_(dir) {}

    void step(Tape& tape);

    friend std::ostream& operator<<(std::ostream&, const Ant&);

private:
    int x_, y_;
    Direction dir_;

    void turnLeft();
    void turnRight();
    void move();
};