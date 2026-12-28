// CSmartObjectComponent unit: sets an object's first or second name id (a default one when the given id
// is empty), then builds that name's "left" and "right" ids from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkStrIdSlot.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The first and second names an object with an empty one gets.
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172742da8;
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172742db0;

struct UnkSmartObjectNames {
    u8 pad_0x0[0x68];
    CStrId name;          // 0x68
    CStrId other_name;    // 0x70
    CStrId left;          // 0x78
    CStrId other_left;    // 0x80
    CStrId right;         // 0x88
    CStrId other_right;   // 0x90
};

// The id's string, counting the read.
inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Sets the first name id (a default one when the given id is empty), then builds its "left" and "right" ids.
void fn_7100a0350c(UnkSmartObjectNames* self, const CStrId* name) {
    if (name->data == &g_string_pool->empty)
        self->name = g_unk_7172742da8;
    else
        self->name = *name;

    UnkStrIdSlot slot;
    UnkBufferString<0x80, g_unk_7101a1b750> left("left");
    UnkBufferString<0x80, g_unk_7101a1b750> right("right");
    CRntString_Append(left.Str(), &IdString(self->name));
    CRntString_Append(right.Str(), &IdString(self->name));
    CStrId_ConstructFromRntString(&slot.id, *left.Str(), true);
    self->left.ReleaseAndTake(slot.id);
    slot.id.~CStrId();
    CStrId_ConstructFromRntString(&slot.id, *right.Str(), true);
    self->right.ReleaseAndTake(slot.id);
    slot.id.~CStrId();
}

// The same for the second name.
void fn_7100a03790(UnkSmartObjectNames* self, const CStrId* name) {
    if (name->data == &g_string_pool->empty)
        self->other_name = g_unk_7172742db0;
    else
        self->other_name = *name;

    UnkStrIdSlot slot;
    UnkBufferString<0x80, g_unk_7101a1b750> left("left");
    UnkBufferString<0x80, g_unk_7101a1b750> right("right");
    CRntString_Append(left.Str(), &IdString(self->other_name));
    CRntString_Append(right.Str(), &IdString(self->other_name));
    CStrId_ConstructFromRntString(&slot.id, *left.Str(), true);
    self->other_left.ReleaseAndTake(slot.id);
    slot.id.~CStrId();
    CStrId_ConstructFromRntString(&slot.id, *right.Str(), true);
    self->other_right.ReleaseAndTake(slot.id);
    slot.id.~CStrId();
}
