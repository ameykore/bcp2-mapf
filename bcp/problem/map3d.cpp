#include "problem/map3d.h"

Map3D::Map3D(const Position width, const Position height, const Position elevation) : elevation_(elevation + 2)
{
    resize(width + 2, height + 2, elevation + 2);
}

Map3D::Map3D(const FilePath& map_path) : elevation_(3)
{
    const Map flat(map_path);
    resize(flat.width(), flat.height(), elevation_);

    for (Position y = 0; y < flat.height(); ++y)
    {
        for (Position x = 0; x < flat.width(); ++x)
        {
            if (flat[Node{flat.get_n(x, y), 0}])
            {
                set_passable(Node{get_n(x, y, 1), 0});
            }
        }
    }
}

void Map3D::resize(const Position width, const Position height, const Position elevation)
{
    DEBUG_ASSERT(empty()); // not sure what this is. 

    passable_.resize(width * height * elevation, false);

    width_ = width;
    height_ = height;
}
