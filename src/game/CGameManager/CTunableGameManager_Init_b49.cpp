// Unit 2553 (CGameManager::CTunableGameManager by reflection hint): builds a string-list holder as
// fn_7100dfb050 (src/game/CGameManager_CTunableGameManager.cpp) does, without storing a value at the
// end. The layout is that file's; names and layouts are placeholders inferred from the code.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "game/UnkTU2622.h"
#include "types.h"

struct UnkStringList_b49 {
    u64 field_0x0;
    u64 field_0x8;
    base::global::CRntString* data;  // the base::global::CRntVector fields from here
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x24;
    u32 flags;
    base::IAllocator* allocator;

    UnkStringList_b49()
        : field_0x0(0), field_0x8(0), data(nullptr), count(0), capacity(0), step(1),
          field_0x24(true), flags(0xf), allocator(GetDefaultAllocator()) {}
    base::global::CRntVector<base::global::CRntString>& Strings() {
        return *reinterpret_cast<base::global::CRntVector<base::global::CRntString>*>(&data);
    }
};

struct UnkStringListHolder_b49 {
    u16 field_0x0;
    UnkStringList_b49 list;  // +0x8
    u32 field_0x40;
    alignas(8) char field_0x48[0x40];
    nn::os::MutexType mutex;  // +0x88
};
static_assert(__builtin_offsetof(UnkStringListHolder_b49, mutex) == 0x88, "layout");

// Builds the holder: an empty list with room for five strings, then clears it under the lock.
void CGameManager_ConstructLockedStringList(UnkStringListHolder_b49* self) {
    new (&self->list) UnkStringList_b49();
    self->list.Strings().Reserve(5);
    fn_7100fc71ac(self->field_0x48);
    fn_71000668f8(&self->mutex);
    fn_710006691c(&self->mutex);
    self->field_0x0 = 0;
    self->field_0x40 = 0x7fffffff;
    self->list.field_0x0 = 0;
    self->list.field_0x8 = 0;
    self->list.Strings().Clear();
    fn_7100066920(&self->mutex);
}
