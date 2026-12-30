// CFXComponent's unit: releases the component's effects: stops every named effect, empties their dictionary and
// hands the three overlay models back to the model manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU2739.h"
#include "types.h"

struct UnkFXEntry_l14e130 {
    void* effect;
    u8 pad_0x8[0x18];
};

struct UnkFXComponent_l14e130 {
    u8 pad_0x0[0x40];
    u32 layer;  // 0x40
    u8 pad_0x44[0xc];
    UnkFXEntry_l14e130* values;   // 0x50
    base::global::CStrId* names;  // 0x58
    u32 count;                    // 0x60
    u8 pad_0x64[0x7c];
    void* model_a;  // 0xe0
    void* model_b;  // 0xe8
    u8 pad_0xf0[0x10];
    void* model_c;  // 0x100

    UnkFXEntry_l14e130* End() { return &values[count]; }
};
static_assert(__builtin_offsetof(UnkFXComponent_l14e130, model_c) == 0x100, "UnkFXComponent_l14e130 layout");

// The overlay-model manager, created on first use.
static inline UnkModelManager* Manager() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

static inline void ReleaseModel(UnkFXComponent_l14e130* self, void*& model) {
    if (model) {
        fn_71011a91c4(Manager(), model, self->layer);
        model = nullptr;
    }
}

// The effects to stop: a vector whose growth holds the old block in a local while it moves the elements over.
struct UnkEffectList_l14e130 : base::global::CRntVector<void*> {
    explicit UnkEffectList_l14e130(u32 flags) : base::global::CRntVector<void*>(flags) {}

    void Grow(u32 new_capacity) {
        if (capacity < new_capacity) {
            void* block = allocator->Allocate((u64)new_capacity * sizeof(void*), 8, flags);
            if (void* old = data) {
                __builtin_memcpy(block, old, (u64)count * sizeof(void*));
                allocator->Free(old);
            }
            data = static_cast<void**>(block);
            capacity = new_capacity;
        }
    }

    // CRntVector::PushBackCopy over Grow, with its hang when there is no step.
    void Add(void* const& effect) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Grow(new_capacity);
        data[count] = effect;
        ++count;
    }
};

struct UnkFXComponent_l14debc;

// CLEANUP(steering): a Reserve that does nothing: keeps the address of the list's array in memory for one more pass
void fn_710114e130(UnkFXComponent_l14debc* component) {
    UnkFXComponent_l14e130* self = reinterpret_cast<UnkFXComponent_l14e130*>(component);
    UnkEffectList_l14e130 stopped(0x1a);
    stopped.Reserve(stopped.count);
    for (UnkFXEntry_l14e130* e = self->values; e != self->End(); ++e)
        stopped.Add(e->effect);
    for (void* effect : stopped)
        fn_7101153c6c(self, effect);

    if (self->names) {
        for (u64 i = 0; i < self->count; ++i)
            self->names[i].Reset();
    }
    self->count = 0;

    ReleaseModel(self, self->model_a);
    ReleaseModel(self, self->model_b);
    ReleaseModel(self, self->model_c);
    stopped.Free();
}
