#pragma once

#include "type.hpp"

void manger_nourriture(snake &s, position nourriture, position ancienne_queue);
void snake_corps_deplacement(snake &s, position ancienne_tete);
position snake_deplacement_tete(snake &s);
void debut_snake(snake &s);