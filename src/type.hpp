#pragma once

#include <vector>

struct position
{
    int x;
    int y;
};

inline bool operator==(position const &a, position const &b)
{
    return a.x == b.x && a.y == b.y;
}

struct plateau
{
    int width;
    int height;
};

enum class Direction
{
    Right,
    Down,
    Left,
    Up,
};

struct snake
{
    position tete{};
    std::vector<position> liste_position_snake;
    Direction current_direction{};
    int nb_rond;
};
struct affichage
{
    std::vector<position> bordures;
    std::vector<position> nourriture;
    std::vector<position> snake;
    std::vector<position> tete;
    std::vector<position> ennemi;
};

struct ennemi
{
    position corps{};
    Direction current_direction{};
};