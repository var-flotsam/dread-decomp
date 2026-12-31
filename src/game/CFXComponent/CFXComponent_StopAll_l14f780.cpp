// CFXComponent's unit (tools/tu_map.py): stops everything the component shows: the timed overlay effects,
// the overlay models attached to the owner's scene, and every named effect not marked to be kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <type_traits>

#include "base/global/CRntVector.h"
#include "game/CFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "types.h"

struct UnkFXComponent_ovb51;

struct UnkStopScene_l14f780 {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkStopOwner_l14f780 {
    u8 pad_0x0[0x1b5];
    bool blocked;  // 0x1b5
    u8 pad_0x1b6[0x72];
    UnkStopScene_l14f780* scene_holder;  // 0x228
};

struct UnkStopModel_l14f780 {
    u8 pad_0x0[0x119];
    bool on;  // 0x119
};

struct UnkStopEntry_l14f780 {
    void* effect;
    bool saved;  // 0x8
    bool keep;  // 0x9
    u8 pad_0xa[0x16];
};

struct UnkStopComponent_l14f780 {
    u8 pad_0x0[0x30];
    UnkStopOwner_l14f780* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkStopEntry_l14f780* values;  // 0x50
    void* names;  // 0x58
    u32 count;  // 0x60
    u8 pad_0x64[0x68];
    f32 timer_a;  // 0xcc
    f32 timer_b;  // 0xd0
    f32 field_0xd4;
    f32 field_0xd8;
    f32 field_0xdc;
    u8 pad_0xe0[0x20];
    UnkStopModel_l14f780* model;  // 0x100
    u8 pad_0x108[0x38];
    void* effect_a;  // 0x140
    u8 pad_0x148[0x10];
    void* effect_b;  // 0x158
    void* attached_scene;  // 0x160

    UnkStopEntry_l14f780* End() { return &values[count]; }
};
static_assert(__builtin_offsetof(UnkStopComponent_l14f780, attached_scene) == 0x160, "UnkStopComponent_l14f780 layout");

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

// A CRntVector with its elements kept as bytes: only the accessors know their type (as UnkRawVector_l15649c in
// CFXComponent_Refresh_l15649c.cpp).
template <class T>
struct UnkRawVector_l14f780 : base::global::CRntVector<std::aligned_storage_t<sizeof(T), alignof(T)>> {
    using Slot = std::aligned_storage_t<sizeof(T), alignof(T)>;
    using base::global::CRntVector<Slot>::CRntVector;

    T* begin() { return reinterpret_cast<T*>(this->data); }
    T* end() { return begin() + this->count; }
    void Add(const T& value) { this->PushBackCopy(reinterpret_cast<const Slot&>(value)); }
    void Free() {
        if (T* items = begin()) {
            this->Clear();
            this->allocator->Free(items);
        }
    }
};

void fn_710114f780(UnkFXComponent_ovb51* component) {
    UnkStopComponent_l14f780* self = reinterpret_cast<UnkStopComponent_l14f780*>(component);

    self->timer_a = 0.0f;
    if (self->effect_a) {
        fn_710014580c(Manager()->models[0], self->effect_a);
        self->effect_a = nullptr;
    }
    self->timer_b = 0.0f;
    if (self->effect_b)
        fn_710014580c(Manager()->models[1], self->effect_b);

    UnkStopScene_l14f780* holder = self->owner->scene_holder;
    if (holder && holder->scene)
        fn_710014580c(Manager()->models[2], holder->scene);

    fn_7101150180(component);

    self->field_0xd4 = 0.0f;
    self->field_0xd8 = 0.0f;
    self->field_0xdc = 0.0f;
    if (self->attached_scene)
        fn_710014580c(Manager()->models[4], self->attached_scene);

    if (self->model && !self->owner->blocked && self->model->on)
        fn_7100145818(reinterpret_cast<UnkOverlayModel*>(self->model), false);
    if (self->owner && fn_7100df5c38(g_unk_7101d47310, self->owner))
        fn_710115351c(reinterpret_cast<UnkFXComponent_b0052*>(component));

    UnkRawVector_l14f780<void*> stopped(0x1a);
    for (UnkStopEntry_l14f780* e = self->values; e != self->End(); ++e) {
        if (!e->keep)
            stopped.Add(e->effect);
    }
    for (void* effect : stopped)
        fn_7101153c6c(self, effect);
    stopped.Free();
}
