// CBreakableHintComponent's unit: grows a byte array and its parallel string-id name array (+0x8) to
// `capacity`: the bytes are copied, the keys moved over and released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/UnkDestructors.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBreakableHintComponent.h"
#include "types.h"

void fn_71007531f8(base::global::CRntSmallDictionary<base::global::CStrId, bool>* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    bool* values = static_cast<bool*>(self->allocator->Allocate((u64)capacity, 8, self->flags));
    base::UnkStrIdMember* keys = static_cast<base::UnkStrIdMember*>(
        self->allocator->Allocate((u64)capacity * sizeof(base::UnkStrIdMember), 8, self->flags));
    if (self->values) {
        memcpy(values, self->values, self->count);
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        base::UnkStrIdMember* src = reinterpret_cast<base::UnkStrIdMember*>(self->keys);
        u64 j = 0;
        for (u32 i = 0; i < self->count; ++i, ++j, ++src) {
            new (&keys[j]) base::UnkStrIdMember(static_cast<base::UnkStrIdMember&&>(*src));
            src->~UnkStrIdMemberOf();
        }
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = reinterpret_cast<base::global::CStrId*>(keys);
    self->capacity = capacity;
}
