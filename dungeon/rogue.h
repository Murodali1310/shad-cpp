#pragma once

#include "dungeon.h"

#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

const Room* FindFinalRoom(const Room* starting_room) {
    if (!starting_room) {
        return nullptr;
    }

    std::unordered_set<std::string> keys;

    std::unordered_set<const Room*> visited;
    visited.insert(starting_room);

    std::vector<const Room*> visited_list;
    visited_list.push_back(starting_room);

    std::queue<const Room*> q;
    q.push(starting_room);

    size_t generation = 0;
    std::unordered_map<const Room*, size_t> last_processed_generation;

    while (!q.empty()) {
        const Room* room = q.front();
        q.pop();

        auto it = last_processed_generation.find(room);
        if (it != last_processed_generation.end() && it->second == generation) {
            continue;
        }

        if (room->IsFinal()) {
            return room;
        }

        bool got_new_key = false;
        for (size_t i = 0; i < room->NumKeys(); ++i) {
            const auto& k = room->GetKey(i);
            if (keys.insert(k).second) {
                got_new_key = true;
            }
        }

        if (got_new_key) {
            ++generation;
            for (const Room* r : visited_list) {
                q.push(r);
            }
        }

        for (size_t i = 0; i < room->NumDoors(); ++i) {
            Door* d = room->GetDoor(i);

            if (!d->IsOpen()) {
                for (const auto& k : keys) {
                    if (d->TryOpen(k)) {
                        break;
                    }
                }
            }

            if (!d->IsOpen()) {
                continue;
            }

            const Room* to = nullptr;
            try {
                to = d->GoThrough();
            } catch (...) {
                continue;
            }

            if (visited.insert(to).second) {
                visited_list.push_back(to);
                q.push(to);
            }
        }

        last_processed_generation[room] = generation;
    }

    return nullptr;
}
