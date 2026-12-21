// Unit 2553 (CGameManager::CTunableGameManager): advances the game manager by `value`: runs two member callbacks
// over its sub-objects, then steps every active entity of its pending list (its time scaled by the entity's
// factor), refreshing the list once more when steps added entries. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkCallableBase_ldec1d8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyDeallocate();
};

// A std::function-like holder of a virtual member function pointer, kept in its small buffer.
struct UnkMemberFunction_ldec1d8 {
    struct Callable {
        char* vtable;
        u64 offset;
        u64 adjust;
        u64 pad;
    };
    Callable buf;
    UnkCallableBase_ldec1d8* target;
    u64 field_0x28;

    explicit UnkMemberFunction_ldec1d8(u64 vtableOffset) {
        buf.vtable = g_unk_7101aa87e8 + 0x10;
        buf.offset = vtableOffset;
        buf.adjust = 1;
        target = reinterpret_cast<UnkCallableBase_ldec1d8*>(this);
    }
    ~UnkMemberFunction_ldec1d8() {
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

struct UnkFactorEntity;
struct UnkEntityUpd_b0220;

char* fn_7100f0c14c(char* self);
void fn_7100dec38c(UnkGameManager* self, UnkMemberFunction_ldec1d8* f, bool flag, u32 a, u32 b, f32 value);
void fn_7100d8bbac(void* self, UnkMemberFunction_ldec1d8* f, f32 value);
f32 fn_7100d7ce40(UnkFactorEntity* self);
void fn_7100d7b068(UnkEntityUpd_b0220* self, f32 dt, bool flag);

static inline UnkEntity_ldec1d8* AsEntity_ldec1d8(UnkEntity_ldec1d8* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()) ? object : nullptr;
}

void fn_7100dec1d8(UnkGameManager* self, f32 value, bool flag) {
    fn_7100f0c14c(reinterpret_cast<char*>(self->field_0x38));
    {
        UnkMemberFunction_ldec1d8 f(0x98);
        fn_7100dec38c(self, &f, flag, 0, 0, value);
    }
    {
        UnkMemberFunction_ldec1d8 f(0x98);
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
                UnkEntity_ldec1d8* entity = AsEntity_ldec1d8(object);
                f32 dt = value;
                if (entity) {
                    if (entity->field_0x3a4)
                        continue;
                    dt = fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(entity)) * value;
                }
                fn_7100d7b068(reinterpret_cast<UnkEntityUpd_b0220*>(entity), dt, false);
            }
        } while (--passes && owner->count);
    }
}
