// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): hands a callback the player, the
// objects of a global list, the manager's target and, when asked, every entity of the manager's map,
// each with a time scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CMovablePlatformComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

struct UnkEntityState;
bool fn_7100d7b1f8(const UnkEntityState* self);
struct UnkList_kr;
[[noreturn]] void fn_7100e06200();  // throws bad_function_call

struct UnkEntity_dec38c : base::reflection::ReflectedObject {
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

    u8 pad_0x8[0x2e8];
    void* field_0x2f0;
    u8 pad_0x2f8[0xac];
    bool field_0x3a4;
};
static_assert(__builtin_offsetof(UnkEntity_dec38c, field_0x3a4) == 0x3a4, "placeholder layout");

static inline bool IsActive_dec38c(UnkEntity_dec38c* entity) {
    return fn_7100d7b1f8(reinterpret_cast<const UnkEntityState*>(entity));
}
static inline f32 TimeFactor_dec38c(UnkEntity_dec38c* entity) {
    return fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(entity));
}

// The callback (a std::function<void(UnkEntity_dec38c*, f32, bool)>).
struct UnkVisitCallable_dec38c {
    virtual ~UnkVisitCallable_dec38c();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void Call(UnkEntity_dec38c*& entity, f32& scale, bool& flag);
};
struct UnkVisitFunction_dec38c {
    u8 buf[0x20];
    UnkVisitCallable_dec38c* target;

    void operator()(UnkEntity_dec38c* entity, f32 scale) const {
        UnkEntity_dec38c* arg = entity;
        f32 s = scale;
        bool flag = false;
        if (!target)
            fn_7100e06200();
        target->Call(arg, s, flag);
    }
};

// The objects fn_71009526a4 lists: each one's +0x10 holds an object whose +0x30 is the entity.
struct UnkListOwner_dec38c {
    u8 pad_0x0[0x30];
    UnkEntity_dec38c* entity;
};
struct UnkListItem_dec38c {
    u8 pad_0x0[0x10];
    UnkListOwner_dec38c* owner;
};
struct UnkList_dec38c {
    UnkListItem_dec38c** data;
    u32 count;
};

struct UnkMapNode_dec38c {
    void* key;
    UnkEntity_dec38c* value;
    UnkMapNode_dec38c* next;
};

struct UnkGameMode_dec38c {
    u8 pad_0x0[0x8];
    base::global::CRntString name;
};

struct UnkPlayerRef_dec38c {
    u8 pad_0x0[0x10];
    UnkEntity_dec38c* target;
};

struct UnkGameManager_dec38c {
    u8 pad_0x0[0x498];
    UnkGameMode_dec38c* field_0x498;
    u8 pad_0x4a0[0x2440 - 0x4a0];
    bool field_0x2440;  // set while the player is visited
    u8 pad_0x2441[0x2638 - 0x2441];
    UnkMapNode_dec38c* field_0x2638;
    u8 pad_0x2640[0x29b8 - 0x2640];
    UnkPlayerRef_dec38c* field_0x29b8;

    bool IsMode(const char* name) const {
        UnkGameMode_dec38c* mode = field_0x498;
        return mode && CRntString_EqualsCString(&mode->name, name);
    }
};
static_assert(__builtin_offsetof(UnkGameManager_dec38c, field_0x29b8) == 0x29b8, "placeholder layout");

static inline bool IsEntity_dec38c(UnkEntity_dec38c* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20());
}

void fn_7100dec38c(UnkGameManager* manager, UnkSmallFunction_b205* function, f32 scale, bool with_target,
                   bool with_extra, bool in_viewer) {
    auto* self = reinterpret_cast<UnkGameManager_dec38c*>(manager);
    auto& visit = *reinterpret_cast<UnkVisitFunction_dec38c*>(function);
    if (!visit.target)
        return;

    UnkPlayerRef_dec38c* ref = self->field_0x29b8;
    UnkEntity_dec38c* player = ref ? ref->target : nullptr;
    if (player || self->IsMode("MAINMENU")) {
        auto* list = reinterpret_cast<UnkList_dec38c*>(fn_71009526a4());
        for (UnkListItem_dec38c **it = list->data, **end = it + list->count; it != end; ++it) {
            UnkEntity_dec38c* entity = (*it)->owner->entity;
            if (IsActive_dec38c(entity) && !entity->field_0x3a4)
                visit(entity, TimeFactor_dec38c(entity) * scale);
        }
    }

    self->field_0x2440 = true;
    if (player && IsActive_dec38c(player))
        visit(player, scale);
    self->field_0x2440 = false;

    // The map's entities are visited along with a player (fn_7100dec7a0's, when asked).
    if (with_extra)
        player = static_cast<UnkEntity_dec38c*>(fn_7100dec7a0(self));

    auto* target = reinterpret_cast<UnkEntity_dec38c*>(fn_7100decab0(manager));
    if (target && with_target && IsActive_dec38c(target) && !fn_7101196fd8(g_unk_7101d47330))
        visit(target, scale);

    if (player || self->IsMode("MAINMENU") || (in_viewer && self->IsMode("VIEWER"))) {
        for (UnkMapNode_dec38c* node = self->field_0x2638; node; node = node->next) {
            UnkEntity_dec38c* object = node->value;
            if (object->vf_0xa8()) {
                if (!IsEntity_dec38c(object))
                    visit(object, scale);
                else if (!object->field_0x2f0 && !object->field_0x3a4)
                    visit(object, TimeFactor_dec38c(object) * scale);
            }
        }
    }
}
