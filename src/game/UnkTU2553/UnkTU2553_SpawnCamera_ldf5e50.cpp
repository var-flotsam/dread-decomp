// Unit 2553 (game manager): creates the camera entity `name` from the character class of the same name
// unless it exists, and places it above the player. Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;

struct UnkActorDefFactory;
struct UnkOwner_7100df60c0;
struct CActorComponentDef;
struct UnkOwner_71010e2278;
struct UnkArg1_71010e2278;
struct UnkArg2_71010e2278;

// A counted reference to a resource whose destructor reads the pointer once.
struct UnkSpawnDefRef_b52 {
    base::core::CAsset* ptr;

    UnkSpawnDefRef_b52& operator=(const UnkSpawnDefRef_b52& other) {
        base::core::CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkSpawnDefRef_b52() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

UnkSpawnDefRef_b52 fn_7100e051b4(UnkActorDefFactory* factory, const CStrId* name);
void* fn_7100dea8d0(UnkGameManager* manager, const char* name, void* char_class, bool flag);
void fn_71002324f0(void* entity);
void fn_71002325f8(void* entity);
CActorComponentDef* fn_7100df60c0(UnkOwner_7100df60c0* self);
CActorComponentDef* fn_7100df63a4(UnkOwner_7100df60c0* self);
void CCameraComponent_CreateSceneObjectAndControllers(UnkOwner_71010e2278* self, UnkArg1_71010e2278* a1, UnkArg2_71010e2278* a2,
                   f32 x, f32 y, f32 z);
void fn_71010e530c(char* p0, char* p1);
void fn_71010e5344(char* p0, char* p1);

struct UnkReflObject_df5e50 {
    virtual const base::reflection::CClass* GetClass();
};

struct UnkEntity_df5e50 {
    u8 pad_0x0[0x248];
    char* camera;  // 0x248
    u8 pad_0x250[0x154];
    bool field_0x3a4;
};

struct UnkPlayer_df5e50 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
};
struct UnkPlayerHandle_df5e50 {
    u8 pad_0x0[0x10];
    UnkPlayer_df5e50* player;
};
struct UnkManager_df5e50 {
    u8 pad_0x0[0x498];
    char* mode;  // 0x498: a pointer-sized field, then the mode's name
    u8 pad_0x4a0[0x29b8 - 0x4a0];
    UnkPlayerHandle_df5e50* field_0x29b8;
};

static inline bool IsEditor(UnkManager_df5e50* self) {
    if (self->mode)
        return CRntString_EqualsCString(reinterpret_cast<const CRntString*>(self->mode + 8), "EDITOR");
    return false;
}

// The character class with this name.
static inline UnkSpawnDefRef_b52 CharClass(const char* name) {
    UnkActorDefFactory* factory = g_unk_71726a0220;
    CStrId id(name, true);
    return fn_7100e051b4(factory, &id);
}

static inline void* FindByName(UnkGameManager* manager, const CStrId& name, u32 kind_value) {
    u64 id;
    alignas(8) u32 kind;
    u32 k = kind_value;
    u64 key = reinterpret_cast<UnkGameManagerKey*>(name.data)->id;
    id = key;
    kind = k;
    return fn_7100deba8c(manager, &id, &kind);
}

void fn_7100df5e50(UnkGameManager* manager, const char* name) {
    UnkManager_df5e50* self = reinterpret_cast<UnkManager_df5e50*>(manager);
    void* existing;
    {
        CStrId id(name, true);
        existing = FindByName(manager, id, g_unk_71727bebb8);
    }
    if (existing)
        return;
    UnkSpawnDefRef_b52 def = CharClass(name);
    fn_7100df60c0(reinterpret_cast<UnkOwner_7100df60c0*>(def.ptr));
    fn_7100df63a4(reinterpret_cast<UnkOwner_7100df60c0*>(def.ptr));
    void* object = fn_7100dea8d0(manager, name, def.ptr, true);
    if (!object)
        return;
    UnkReflObject_df5e50* refl = static_cast<UnkReflObject_df5e50*>(object);
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(refl->GetClass()),
                       reinterpret_cast<const base::reflection::CType*>(fn_7100d70c20())))
        return;
    UnkEntity_df5e50* entity = static_cast<UnkEntity_df5e50*>(object);
    entity->field_0x3a4 = true;
    fn_71002324f0(entity);
    fn_71002325f8(entity);
    fn_710023272c(entity);
    char* camera = entity->camera;
    if (!camera)
        return;
    IsEditor(self);
    {
        CVector3D position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 15000.0f;
        CVector3D direction;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = -1.0f;
        CCameraComponent_CreateSceneObjectAndControllers(reinterpret_cast<UnkOwner_71010e2278*>(camera),
                      reinterpret_cast<UnkArg1_71010e2278*>(&position),
                      reinterpret_cast<UnkArg2_71010e2278*>(&direction), 45.0f, 100.0f, 100000.0f);
    }
    UnkPlayerHandle_df5e50* handle = self->field_0x29b8;
    if (!handle || !handle->player)
        return;
    UnkPlayer_df5e50* player = handle->player;
    {
        const CVector3D center{player->transform[0][3], player->transform[1][3], player->transform[2][3]};
        CVector3D at = center + CVector3D{0.0f, 0.0f, 2000.0f};
        fn_71010e530c(camera, reinterpret_cast<char*>(&at));
    }
    {
        CVector3D down;
        down.x = 0.0f;
        down.y = 0.0f;
        down.z = -1.0f;
        fn_71010e5344(camera, reinterpret_cast<char*>(&down));
    }
}
