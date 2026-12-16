#include "display.hpp"
#include "type.hpp"
#include "ennemi.hpp"
#include <iostream>
#include <terminal_ctrl.hpp>

affichage draw(plateau const &taille, snake const &s, position const &nourriture, bool mode, ennemi &e)
{

    affichage affichage;

    for (int y = 0; y < taille.height; ++y)
    {
        for (int x = 0; x < taille.width; ++x)
        {
            // comme pour les images et le pixels
            position current{x, y};
            bool bord = (x == 0 || x == taille.width - 1 || y == 0 || y == taille.height - 1);

            if (bord == true)
            {
                std::cout << '*';
                affichage.bordures.push_back(current);
            }

            else if (current == s.tete)
            {
                std::cout << 'O';
                affichage.tete.push_back(current);
            }

            else if (current == nourriture)
            {
                std::cout << '.';
                affichage.nourriture.push_back(current);
            }
            else if (mode && current == e.corps)
            {

                std::cout << 'x';
                affichage.ennemi.push_back(current);
            }

            else
            {
                bool corps = false;
                for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
                {
                    if (current == s.liste_position_snake[i])
                    {
                        corps = true;
                        break;
                    }
                }
                if (corps == true)
                {
                    std::cout << "o";
                    affichage.snake.push_back(current);
                }
                else
                {
                    std::cout << " ";
                }
            }
        }
        std::cout << std::endl;
    }
    return affichage;
}

std::vector<position> ajouter_differences(std::vector<position> const &a,
                                          std::vector<position> const &b)
{
    std::vector<position> difference;
    for (std::size_t i{0}; i < a.size(); ++i)
    {
        bool dans_b = false;
        for (std::size_t y{0}; y < b.size(); ++y)
        {
            if (a[i] == b[y])
            {
                dans_b = true;
                break;
            }
        }
        if (!dans_b)
        {
            difference.push_back(a[i]);
        }
    }
    for (std::size_t y{0}; y < b.size(); ++y)
    {
        bool dans_a = false;
        for (std::size_t i{0}; i < a.size(); ++i)
        {
            if (b[y] == a[i])
            {
                dans_a = true;
                break;
            }
        }
        if (!dans_a)
        {
            difference.push_back(b[y]);
        }
    }

    return difference;
}

void affichage_diff(std::vector<position> const &diff, snake &s, position &n, bool mode, ennemi &e)
{

    for (std::size_t i{0}; i < diff.size(); ++i)
    {
        position pos = diff[i];
        terminal_ctrl::set_cursor_position(pos.x + 1, pos.y + 1);
        bool est_corps = false;
        for (std::size_t k{0}; k < s.liste_position_snake.size(); ++k)
        {
            if (pos == s.liste_position_snake[k])
            {
                est_corps = true;
                break;
            }
        }
        if (est_corps)
        {
            std::cout << 'o';
        }

        else if (pos == s.tete)
        {
            std::cout << 'O';
        }
        else if (pos == n)
        {
            std::cout << '.';
        }

        else if (mode && pos == e.corps)
        {
            std::cout << 'x';
        }
        else
        {
            std::cout << ' ';
        }
    }
}