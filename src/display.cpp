#include "display.hpp"

#include <iostream>
#include "random.hpp"

void display_plateau(plateau taille)
{
    int n = taille.height - 1;
    int p = taille.width - 1;

    for (int i = 0; i <= p; i++)
    {
        if (i == 0)
        {
            for (int j = 0; j <= n; j++)
            {
                std::cout << "*";
            }
        }
        else if (i == p)
        {
            for (int s = 0; s <= n; s++)
            {
                std::cout << "*";
            }
        }
        else
        {
            for (int Y = 0; Y <= n; Y++)
            {
                if (Y == 0)
                {
                    std::cout << "*";
                }
                else if (Y == n)
                {
                    std::cout << "*";
                }
                else
                {
                    std::cout << " ";
                }
            }
        }
        std::cout << std::endl;
    }
}

position display_nourriture(plateau taille, snake &s)
{
    int a = taille.height;
    int b = taille.width;

    int A = random_int(2, a);
    int B = random_int(2, b);

    position nourriture = {A, B};

    if (s.tete == nourriture)
    {
        A++;
    }
    for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
    {
        if (s.liste_position_snake[i].x == A && s.liste_position_snake[i].y == B)
        {
            A++;
        }
    }

    int n = taille.height - 1;
    int p = taille.width - 1;
    for (int i = 0; i <= p; i++)
    {
        if (i == A)
        {
            for (int Y = 0; Y <= n; Y++)
            {
                if (Y == B)
                {
                    std::cout << ".";
                }
            }
        }
    }
    return nourriture;
}

void display_snake(snake &snake, plateau taille)
{
    int n = taille.height - 1;
    int p = taille.width - 1;

    for (int i = 0; i <= p; i++)
    {
        if (i == 0)
        {
            for (int j = 0; j <= n; j++)
            {
                std::cout << "*";
            }
        }
        else if (i == p)
        {
            for (int s = 0; s <= n; s++)
            {
                std::cout << "*";
            }
        }
        else
        {
            for (int Y = 0; Y <= n; Y++)
            {
                if (snake.tete.x == p && snake.tete.y == n)
                {
                    std::cout << "O";
                }
                if (Y == 0)
                {
                    std::cout << "*";
                }
                else if (Y == n)
                {
                    std::cout << "*";
                }
                else
                {
                    std::cout << " ";
                }
            }
        }
        std::cout << std::endl;
    }
}