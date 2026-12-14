#include "limites.hpp"
#include "type.hpp"
#include <iostream>
#include "random.hpp"

bool limites_plateau(snake &s, plateau plateau)
{
    bool verif = true;

    if (s.tete.x == 0)
    {
        verif = false;
    }
    else if (s.tete.y == 0)
    {
        verif = false;
    }
    else if (s.tete.x == plateau.width-1)
    {
        verif = false;
    }
    else if (s.tete.y == plateau.height-1)
    {
        verif = false;
    }
    return verif;
}

bool limites_snake(snake &s)
{
    bool verif = true;

    for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
    {
        if (s.tete == s.liste_position_snake[i])
        {
            verif = false;
        }
    }
    return verif;
}