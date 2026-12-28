// GUI::CGlobalMapComposition (unit 1680 of tools/tu_map.py, the name from reflection): two identical
// handlers that, when the global input holder (created on first use) has a pad input object, the composition
// has its object at +0x5f0 and the pad holds button 0x2000 (virtual slot 0x30, pad 0xfd),
// pass that object to fn_7100b26470.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkTU0.h"
#include "game/nn/time.h"
#include "types.h"

struct UnkInputHolder;

struct UnkMapPadInput {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(u32 button, u32 id);
};
struct UnkMapInputHolder {
    UnkMapPadInput* input;
};

struct UnkGlobalMapComposition_b2b868 {
    u8 unk_0x0[0x5f0];
    void* field_0x5f0;
};

static inline UnkMapInputHolder* Holder() {
    UnkInputHolder* holder = g_unk_7101d47340;
    if (!holder) {
        holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return reinterpret_cast<UnkMapInputHolder*>(holder);
}

void fn_7100b2b868(UnkGlobalMapComposition_b2b868* self) {
    UnkMapPadInput* input = Holder()->input;
    if (input && self->field_0x5f0 && input->vf_0x30(0x2000, 0xfd))
        fn_7100b26470(self, self->field_0x5f0, true);
}

void fn_7100b2b93c(UnkGlobalMapComposition_b2b868* self) {
    UnkMapPadInput* input = Holder()->input;
    if (input && self->field_0x5f0 && input->vf_0x30(0x2000, 0xfd))
        fn_7100b26470(self, self->field_0x5f0, true);
}
