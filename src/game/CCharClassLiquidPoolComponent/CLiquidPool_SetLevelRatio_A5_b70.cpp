// Liquid pool (unit 1394, CCharClassLiquidPoolComponent): turns a height into a ratio of the pool's extent and
// passes it on to the simulation at +0xc88's +0x10. The three virtual getters (slots 0x180 and 0x178) return a
// vector through x8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLiquidSimulationComponent.h"
#include "game/UnkKraidCreatureVec.h"
#include "types.h"

struct UnkLiquidSimHolder_A5_b70 {
    u8 unk_0x0[0x10];
    void* sim;
};

struct UnkLiquidPool_A5_b70 {
    void** vtable;
    u8 unk_0x8[0xc80];
    UnkLiquidSimHolder_A5_b70* holder;  // +0xc88

    UnkKraidCreatureVec vf_0x180() {
        return reinterpret_cast<UnkKraidCreatureVec (*)(UnkLiquidPool_A5_b70*)>(vtable[0x180 / 8])(this);
    }
    UnkKraidCreatureVec vf_0x178() {
        return reinterpret_cast<UnkKraidCreatureVec (*)(UnkLiquidPool_A5_b70*)>(vtable[0x178 / 8])(this);
    }
};

void fn_7100901900(UnkLiquidPool_A5_b70* self, const f32* height, u32 a, bool b) {
    f32 h = *height;
    UnkKraidCreatureVec pos = self->vf_0x180();
    f32 base = pos.x;
    UnkKraidCreatureVec ext = self->vf_0x178();
    f32 extent = ext.x;
    UnkKraidCreatureVec size = self->vf_0x178();
    if (self->holder != nullptr && self->holder->sim != nullptr) {
        f32 width = size.x;
        f32 ratio = (h - (base + extent * -0.5f)) / width;
        fn_7100905d8c(self->holder->sim, ratio, a, b);
    }
}
