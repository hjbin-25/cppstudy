//
// Created by Hwang JeongBin on 12/29/26.
//

#include "game/world.h"

#include "map_rule.h"
#include "text/print.h"

void move_player(const Move& move) {
    print_line(in_map(move.x, move.y) ? "in map" : "out of map");
}