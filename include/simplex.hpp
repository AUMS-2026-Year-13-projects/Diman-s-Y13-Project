#ifndef SIMPLEX_HPP
#define SIMPLEX_HPP

#include <glm/glm.hpp>

float simplex(float x, float y, float seed);
float contribution(glm::vec2 g, float x, float y);
glm::vec2 hash2(glm::vec2 v, float seed);

#endif
