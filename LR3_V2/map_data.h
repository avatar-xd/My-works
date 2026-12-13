#pragma once
#include <vector>
#include "cell.h"

class MapData
{
public:
    static constexpr int kMinHeight = 10;
    static constexpr int kMaxHeight = 256;
    static constexpr int kMinWidth = 10;
    static constexpr int kMaxWidth = 256;
    static constexpr int kImpassableCellCost = 99999;

    MapData(int height, int width);

    int GetHeight() const;
    int GetWidth() const;

    bool IsInBounds(int x, int y) const;
    bool IsCellPassable(int x, int y) const;
    int GetCellCost(int x, int y) const;

    void SetCellPassable(int x, int y, bool passable);
    void SetCellCost(int x, int y, int cost);

    const Cell &GetCell(int x, int y) const;
    Cell &GetCell(int x, int y);

private:
    int height_;
    int width_;
    std::vector<Cell> grid_;

    int GetIndex(int x, int y) const;
};
