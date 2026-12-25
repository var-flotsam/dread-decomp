// GUI::CDisplayObject unit (unit 2747): reflected setter of the flag at +0x181. Picks the byte from the
// argument's holder and, when the object is shown and active and the flag changes, tells the GUI root.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

struct UnkValueSet_gdo {
    u8 unk_0x0[0x18];
    u64 count;
};

struct UnkValueSource_gdo {
    void* holder;
    UnkValueSet_gdo* set;
    u8 unk_0x10[4];
    s32 kind;
};

struct UnkResult_0x18_gdo {
    u64 empty[2];
    u64 kind_and_flag;
};

struct UnkGuiOwner_gdo {
    u8 unk_0x0[8];
    UnkGuiDisplayObject* target;
};

template <class T>
static inline T PickArg_gdo(UnkValueSource_gdo* src) {
    if (src->kind == 1 || src->set->count >= 9)
        return *static_cast<T*>(src->holder);
    return *reinterpret_cast<T*>(src);
}

static inline UnkResult_0x18_gdo Done_gdo() {
    UnkResult_0x18_gdo result = {};
    result.kind_and_flag = 0x100000002;
    return result;
}

static inline void SetFlag181(UnkGuiDisplayObject* self, bool value) {
    if (self->field_0x181 == value)
        return;
    if (self->field_0x183)
        fn_71011cee40(self);
    u8 before = self->field_0x76 && self->field_0x74 ? self->field_0x181 : 0;
    self->field_0x181 = value;
    bool after = self->field_0x76 && self->field_0x74 && self->field_0x181;
    if (before == after)
        return;
    if (after)
        fn_71011b7514(g_unk_717271e8f8, self);
    else
        fn_71011b5d94(g_unk_717271e8f8, self);
}

UnkResult_0x18_gdo fn_71011d3a88(void*, UnkGuiOwner_gdo* owner, UnkValueSource_gdo** source) {
    UnkValueSource_gdo* src = *source;
    UnkGuiDisplayObject* target = owner->target;
    SetFlag181(target, PickArg_gdo<bool>(src));
    return Done_gdo();
}
