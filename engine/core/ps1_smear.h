#pragma once
#include <glm/vec3.hpp>

// Each preview uses the current posed mesh translated behind the fighter.
// End before another actor can update the same skinned vertex buffer.
void ps1_smear_begin(glm::vec3 tint, glm::vec3 offset, float opacity, int copies);
void ps1_smear_end();
