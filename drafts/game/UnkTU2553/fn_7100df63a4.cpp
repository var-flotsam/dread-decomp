#include "types.h"
#include "base/UnkAtExit.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/CActorComponentDef.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU99.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "base/UnkPooledStrId.h"
#include "base/reflection/CClass.h"
#include "game/UnkKeyId_b0129.h"
#include "game/UnkTUProperty.h"
#include "game/sound/UnkMgr_0xf18.h"

using base::global::CStrId;

// A registered class as a factory: the instance size at +0x18 and its constructor at +0x28.
struct UnkRegClassView_7100df60c0 {
    u8 pad_0x0[0x18];
    u64 field_0x18;  // 0x18
    u8 pad_0x20[8];
    void (*field_0x28)(void*);  // 0x28
};

struct UnkComponentDef_7100df60c0 {
    u8 pad_0x0[8];
    CStrId field_0x8;   // 0x8
    CStrId field_0x10;  // 0x10
};

struct UnkOwner_7100df60c0 {
    u8 pad_0x0[0xa0];
    base::global::CRntVector<UnkComponentDef_7100df60c0*> field_0xa0;  // 0xa0
};

// The "CAMERA" id, built on first use and released at exit.
struct UnkCameraId_7100df60c0 {
    base::global::StrIdBase field_0x0;  // 0x0
    UnkCameraId_7100df60c0() : field_0x0("CAMERA", true) { fn_7100000250(CStrId_Destroy, this, g_unk_7101a19000); }
};

inline const CStrId& CameraId_7100df60c0() {
    static UnkCameraId_7100df60c0 s_id;
    return static_cast<const CStrId&>(s_id.field_0x0);
}

// Creates an instance of the registered class when it is an actor component def.
static inline UnkComponentDef_7100df60c0* CreateDef_7100df60c0(UnkRegClass_b0129* reg) {
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(reg),
                       reinterpret_cast<const base::reflection::CType*>(fn_71002525c0())))
        return nullptr;
    const UnkRegClassView_7100df60c0* c = reinterpret_cast<const UnkRegClassView_7100df60c0*>(reg);
    if (!c->field_0x28)
        return nullptr;
    void* p = GetDefaultAllocator()->Allocate(c->field_0x18, 8, 5);
    if (p)
        c->field_0x28(p);
    return static_cast<UnkComponentDef_7100df60c0*>(p);
}

static inline void SetClassName_7100df60c0(UnkComponentDef_7100df60c0* def, CStrId name) {
    def->field_0x10 = name;
}

// The "SCRIPT" id, built on first use and released at exit.
struct UnkScriptId_7100df63a4 {
    base::global::StrIdBase field_0x0;  // 0x0
    UnkScriptId_7100df63a4() : field_0x0("SCRIPT", true) { fn_7100000250(CStrId_Destroy, this, g_unk_7101a19000); }
};

inline const CStrId& ScriptId_7100df63a4() {
    static UnkScriptId_7100df63a4 s_id;
    return static_cast<const CStrId&>(s_id.field_0x0);
}

// Creates the def registered for a component class, names it with the given id and the class's name,
// and appends it to the owner's defs.
template <const base::reflection::CClass* (*GetClass)(), const CStrId& (*Id)()>
static inline UnkComponentDef_7100df60c0* AddComponentDef(UnkOwner_7100df60c0* self) {
    UnkRegClass_b0129* reg = fn_7100253834(reinterpret_cast<const UnkKeyId_b0129*>(&GetClass()->sName));
    UnkComponentDef_7100df60c0* def = CreateDef_7100df60c0(reg);
    def->field_0x8 = Id();
    SetClassName_7100df60c0(def, GetClass()->sName);
    self->field_0xa0.PushBack(def);
    return def;
}

// The camera component's def, "CAMERA".
UnkComponentDef_7100df60c0* fn_7100df60c0(UnkOwner_7100df60c0* self) {
    return AddComponentDef<fn_71010df7a0, CameraId_7100df60c0>(self);
}

// The script component's def, "SCRIPT".
UnkComponentDef_7100df60c0* fn_7100df63a4(UnkOwner_7100df60c0* self) {
    return AddComponentDef<fn_7101139a60, ScriptId_7100df63a4>(self);
}
