// Unit 2553 (CGameManager::CTunableGameManager): advances the game manager by `value`: runs two member callbacks
// over its sub-objects, then steps every active entity of its pending list (its time scaled by the entity's
// factor), refreshing the list once more when steps added entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkCallableBase_b205 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyDeallocate();
};
// A std::function-like holder of a virtual member function pointer, kept in its small buffer.
struct UnkSmallFunction_b205 {
    struct Callable {
        char* vtable;
        u64 a;
        u64 b;
    };
    union {
        Callable buf;
        u8 raw[0x20];
    };
    UnkCallableBase_b205* target;
    u64 field_0x28;
    ~UnkSmallFunction_b205() {
        if (reinterpret_cast<void*>(this) == reinterpret_cast<void*>(target))
            target->Destroy();
        else if (target)
            target->DestroyDeallocate();
    }
};

// An entity as far as this reads it: its +0xa8 virtual says whether it is stepped.
struct UnkEntity_ldec1d8 : base::reflection::ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual bool vf_0xa8();
    u8 pad_0x8[0x3a4 - 0x8];
    u8 field_0x3a4;
};

struct UnkEntityNode_ldec1d8 {
    UnkEntity_ldec1d8* value;
    UnkEntityNode_ldec1d8* next;
};

struct UnkEntityOwner_ldec1d8 {
    u8 pad_0x0[0x2690];
    u32 count;
    UnkEntityNode_ldec1d8* head;
};
static_assert(__builtin_offsetof(UnkEntityOwner_ldec1d8, head) == 0x2698, "layout");

struct UnkPlayerInfo_lf0c14c;

void fn_7100f0c14c(UnkPlayerInfo_lf0c14c* self, f32 dt);
void fn_7100d8bbac(void* self, UnkSmallFunction_b205* f, f32 value);

static inline UnkEntity_ldec1d8* AsEntity_ldec1d8(UnkEntity_ldec1d8* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()) ? object : nullptr;
}

// Steps `entity`, its time scaled by its factor unless it is held.
static inline void Step_ldec1d8(UnkEntity_ldec1d8* entity, f32 dt) {
    if (!entity) {
        fn_7100d7b068(dt, nullptr, false);
    } else if (!entity->field_0x3a4) {
        f32 factor = fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(entity));
        fn_7100d7b068(factor * dt, reinterpret_cast<UnkEntityUpd_b0220*>(entity), false);
    }
}

void fn_7100dec1d8(UnkGameManager* self, f32 value, bool flag) {
    fn_7100f0c14c(reinterpret_cast<UnkPlayerInfo_lf0c14c*>(self->field_0x38), value);
    {
        UnkSmallFunction_b205 f;
        f.buf.vtable = g_unk_7101aa87e8 + 0x10;
        f.buf.a = 0x98;
        f.buf.b = 1;
        f.target = reinterpret_cast<UnkCallableBase_b205*>(&f);
        fn_7100dec38c(self, &f, value, flag, false, false);
    }
    {
        UnkSmallFunction_b205 f;
        f.buf.vtable = g_unk_7101aa87e8 + 0x10;
        f.buf.a = 0x98;
        f.buf.b = 1;
        f.target = reinterpret_cast<UnkCallableBase_b205*>(&f);
        fn_7100d8bbac(self->field_0x2848, &f, value);
    }
    UnkEntityOwner_ldec1d8* owner = reinterpret_cast<UnkEntityOwner_ldec1d8*>(self);
    if (owner->count) {
        u32 passes = 2;
        do {
            fn_7100dec088(self);
            for (UnkEntityNode_ldec1d8* n = owner->head; n; n = n->next) {
                UnkEntity_ldec1d8* object = n->value;
                if (!object->vf_0xa8())
                    continue;
                Step_ldec1d8(AsEntity_ldec1d8(object), value);
            }
        } while (--passes && owner->count);
    }
}
