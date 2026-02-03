#pragma once
#include <vector>
#include <iostream>
#include <string>

class Tape {
public:
    Tape(int sizeX, int sizeY) : sizeX_(sizeX), sizeY_(sizeY), cells_(sizeY, std::vector<bool>(sizeX, false)) {}

    bool getCell(int x, int y) const;
    void flipCell(int x, int y);
    void loadFromFile(const std::string& filename);

    friend std::ostream& operator<<(std::ostream&, const Tape&);

private:
    int sizeX_, sizeY_;
    std::vector<std::vector<bool>> cells_;
};