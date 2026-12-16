#include <chrono>
#include <iostream>
#include <thread>
#include "random.hpp"
#include <terminal_ctrl.hpp>
#include "display.hpp"
#include "type.hpp"
#include "limites.hpp"
#include "snake.hpp"
#include "ennemi.hpp"

position spawn_food(plateau &plateau, snake &mon_snake)
{
    std::vector<position> toutes_les_positions;
    for (int i{2}; i < plateau.height - 1; i++)
    {

        for (int y{2}; y < plateau.width - 1; y++)
        {

            position current_coor = {y, i};
            toutes_les_positions.push_back(current_coor);
        }
    }

    for (int i{0}; i < toutes_les_positions.size() - 1; i++)
    {
        for (int y{0}; y < mon_snake.liste_position_snake.size() - 1; y++)
        {
            if (toutes_les_positions[i] == mon_snake.liste_position_snake[y])
            {
                toutes_les_positions.erase(toutes_les_positions.begin() + i);
            }
        }
    }
    int x = random_int(0, toutes_les_positions.size() - 1);
    position nourriture = toutes_les_positions[x];
    return nourriture;
}

int main()
{
    {
        // menu de démarrage
        int width{0};
        int height{0};
        int vitesse{0};

        std::cout << "Bienvenue dans le jeu du Snake" << std::endl;
        std::cout << "Choisissez la taille du plateau :" << std::endl;
        std::cout << "quelle hauteur voulez-vous pour le plateau ?" << std::endl;
        std::cin >> height;
        std::cout << "quelle largeur voulez-vous pour le plateau ?" << std::endl;
        std::cin >> width;

        if (width <= 4)
        {
            std::cout << "il faut mettre une largeur superieur à 4" << std::endl;
            std::cout << "quelle largeur voulez-vous pour le plateau ?" << std::endl;
            std::cin >> width;
        }
        else if (height <= 4)
        {
            std::cout << "il faut mettre une hauteur superieur à 4" << std::endl;
            std::cout << "quelle hauteur voulez-vous pour le plateau ?" << std::endl;
            std::cin >> height;
        }

        std::cout << "quelle vitesse voulez-vous pour le jeu ?" << std::endl;
        std::cin >> vitesse;

        bool mode;
        std::cout << "voulez-vous un ennemi ? (1 = Oui, 0 = Non) :" << std::endl;
        std::cin >> mode;

        terminal_ctrl::RawModeGuard raw_mode{};
        terminal_ctrl::save_default_attributes();
        terminal_ctrl::set_cursor_visibility(false);

        // création du plateau de démarrage
        plateau mon_plateau{width, height};
        snake mon_snake;
        ennemi mon_ennemi;

        if (mode)
        {
            mon_ennemi.corps = {width / 2, height / 2};
        }
        debut_snake(mon_snake);
        position nourriture{random_int(2, width - 2), random_int(2, height - 2)};
        bool running{true};

        // ce plateau devient le plateau précédent, pour pouvoir le comparer ensuite au plateau actuel
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(0, 0);
        affichage prec = draw(mon_plateau, mon_snake, nourriture, mode, mon_ennemi);

        while (running)
        {

            // ajout des contrôles avec les flèches du clavier
            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                if (*key == terminal_ctrl::KeyCode::KEY_UP)
                {
                    mon_snake.current_direction = Direction::Up;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_DOWN)
                {
                    mon_snake.current_direction = Direction::Down;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_LEFT)
                {
                    mon_snake.current_direction = Direction::Left;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT)
                {
                    mon_snake.current_direction = Direction::Right;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
            }

            // mouvements du snake
            position ancienne_tete = mon_snake.tete;
            position ancienne_queue;

            if (mon_snake.liste_position_snake.empty())
            {
                ancienne_queue = mon_snake.tete;
            }
            else
            {
                ancienne_queue = mon_snake.liste_position_snake.back();
            }
            snake_deplacement_tete(mon_snake);

            if (mode)
            {
                int a = random_int(0, 3);
                if (a == 0)
                {
                    mon_ennemi.current_direction = Direction::Right;
                }
                else if (a == 1)
                {
                    mon_ennemi.current_direction = Direction::Left;
                }
                else if (a == 2)
                {
                    mon_ennemi.current_direction = Direction::Up;
                }
                else
                {
                    mon_ennemi.current_direction = Direction::Down;
                }

                limites_ennemi_nourriture(mon_ennemi, nourriture);
                limites_ennemi_plateau(mon_ennemi, mon_plateau);
                ennemi_deplacement(mon_ennemi);
            }

            // évolution de la taille du snake si la nourriture est mangée
            if (mon_snake.tete == nourriture)
            {
                manger_nourriture(mon_snake, nourriture, ancienne_queue);
                nourriture = spawn_food(mon_plateau, mon_snake);
            }
            snake_corps_deplacement(mon_snake, ancienne_tete);
            if (mode && !ennemi_sur_snake(mon_ennemi, mon_snake))
            {
                running = false;
            }
            // collisions
            if (!limites_plateau(mon_snake, mon_plateau) || !limites_snake(mon_snake))
            {
                running = false;
            }
            // création du plateau actuel
            affichage actuel;
            actuel.bordures = prec.bordures;
            actuel.nourriture.push_back(nourriture);
            actuel.tete.push_back(mon_snake.tete);
            if (mode)
            {
                actuel.ennemi.push_back(mon_ennemi.corps);
            }
            for (std::size_t k{0}; k < mon_snake.liste_position_snake.size(); ++k)
            {
                actuel.snake.push_back(mon_snake.liste_position_snake[k]);
            }
            // calcul des différences entre le plateau précédent et le plateau actuel
            std::vector<position> diff_nourriture = ajouter_differences(prec.nourriture, actuel.nourriture);
            std::vector<position> diff_snake = ajouter_differences(prec.snake, actuel.snake);
            std::vector<position> diff_tete = ajouter_differences(prec.tete, actuel.tete);
            std::vector<position> diff_ennemi = ajouter_differences(prec.ennemi, actuel.ennemi);

            // réécriture de tout ce qui change dans le plateau actuel
            affichage_diff(diff_nourriture, mon_snake, nourriture, mode, mon_ennemi);
            affichage_diff(diff_snake, mon_snake, nourriture, mode, mon_ennemi);
            affichage_diff(diff_tete, mon_snake, nourriture, mode, mon_ennemi);
            affichage_diff(diff_ennemi, mon_snake, nourriture, mode, mon_ennemi);

            std::this_thread::sleep_for(std::chrono::milliseconds(vitesse));
            prec = actuel;
        }
        terminal_ctrl::restore_default_attributes();
        terminal_ctrl::set_cursor_visibility(true);
        terminal_ctrl::clear_screen();

        // affichage de fin
        std::cout << "GAME OVER " << std::endl;
        std::cout << "Score Final :  " << mon_snake.nb_rond - 1 << " points" << std::endl;
    }
}