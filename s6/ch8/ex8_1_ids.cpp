//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch8/strong_id.h"

#include <cstdint>
#include <iostream>
#include <type_traits>

struct PlayerTag;
struct RoomTag;
struct ItemTag;

using PlayerId = StrongId<PlayerTag>;
using RoomId = StrongId<RoomTag>;
using ItemId = StrongId<ItemTag>;

static_assert(sizeof(ItemId) == sizeof(std::uint32_t));
static_assert(!std::is_same_v<PlayerId, ItemId>);

void give_item(PlayerId to, ItemId item) {
    std::cout << "give item " << item.value() << " to player " << to.value() << "\n";
}

int main() {
    PlayerId player{1};
    ItemId item{500};

    give_item(player, item);
    // give_item(item, player);
    // give_item(player, 500);
}