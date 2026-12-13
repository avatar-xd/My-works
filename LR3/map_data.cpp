#include "map_data.h"
#include <stdexcept>

MapData::MapData(int height, int width)
{
    if (height < kMinHeight || height > kMaxHeight ||
        width < kMinWidth || width > kMaxWidth)
    {
        throw std::invalid_argument("Invalid map dimensions!");
    }

    height_ = height;
    width_ = width;
    grid_.resize(height_ * width_);

    for (int y = 0; y < height_; ++y)
    {
        for (int x = 0; x < width_; ++x)
        {
            if (x == 0 || x == width_ - 1 || y == 0 || y == height_ - 1)
            {
                grid_[GetIndex(x, y)].SetPassable(false);
            }
        }
    }
}

int MapData::GetHeight() const { return height_; }
int MapData::GetWidth() const { return width_; }

bool MapData::IsInBounds(int x, int y) const
{
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool MapData::IsCellPassable(int x, int y) const
{
    if (!IsInBounds(x, y))
        return false;
    return grid_[GetIndex(x, y)].IsPassable();
}

int MapData::GetCellCost(int x, int y) const
{
    if (!IsInBounds(x, y))
    {
        return kImpassableCellCost;
    }
    return grid_[GetIndex(x, y)].GetMoveCost();
}

void MapData::SetCellPassable(int x, int y, bool passable)
{
    if (!IsInBounds(x, y))
    {
        throw std::out_of_range("Coordinates out of map bounds!");
    }
    grid_[GetIndex(x, y)].SetPassable(passable);
}

void MapData::SetCellCost(int x, int y, int cost)
{
    if (!IsInBounds(x, y))
    {
        throw std::out_of_range("Coordinates out of map bounds!");
    }
    grid_[GetIndex(x, y)].SetMoveCost(cost);
}

const Cell &MapData::GetCell(int x, int y) const
{
    if (!IsInBounds(x, y))
    {
        throw std::out_of_range("Coordinates out of map bounds!");
    }
    return grid_[GetIndex(x, y)];
}

Cell &MapData::GetCell(int x, int y)
{
    if (!IsInBounds(x, y))
    {
        throw std::out_of_range("Coordinates out of map bounds!");
    }
    return grid_[GetIndex(x, y)];
}

int MapData::GetIndex(int x, int y) const
{
    return y * width_ + x;
}
