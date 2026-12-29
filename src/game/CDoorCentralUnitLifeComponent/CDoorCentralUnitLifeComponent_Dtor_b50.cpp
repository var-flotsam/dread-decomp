// CDoorCentralUnitLifeComponent unit (tools/tu_map.py, the name from reflection): the destructor: this
// class's vtable (g_unk_7101a7e628); the listener at +0xc28 (vtable g_unk_7101a22d48) detaches itself
// from the owner of its counted link and drops the link's reference (as in
// src/game/CAbilityGhostAura/UnkListenerDtors_b40.cpp); the handle at +0xc10 is released
// (fn_7100565ef0) and the slot cleared; then the base destructor fn_71008ceda0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU811.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a7e628[];

struct UnkTutoHandle;
void fn_71008ceda0(void* self);

struct UnkDoorListener {
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18
};

struct UnkDoorCentralUnitLife {
    void** vtable;
    u8 unk_0x8[0xc08];
    UnkTutoHandle* handle;  // 0xc10
    u64 field_0xc18;
    u64 field_0xc20;
    UnkDoorListener listener;  // 0xc28
};

static inline void Destroy(UnkDoorCentralUnitLife* self) {
    self->vtable = &g_unk_7101a7e628[2];
    UnkDoorListener* l = &self->listener;
    l->vtable = &g_unk_7101a22d48[2];
    if (WeakHandle* link = l->link) {
        bool held = true;
        if (UnkWeakTarget* target = link->target) {
            fn_710117b3f0(target, l);
            link = l->link;
            held = link != nullptr;
        }
        if (held && --link->ref_count == 0)
            link->vf_0x10();
    }
    UnkTutoHandle** slot = &self->handle;
    if (UnkTutoHandle* handle = *slot) {
        fn_7100565ef0(handle, slot);
        *slot = nullptr;
    }
    self->field_0xc20 = 0;
    self->field_0xc18 = 0;
    fn_71008ceda0(self);
}

void CDoorCentralUnitLifeComponent_Destroy(UnkDoorCentralUnitLife* self) {
    Destroy(self);
}

// The deleting form.
void CDoorCentralUnitLifeComponent_DestroyAndDelete(UnkDoorCentralUnitLife* self) {
    Destroy(self);
    operator delete(self);
}
