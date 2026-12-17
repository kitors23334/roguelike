#include "Constants.h"

#include <cstdlib>

int selectedIndex = 0;
int score = 0;
int reviveCount = 3;

bool Menu_Start = true;
bool Menu_Restart = false;
bool Menu_death = false;
bool isGameStarted = false;
bool isTouchingLeft = false;
bool isTouchingRight = false;

int Alice = (std::rand() % 20) + 1;
int Bob = (std::rand() % 20) + 1;
int Carol = (std::rand() % 20) + 1;
int Dave = (std::rand() % 20) + 1;
int Eve = (std::rand() % 20) + 1;
