// Unit 2530: updates each liquid simulation of a list, gathers the values of those that ran into one
// buffer (at most 0x1ff after its first word), tells each one where its values went, and hands the
// buffer to the render manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkRefPtrArray.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2530.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct CLiquidSimulationComponent;
bool fn_7100905e9c(CLiquidSimulationComponent* self, f32 dt);
void fn_7100906208(char* p0, u32 p1, u32 p2, u32 p3);
void fn_710021a0f8(UnkRenderManager* self, const u32* values, u32 count);

// A list entry: a reference-counted holder of a liquid simulation.
struct UnkLiquidRef_da2100 : UnkRefObject {
    CLiquidSimulationComponent* liquid;  // 0x10
};
static_assert(__builtin_offsetof(UnkLiquidRef_da2100, liquid) == 0x10, "UnkLiquidRef_da2100 layout");

// The part of CLiquidSimulationComponent (src/game/CLiquidSimulationComponent.cpp) read here: the values
// it hands over and how many there are.
struct UnkLiquidValues_da2100 {
    u8 pad_0x0[0x54];
    u32 values[0x200];  // 0x54
    u8 pad_0x854[0x800];
    u32 count;  // 0x1054
};

struct UnkLiquidBatch_da2100 {
    UnkRefPtrArray liquids;  // of UnkLiquidRef_da2100
    u32 buffer[0x200];       // 0x28
    u32 used;                // 0x828
};

// The entry at `index`. When field_0x14 is set, an index past the end first grows the array to the
// next multiple of the step and then to exactly index + 1 elements, the new ones empty.
static inline UnkLiquidRef_da2100* At(UnkRefPtrArray* array, u32 index) {
    if (array->field_0x14 && array->count <= index) {
        u32 capacity = array->capacity;
        if (capacity <= index && array->step != 0)
            capacity = (index / array->step + 1) * array->step;
        fn_7100da2900(array, capacity);
        u32 n = index + 1;
        fn_7100da2900(array, n);
        for (u32 i = array->count; i < n; ++i)
            new (&array->data[i]) UnkRefPtr();
        array->count = n;
    }
    return static_cast<UnkLiquidRef_da2100*>(array->data[index].ptr);
}

static inline CLiquidSimulationComponent* Liquid(UnkRefPtrArray* array, u32 index) {
    UnkLiquidRef_da2100* p = At(array, index);
    return p ? p->liquid : nullptr;
}

static inline UnkLiquidValues_da2100* Values(CLiquidSimulationComponent* liquid) {
    return reinterpret_cast<UnkLiquidValues_da2100*>(liquid);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100da2100(UnkLiquidBatch_da2100* self, f32 dt) {
    u32* values = self->buffer;
    self->used = 1;
    u32* out = &values[1];
    for (u32 i = 0; i < self->liquids.count; ++i) {
        UnkLiquidRef_da2100* p = static_cast<UnkLiquidRef_da2100*>(self->liquids.data[i].ptr);
        if (!p || !p->liquid)
            continue;
        if (!fn_7100905e9c(Liquid(&self->liquids, i), dt)) {
            fn_7100906208(reinterpret_cast<char*>(Liquid(&self->liquids, i)), 0, 0, 0);
            continue;
        }
        u32 count = Values(At(&self->liquids, i)->liquid)->count;
        u32 room = 0x1ff - self->used;
        u32 n = count < room ? count : room;
        if (n == 0)
            continue;
        __builtin_memcpy(out, Values(Liquid(&self->liquids, i))->values, (u64)n * sizeof(u32));
        fn_7100906208(reinterpret_cast<char*>(Liquid(&self->liquids, i)), 0x200, n, self->used);
        self->used += n;
        out += n;
    }
    fn_710021a0f8(g_unk_7101d47300, values, self->used);
}
