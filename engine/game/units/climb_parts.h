#pragma once

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <string>

struct Game;
#include "../pieces.h"
#include "../platformer.h"

namespace ClimbParts {
glm::vec3 wind(Game& g, Plat& pl, glm::vec3 at);
void unwind(glm::vec3& v, glm::vec3 w);
glm::vec3 fly(glm::vec3 v, glm::vec3 aim, float speed, float dt);
void touch(Game& g, Plat& pl, float dt);
bool crush_lined(const Game& g, const Pieces::Piece& pc);
bool bot_target(Game& g, const Plat& pl, const std::string& ev, glm::vec3& to, std::string& doing);
bool bot_moves(Game& g, const Plat& pl, const std::string& ev, glm::vec3 to, bool floor, float vy, bool& jump, bool& dash, float& up, bool& grab);
bool needs_plat(const std::string& kind);
void before_move(Game& g, Plat& pl);
void die(Game& g, Plat& pl, const std::string& why);
void respawn(Game& g, Plat& pl);
void rooms(Game& g, Plat& pl);
bool route(Game& g, Plat& pl, Plat::In& in, bool& jump);
nlohmann::json chapter(nlohmann::json rec);
int streaks(const Game& g);
void draw(const Game& g);
}

void climb_parts_checks(const nlohmann::json& tmpl);
int climb_route(const nlohmann::json& tmpl, const std::string& chapter);
