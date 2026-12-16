#pragma once

#include "type.hpp"

position ennemi_deplacement(ennemi &e);
bool limites_ennemi_plateau(ennemi &e, plateau plateau);
bool limites_ennemi_nourriture(ennemi &e, position nourriture);
bool ennemi_sur_snake(ennemi &e, snake &s);