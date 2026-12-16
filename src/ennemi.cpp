#include "type.hpp"
#include "ennemi.hpp"

position ennemi_deplacement(ennemi &e)
{
    if (e.current_direction == Direction::Right)
    {
        e.corps.x++;
    }
    else if (e.current_direction == Direction::Left)
    {
        e.corps.x--;
    }
    else if (e.current_direction == Direction::Up)
    {
        e.corps.y--;
    }
    else if (e.current_direction == Direction::Down)
    {
        e.corps.y++;
    }

    return e.corps;
}

void limites_ennemi_plateau(ennemi &e, plateau p)
{
    if (e.current_direction == Direction::Left && e.corps.x <= 1)
        e.current_direction = Direction::Right;
    else if (e.current_direction == Direction::Right && e.corps.x >= p.width - 2)
        e.current_direction = Direction::Left;
    else if (e.current_direction == Direction::Up && e.corps.y <= 1)
        e.current_direction = Direction::Down;
    else if (e.current_direction == Direction::Down && e.corps.y >= p.height - 2)
        e.current_direction = Direction::Up;
}

bool limites_ennemi_nourriture(ennemi &e, position nourriture)
{
    bool verif = true;

    if (e.corps.x == nourriture.x)
    {

        if (e.corps.y == nourriture.y - 1 || e.corps.y == nourriture.y + 1)
        {
            e.current_direction = Direction::Up;
        }
    }
    if (e.corps.x == nourriture.x - 1)
    {

        if (e.corps.y == nourriture.y - 1 || e.corps.y == nourriture.y + 1 || e.corps.y == nourriture.y)
        {
            e.current_direction = Direction::Up;
        }
    }

    if (e.corps.x == nourriture.x + 1)
    {

        if (e.corps.y == nourriture.y - 1 || e.corps.y == nourriture.y + 1 || e.corps.y == nourriture.y)
        {
            e.current_direction = Direction::Down;
        }
    }

    return verif;
}

bool ennemi_sur_snake(ennemi &e, snake &s)
{

    bool verif = true;

    if (e.corps == s.tete)
    {
        verif = false;
    }

    for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
    {
        if (e.corps == s.liste_position_snake[i])
        {
            verif = false;
        }
    }
    return verif;
}
