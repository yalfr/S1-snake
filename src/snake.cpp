#include "display.hpp"
#include "type.hpp"
#include "snake.hpp"
#include <iostream>
#include <terminal_ctrl.hpp>

void debut_snake(snake &s)
{
    s.tete = {2, 2};
    s.nb_rond = 1;
};

position snake_deplacement_tete(snake &s)
{
    if (s.current_direction == Direction::Right)
    {
        s.tete.x++;
    }
    else if (s.current_direction == Direction::Left)
    {
        s.tete.x--;
    }
    else if (s.current_direction == Direction::Up)
    {
        s.tete.y--;
    }
    else if (s.current_direction == Direction::Down)
    {
        s.tete.y++;
    }

    return s.tete;
}

void snake_corps_deplacement(snake &s, position ancienne_tete)
{
    if (s.liste_position_snake.empty())
    {
        return;
    }

    for (std::size_t i = s.liste_position_snake.size() - 1; i > 0; --i)
    {
        s.liste_position_snake[i] = s.liste_position_snake[i - 1];
    }

    s.liste_position_snake[0] = ancienne_tete;
}

void manger_nourriture(snake &s, position nourriture, position ancienne_queue)
{
    if (s.tete == nourriture)
    {
        s.nb_rond++;
        s.liste_position_snake.push_back(ancienne_queue);
    }
}
