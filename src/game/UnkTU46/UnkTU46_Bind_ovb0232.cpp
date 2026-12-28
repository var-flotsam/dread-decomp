// Unit 46 of tools/tu_map.py: records the controller buttons the owner reports for an id (0xfd meaning the
// current one at +8) in that id's list of the flat map, where they count as consumed (fn_710006e590), adding
// the entry when missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPadInput;
extern const u32 g_unk_7101647694[22];

struct UnkBindingMap_b0232 {
    base::global::CRntVector<u32>* values;  // 0x0
    u32* keys;  // 0x8
    u32 count;  // 0x10
    u32 capacity;  // 0x14
    u32 step;  // 0x18

    base::global::CRntVector<u32>* Find(u32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

void fn_710006d88c(UnkBindingMap_b0232* map, u32 capacity);

struct UnkInputOwner_b0232 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(u32 button, u32 id);
    u32 field_0x8;  // the id 0xfd stands for
    u8 pad_0xc[0xc];
    UnkBindingMap_b0232 map;  // 0x18
};

void fn_710006d2a0(UnkPadInput* self_, u32 id) {
    UnkInputOwner_b0232* self = reinterpret_cast<UnkInputOwner_b0232*>(self_);
    if (id == 0xfd)
        id = self->field_0x8;
    base::global::CRntVector<u32>* entry = self->map.Find(id);
    if (entry == self->map.values + self->map.count) {
        if (self->map.count == self->map.capacity)
            fn_710006d88c(&self->map, self->map.step + self->map.count);
        self->map.keys[self->map.count] = id;
        new (&self->map.values[self->map.count]) base::global::CRntVector<u32>(0xf);
        u32 n = self->map.count + 1;
        base::global::CRntVector<u32>* end = &self->map.values[n];
        entry = n ? end - 1 : &self->map.values[0];
        self->map.count = n;
    }
    for (u32 i = 0; i < 22; ++i) {
        u32 button = g_unk_7101647694[i];
        if (self->vf_0x30(button, id))
            entry->PushBack(button);
    }
}
