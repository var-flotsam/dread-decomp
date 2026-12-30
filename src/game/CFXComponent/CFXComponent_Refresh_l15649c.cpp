// CFXComponent's unit (tools/tu_map.py): stops the overlay effects and models, then re-applies the switch
// state of every named effect that has one and drops (fn_7101153c6c) every one that has none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <type_traits>

#include "base/global/CRntVector.h"
#include "game/CFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "types.h"

struct UnkFXComponent_ovb51;

struct UnkRefreshScene_l15649c {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkRefreshOwner_l15649c {
    u8 pad_0x0[0x1b5];
    bool blocked;  // 0x1b5
    u8 pad_0x1b6[0x72];
    UnkRefreshScene_l15649c* scene_holder;  // 0x228
};

struct UnkRefreshModel_l15649c {
    u8 pad_0x0[0x119];
    bool on;  // 0x119
};

struct UnkRefreshEffect_l15649c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void SetOn(bool on);  // 0x40
    u32 flags : 24;  // 0x8
    u32 kind : 8;  // 0xb
    u8 pad_0xc[0x10d];
    u8 on;  // 0x119
};
static_assert(__builtin_offsetof(UnkRefreshEffect_l15649c, on) == 0x119, "UnkRefreshEffect_l15649c layout");

struct UnkRefreshEntry_l15649c {
    UnkRefreshEffect_l15649c* effect;
    bool saved;  // 0x8
    bool keep;  // 0x9
    u8 pad_0xa[0x6];
    void* switch_state;  // 0x10
    u8 on;  // 0x18
    u8 pad_0x19[0x7];
};

struct UnkRefreshComponent_l15649c {
    u8 pad_0x0[0x30];
    UnkRefreshOwner_l15649c* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkRefreshEntry_l15649c* values;  // 0x50
    void* names;  // 0x58
    u32 count;  // 0x60
    u8 pad_0x64[0x68];
    f32 timer_a;  // 0xcc
    f32 timer_b;  // 0xd0
    f32 field_0xd4;
    f32 field_0xd8;
    f32 field_0xdc;
    u8 pad_0xe0[0x20];
    UnkRefreshModel_l15649c* model;  // 0x100
    u8 pad_0x108[0x38];
    void* effect_a;  // 0x140
    u8 pad_0x148[0x10];
    void* effect_b;  // 0x158
    void* attached_scene;  // 0x160

    UnkRefreshEntry_l15649c* End() { return &values[count]; }
};
static_assert(__builtin_offsetof(UnkRefreshComponent_l15649c, attached_scene) == 0x160, "UnkRefreshComponent_l15649c layout");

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

// Stops the timed overlay effects and detaches the overlay models from the owner's scene.
static inline void StopOverlays(UnkRefreshComponent_l15649c* self) {
    UnkFXComponent_ovb51* component = reinterpret_cast<UnkFXComponent_ovb51*>(self);
    self->timer_a = 0.0f;
    if (self->effect_a) {
        fn_710014580c(Manager()->models[0], self->effect_a);
        self->effect_a = nullptr;
    }
    self->timer_b = 0.0f;
    if (self->effect_b)
        fn_710014580c(Manager()->models[1], self->effect_b);

    UnkRefreshScene_l15649c* holder = self->owner->scene_holder;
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
}

// A CRntVector with its elements kept as bytes: only the accessors know their type. (The original keeps one copy of the
// old array through a growth; with an array of typed pointers the compiler makes two.)
template <class T>
struct UnkRawVector_l15649c : base::global::CRntVector<std::aligned_storage_t<sizeof(T), alignof(T)>> {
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

void fn_710115649c(void* p) {
    UnkRefreshComponent_l15649c* self = static_cast<UnkRefreshComponent_l15649c*>(p);
    StopOverlays(self);

    UnkRawVector_l15649c<UnkRefreshEffect_l15649c*> dropped(0x1a);
    for (UnkRefreshEntry_l15649c* e = self->values; e != self->End(); ++e) {
        if (!e->switch_state) {
            dropped.Add(e->effect);
            continue;
        }
        UnkRefreshEffect_l15649c* effect = e->effect;
        u8 on = e->on;
        if (effect->kind == 4 && effect && (on != 0) != (effect->on != 0)) {
            void* scene = self->owner->scene_holder->scene;
            if (on && scene)
                fn_71001457fc(effect, scene, 1);
            else if (scene)
                fn_710014580c(effect, scene);
        }
        effect->SetOn(on != 0);
    }
    for (UnkRefreshEffect_l15649c* effect : dropped)
        fn_7101153c6c(self, effect);
    dropped.Free();
}
