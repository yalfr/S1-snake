#include "display.hpp"
#include "type.hpp"
#include <iostream>
#include "random.hpp"


affichage draw(plateau const &taille, snake const &s, position const &nourriture)
{
    // std::vector<std::vector<position>> table_de_table;
    // std::vector<position> plateau;
    // std::vector<position> nourri;
    // std::vector<position> snake;

    // table_de_table.push_back(plateau);
    // table_de_table.push_back(nourri);
    // table_de_table.push_back(snake);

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
                affichage.snake.push_back(current);
            }

            else if (current == nourriture)
            {
                std::cout << '.';
                affichage.nourriture.push_back(current);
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
