#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "game/UnkTriggerPointEntry.h"
#include "types.h"

// Add an element to the list fn_7100a47f08 and fn_7100a4bd54 are given.
inline void AppendPoint_7100a47f08(base::FixedVector<UnkTriggerPointEntry, 32>* list, void* entity,
                                   const base::math::CVector2D& point, const f32& third) {
    UnkTriggerPointEntry element;
    element.entity = entity;
    element.point.x = point.x;
    element.point.y = point.y;
    element.point.z = third;
    list->items()[list->count] = element;
    ++list->count;
}

inline void AppendPoint_7100a47f08(base::FixedVector<UnkTriggerPointEntry, 32>* list,
                                   const UnkTriggerPointEntry& element) {
    list->items()[list->count].entity = element.entity;
    list->items()[list->count].point.x = element.point.x;
    list->items()[list->count].point.y = element.point.y;
    list->items()[list->count].point.z = element.point.z;
    ++list->count;
}
