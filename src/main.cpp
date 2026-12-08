#include <chrono>
#include <iostream>
#include <thread>
#include "random.hpp"
#include <terminal_ctrl.hpp>
struct position
{
    int x;
    int y;
};

bool operator==(position const &a, position const &b)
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

void debut_snake(snake &s)
{
    s.tete = {1, 1};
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
    else if (s.tete.x == plateau.width)
    {
        verif = false;
    }
    else if (s.tete.y == plateau.height)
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

void snake_corps_deplacement(snake &s)
{
    for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
    {
        if (s.current_direction == Direction::Right)
        {
            s.liste_position_snake[i].x++;
        }
        else if (s.current_direction == Direction::Left)
        {
            s.liste_position_snake[i].x--;
        }
        else if (s.current_direction == Direction::Up)
        {
            s.liste_position_snake[i].y--;
        }
        else if (s.current_direction == Direction::Down)
        {
            s.liste_position_snake[i].y++;
        }

    }
}

void manger_nourriture(snake &s, position nourriture)
{
    if (s.tete == nourriture)
    {
        s.nb_rond++;
        s.liste_position_snake.push_back(s.tete);
    }
}

// draw
void display_plateau(plateau taille)
{

    //-1 car je fais démarrer les boucles à 0
    int n = taille.height - 1;
    int p = taille.width - 1;
    // début de la boucle pour la largeur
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
        // boucle polur la hauteur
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
    // pour la tete
    //-1 car je fais démarrer les boucles à 0
    int n = taille.height - 1;
    int p = taille.width - 1;
    // début de la boucle pour la largeur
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
        // boucle pour la hauteur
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
int main()
{
    {
        // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement

        int width{0};
        int height{0};
        std::cout << "quelle hauteur ?" << std::endl;
        std::cin >> width;
        std::cout << "quelle largeur ?" << std::endl;
        std::cin >> height; // Ce mode raw est automatiquement désactivé à la fin du programme
        terminal_ctrl::RawModeGuard raw_mode{};
        terminal_ctrl::save_default_attributes();

        // Cache le curseur pour éviter les clignotements pendant le redessin.
        terminal_ctrl::set_cursor_visibility(false);

        // hauteur et largeur personnalisées
        plateau mon_plateau{width, height};
        snake mon_snake;
        debut_snake(mon_snake);
        position nourriture{random_int(1, width - 2), random_int(1, height - 2)};
        bool running{true};
        while (running)
        {
            terminal_ctrl::clear_screen();

            // test de display du plateau sans rien
            display_plateau(mon_plateau);
            // Efface l'écran et replace le curseur en haut à gauche
            // terminal_ctrl::clear_screen();

            // Vide toutes les touches en attente sans bloquer la boucle de jeu
            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
            }

            position ancienne_tete = mon_snake.tete;
            snake_deplacement_tete(mon_snake);
            snake_corps_deplacement(mon_snake);
            if (mon_snake.tete == nourriture)
            {
                manger_nourriture(mon_snake, nourriture);
                nourriture = {random_int(1, width - 2), random_int(1, height - 2)};
            }
            // collisions à éviter
            if (!limites_plateau(mon_snake, mon_plateau) || !limites_snake(mon_snake))
            {
                running = false;
            }

            terminal_ctrl::set_cursor_position(0, 0);
            display_nourriture(mon_plateau, mon_snake);
            display_plateau(mon_plateau);
            display_snake(mon_snake, mon_plateau);
            // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        terminal_ctrl::restore_default_attributes();
        terminal_ctrl::set_cursor_visibility(true);
        terminal_ctrl::clear_screen();
        std::cout << "fin " << mon_snake.nb_rond - 1 << "\n";
    }
}
