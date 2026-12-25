// base::animation::CBlendSpace1D's unit (unit 13): reads the blend space's position from the stream's
// value named like the blend space (a float or an int), marks the space changed when it differs, then
// does the same for every source that is itself a blend space.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <memory>

#include "../../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU56.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_7101d4bc00;

// A zero whose constructor isn't constexpr, so the static is guarded.
struct UnkBlendStaticZero13 {
    u32 value;
    UnkBlendStaticZero13() : value(0) {}
};

inline const UnkBlendStaticZero13& UnkBlendStaticZero() {
    static UnkBlendStaticZero13 s_value asm("g_unk_7101d4bbd8");
    return s_value;
}

// The complement of that zero's low three bits.
inline u32 UnkBlendDefaultMask() {
    static u32 s_mask asm("g_unk_7101d4bbc8") = ~UnkBlendStaticZero().value & 7;
    return s_mask;
}

struct UnkBlendStreamValue13 {
    u64 offset;
    u64 key;   // 0x8: the hash of the value's name
    u32 type;  // 0x10: 'f' or 'i'
};
static_assert(sizeof(UnkBlendStreamValue13) == 0x18, "layout");

struct UnkBlendStream13 {
    UnkBlendStreamValue13* values;
    u32 count;
    u8 pad_0xc[0x1c];
    base::global::CRntFile file;  // 0x28

    UnkIter<UnkBlendStreamValue13> begin() { return {values}; }
    UnkIter<UnkBlendStreamValue13> end() { return {values + count}; }
};
static_assert(__builtin_offsetof(UnkBlendStream13, file) == 0x28, "layout");

struct UnkBlendReadSource13 {
    virtual const base::reflection::CType* vf_0x0();
};

struct UnkBlendReadSlot13 {
    f32 position;
    std::shared_ptr<UnkBlendReadSource13> source;  // 0x8
};

struct UnkBlendSpaceRead13 {
    void** vtable;
    u8 pad_0x8[0x20];
    base::global::CStrId name;  // 0x28
    f32 position;               // 0x30
    u8 pad_0x34[0xc];
    u32 mask;                   // 0x40
    UnkBlendReadSlot13* slots;  // 0x48
    u32 slot_count;             // 0x50
};
static_assert(__builtin_offsetof(UnkBlendSpaceRead13, slot_count) == 0x50, "layout");

void fn_7100007320(UnkBlendSpaceRead13* self, UnkBlendStream13* stream) {
    base::global::CStrId name(self->name);
    if (!(name == base::global::CStrId::Empty())) {
        s32 integer;
        f32 value = 0.0f;
        auto it = std::find_if(stream->begin(), stream->end(), [id = name.data](const UnkBlendStreamValue13& v) {
            return v.key == static_cast<u64>(id->string.key);
        });
        if (it != stream->end()) {
            switch ((*it).type) {
            case 'f':
                CRntFile_Seek(&stream->file, (*it).offset, 0);
                fn_710007c70c(&stream->file, &value, 4);
                break;
            case 'i':
                CRntFile_Seek(&stream->file, (*it).offset, 0);
                fn_710007c70c(&stream->file, &integer, 4);
                value = static_cast<f32>(integer);
                break;
            }
        }
        if (self->position != value) {
            self->position = value;
            self->mask = UnkBlendDefaultMask();
        }
    }
    for (UnkBlendReadSlot13 *slot = self->slots, *end = slot + self->slot_count; slot != end; ++slot) {
        if (UnkBlendReadSource13* source = slot->source.get()) {
            const base::reflection::CType* type = source->vf_0x0();
            // The class getter is this unit's: the original passes its static straight on.
            fn_71000062ac();
            if (fn_710009d50c(type, &g_unk_7101d4bc00))
                fn_7100007320(reinterpret_cast<UnkBlendSpaceRead13*>(source), stream);
        }
    }
}
