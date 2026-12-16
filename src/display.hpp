#pragma once

#include "type.hpp"
#include "ennemi.hpp"

affichage draw(plateau const &taille, snake const &s, position const &nourriture, bool mode, ennemi &e);
std::vector<position> ajouter_differences(std::vector<position> const &a,
                                          std::vector<position> const &b);

void affichage_diff(std::vector<position> const &diff,snake &s, position &n, bool mode, ennemi &e);
