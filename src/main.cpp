#include <chrono>
#include <iostream>
#include <thread>
#include "random.hpp"
#include <terminal_ctrl.hpp>
#include "display.hpp"
#include "type.hpp"
#include "limites.hpp"
// struct position
// {
//     int x;
//     int y;
// };

// bool operator==(position const &a, position const &b)
// {
//     return a.x == b.x && a.y == b.y;
// }

// struct affichage
// {
//     std::vector<position> bordures;
//     std::vector<position> nourriture;
//     std::vector<position> snake;
// };

// struct plateau
// {
//     int width;
//     int height;
// };

// enum class Direction
// {
//     Right,
//     Down,
//     Left,
//     Up,
// };

// struct snake
// {
//     position tete{};
//     std::vector<position> liste_position_snake;
//     Direction current_direction{};
//     int nb_rond;
// };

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

// bool limites_plateau(snake &s, plateau plateau)
// {
//     bool verif = true;

//     if (s.tete.x == 1)
//     {
//         verif = false;
//     }
//     else if (s.tete.y == 1)
//     {
//         verif = false;
//     }
//     else if (s.tete.x == plateau.width)
//     {
//         verif = false;
//     }
//     else if (s.tete.y == plateau.height)
//     {
//         verif = false;
//     }
//     return verif;
// }

// bool limites_snake(snake &s)
// {
//     bool verif = true;

//     for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
//     {
//         if (s.tete == s.liste_position_snake[i])
//         {
//             verif = false;
//         }
//     }
//     return verif;
// }

void snake_corps_deplacement(snake &s, position ancienne_tete)
{
    // for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
    // {
    //     if (s.current_direction == Direction::Right)
    //     {
    //         s.liste_position_snake[i].x++;
    //     }
    //     else if (s.current_direction == Direction::Left)
    //     {
    //         s.liste_position_snake[i].x--;
    //     }
    //     else if (s.current_direction == Direction::Up)
    //     {
    //         s.liste_position_snake[i].y--;
    //     }
    //     else if (s.current_direction == Direction::Down)
    //     {
    //         s.liste_position_snake[i].y++;
    //     }

    // }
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
    
    
    for (int i{0}; i < toutes_les_positions.size() - 1; i++){
        for (int y{0}; y < mon_snake.liste_position_snake.size() - 1; y++){
            if (toutes_les_positions[i]==mon_snake.liste_position_snake[y]){
                toutes_les_positions.erase(toutes_les_positions.begin() + i);
            }
        }
    }
    int x = random_int(0, toutes_les_positions.size() - 1);
    position nourriture = toutes_les_positions[x];
    return nourriture;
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
// draw
// void display_plateau(plateau taille)
// {
//     int n = taille.height - 1;
//     int p = taille.width - 1;

//     for (int i = 0; i <= p; i++)
//     {
//         if (i == 0)
//         {
//             for (int j = 0; j <= n; j++)
//             {
//                 std::cout << "*";
//             }
//         }
//         else if (i == p)
//         {
//             for (int s = 0; s <= n; s++)
//             {
//                 std::cout << "*";
//             }
//         }
//         else
//         {
//             for (int Y = 0; Y <= n; Y++)
//             {
//                 if (Y == 0)
//                 {
//                     std::cout << "*";
//                 }
//                 else if (Y == n)
//                 {
//                     std::cout << "*";
//                 }
//                 else
//                 {
//                     std::cout << " ";
//                 }
//             }
//         }
//         std::cout << std::endl;
//     }
// }

// position display_nourriture(plateau taille, snake &s)
// {
//     int a = taille.height;
//     int b = taille.width;

//     int A = random_int(2, a);
//     int B = random_int(2, b);

//     position nourriture = {A, B};

//     if (s.tete == nourriture)
//     {
//         A++;
//     }
//     for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
//     {
//         if (s.liste_position_snake[i].x == A && s.liste_position_snake[i].y == B)
//         {
//             A++;
//         }
//     }

//     int n = taille.height - 1;
//     int p = taille.width - 1;
//     for (int i = 0; i <= p; i++)
//     {
//         if (i == A)
//         {
//             for (int Y = 0; Y <= n; Y++)
//             {
//                 if (Y == B)
//                 {
//                     std::cout << ".";
//                 }
//             }
//         }
//     }
//     return nourriture;
//}

// void display_snake(snake &snake, plateau taille)
// {
//     int n = taille.height - 1;
//     int p = taille.width - 1;

//     for (int i = 0; i <= p; i++)
//     {
//         if (i == 0)
//         {
//             for (int j = 0; j <= n; j++)
//             {
//                 std::cout << "*";
//             }
//         }
//         else if (i == p)
//         {
//             for (int s = 0; s <= n; s++)
//             {
//                 std::cout << "*";
//             }
//         }
//         else
//         {
//             for (int Y = 0; Y <= n; Y++)
//             {
//                 if (snake.tete.x == p && snake.tete.y == n)
//                 {
//                     std::cout << "O";
//                 }
//                 if (Y == 0)
//                 {
//                     std::cout << "*";
//                 }
//                 else if (Y == n)
//                 {
//                     std::cout << "*";
//                 }
//                 else
//                 {
//                     std::cout << " ";
//                 }
//             }
//         }
//         std::cout << std::endl;
//     }
// }

// affichage draw(plateau const &taille, snake const &s, position const &nourriture)
// {
//     // std::vector<std::vector<position>> table_de_table;
//     // std::vector<position> plateau;
//     // std::vector<position> nourri;
//     // std::vector<position> snake;

//     // table_de_table.push_back(plateau);
//     // table_de_table.push_back(nourri);
//     // table_de_table.push_back(snake);

//     affichage affichage;

//     for (int y = 0; y < taille.height; ++y)
//     {
//         for (int x = 0; x < taille.width; ++x)
//         {
//             // comme pour les images et le pixels
//             position current{x, y};
//             bool bord = (x == 0 || x == taille.width - 1 || y == 0 || y == taille.height - 1);

//             if (bord == true)
//             {
//                 std::cout << '*';
//                 affichage.bordures.push_back(current);
//             }

//             else if (current == s.tete)
//             {
//                 std::cout << 'O';
//                 affichage.snake.push_back(current);
//             }

//             else if (current == nourriture)
//             {
//                 std::cout << '.';
//                 affichage.nourriture.push_back(current);
//             }

//             else
//             {
//                 bool corps = false;
//                 for (std::size_t i{0}; i < s.liste_position_snake.size(); i++)
//                 {
//                     if (current == s.liste_position_snake[i])
//                     {
//                         corps = true;
//                         break;
//                     }
//                 }
//                 if (corps == true)
//                 {
//                     std::cout << "o";
//                     affichage.snake.push_back(current);
//                 }
//                 else
//                 {
//                     std::cout << " ";
//                 }
//             }
//         }
//         std::cout << std::endl;
//     }
//     return affichage;
// }

int main()
{
    {
        // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement

        int width{0};
        int height{0};
        std::cout << "quelle hauteur ?" << std::endl;
        std::cin >> height;
        std::cout << "quelle largeur ?" << std::endl;
        std::cin >> width; // Ce mode raw est automatiquement désactivé à la fin du programme

        terminal_ctrl::RawModeGuard raw_mode{};
        terminal_ctrl::save_default_attributes();

        // Cache le curseur pour éviter les clignotements pendant le redessin.
        terminal_ctrl::set_cursor_visibility(false);

        // hauteur et largeur personnalisées
        plateau mon_plateau{width, height};
        snake mon_snake;
        debut_snake(mon_snake);
        position nourriture{random_int(2, width - 2), random_int(2, height - 2)};
        bool running{true};
        // display_plateau(mon_plateau);
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(0, 0);
        affichage prec = draw(mon_plateau, mon_snake, nourriture);
        while (running)
        {
            // Gamestate game { create game (width : 25, height:25, spawn: {.x=10, .y=})}
            // replacer le curseur en haut pour redessiner par dessus
            // redessiner que ce qui a changé, grille buffer, ou alors stocker le premier draw et ensuite
            // draw(mon_plateau, mon_snake, nourriture);
            // std::vector<std::vector<position>> table = draw(mon_plateau, mon_snake, nourriture);

            // std::vector<position> plateau = table[0];
            // std::vector<position> nourri = table[0];
            // std::vector<position> snakec = table[0];

            // Efface l'écran et replace le curseur en haut à gauche
            // terminal_ctrl::clear_screen();
            // position ancienne_tete = mon_snake.tete;
            // position ancienne_queue = mon_snake.liste_position_snake.empty();
            // Vide toutes les touches en attente sans bloquer la boucle de jeu


            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                if (*key == terminal_ctrl::KeyCode::KEY_UP)
                {
                    mon_snake.current_direction = Direction::Up;
                    // snake_corps_deplacement(mon_snake, ancienne_tete);
                    // manger_nourriture(mon_snake, nourriture, ancienn)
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
            snake_corps_deplacement(mon_snake, ancienne_tete);
            if (mon_snake.tete == nourriture)
            {
                manger_nourriture(mon_snake, nourriture, ancienne_queue);
                nourriture = spawn_food(mon_plateau, mon_snake);
            }
            // collisions
            if (!limites_plateau(mon_snake, mon_plateau) || !limites_snake(mon_snake))
            {
                running = false;
            }
            affichage actuel;
            actuel.bordures = prec.bordures;
            actuel.nourriture.push_back(nourriture);
            actuel.snake.push_back(mon_snake.tete);
            for (std::size_t k{0}; k < mon_snake.liste_position_snake.size(); ++k)
            {
                actuel.snake.push_back(mon_snake.liste_position_snake[k]);
            }
            std::vector<position> diff_nourriture = ajouter_differences(prec.nourriture, actuel.nourriture);
            std::vector<position> diff_snake = ajouter_differences(prec.snake, actuel.snake);
            // mettre dans une fonction
            for (std::size_t i{0}; i < diff_nourriture.size(); ++i)
            {
                position pos = diff_nourriture[i];
                terminal_ctrl::set_cursor_position(pos.x, pos.y);
                if (pos == mon_snake.tete)
                {
                    std::cout << 'O';
                }
                else if (pos == nourriture)
                {
                    std::cout << '.';
                }
                else
                {
                    std::cout << ' ';
                }
            }

            for (std::size_t i{0}; i < diff_snake.size(); ++i)
            {
                position pos = diff_snake[i];
                terminal_ctrl::set_cursor_position(pos.x, pos.y);
                if (pos == mon_snake.tete)
                {
                    std::cout << 'O';
                }
                else
                {
                    bool est_corps = false;
                    for (std::size_t k{0}; k < mon_snake.liste_position_snake.size(); ++k)
                    {
                        if (pos == mon_snake.liste_position_snake[k])
                        {
                            est_corps = true;
                            break;
                        }
                    }
                    if (est_corps)
                    {
                        std::cout << 'o';
                    }
                    else if (pos == nourriture)
                    {
                        std::cout << '.';
                    }
                    else
                    {
                        std::cout << ' ';
                    }
                }
            }

            // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            prec = actuel;
        }
        terminal_ctrl::restore_default_attributes();
        terminal_ctrl::set_cursor_visibility(true);
        terminal_ctrl::clear_screen();
        std::cout << "fin " << mon_snake.nb_rond - 1 << std::endl;
    }
}