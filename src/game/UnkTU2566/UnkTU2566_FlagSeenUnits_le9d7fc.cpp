// CTunableMinimapManager's unit (2566): for every central unit whose shape holds the player, stores true under the
// unit's name (when its link holds a target) and under every door's name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkDoorList_b0193.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerNamedDef.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU365.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

static inline UnkSubId_7100fc4b34 SubId(UnkGameManagerNamedDef& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

static inline void SetBool(CBlackboard* blackboard, const CStrId& section_id, const UnkSubId_7100fc4b34& key,
                           const bool& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = const_cast<bool*>(&value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&key.id)), &v);
        }
    }
}

struct UnkMinimapSelf_le9d7fc {
    u8 pad_0x0[0x110];
    CStrId name;  // 0x110
};

struct UnkNamedDef_le9d7fc {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkCentralUnit_le9d7fc : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkNamedDef_le9d7fc* def;  // 0x18
    u8 pad_0x20[0x418];
    u8 link[0x170];  // 0x438
    u8 part[0x8];    // 0x5a8
};

struct UnkCentralUnitEntry_le9d7fc {
    u8 pad_0x0[0x10];
    UnkCentralUnit_le9d7fc* object;  // 0x10
};

struct UnkDoor_le9d7fc {
    u8 pad_0x0[0x18];
    UnkNamedDef_le9d7fc* def;  // 0x18
};

struct UnkDoorEntry_le9d7fc {
    u8 pad_0x0[0x10];
    UnkDoor_le9d7fc* object;  // 0x10
};

struct UnkView_le9d7fc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const base::math::CVector2D* point);  // whether the shape holds the point
};

struct UnkTracker_le9d7fc {
    u8 pad_0x0[0x30];
    UnkView_le9d7fc* view;  // 0x30
};

struct UnkPlayerPosition_le9d7fc {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    base::math::CVector3D Position() const { return {x, y, z}; }
};

// What a handle leads to (nothing for no handle).
static inline auto TargetOf_le9d7fc(UnkBreakableTarget* handle) -> decltype(handle->field_0x10) {
    return handle ? handle->field_0x10 : nullptr;
}

// Whether the player is inside the shape, seen from above.
static inline bool HoldsPlayer(UnkView_le9d7fc* view) {
    UnkPlayerPosition_le9d7fc* player = reinterpret_cast<UnkPlayerPosition_le9d7fc*>(fn_7100dec788(g_unk_7101d47310));
    base::math::CVector3D position3d = player->Position();
    base::math::CVector2D position;
    fn_710007b430(&position, &position3d);
    return view->vf_0x50(&position);
}

void fn_7100e9d7fc(UnkMapData* map) {
    UnkMinimapSelf_le9d7fc* self = reinterpret_cast<UnkMinimapSelf_le9d7fc*>(map);
    UnkGameManager* manager = g_unk_7101d47310;
    CStrId section_id = fn_7100dfbda4(manager, self->name);
    UnkCentralUnitList* units = fn_7100772c98();
    UnkCentralUnitEntry_le9d7fc** it = reinterpret_cast<UnkCentralUnitEntry_le9d7fc**>(units->data);
    for (UnkCentralUnitEntry_le9d7fc** end = it + units->count; it != end; ++it) {
        ReflectedObject* object = *it ? (*it)->object : nullptr;
        UnkCentralUnit_le9d7fc* unit =
            object == nullptr || !fn_710009d50c(object->refl_GetDynamicClass(), fn_710076cf58())
                ? nullptr
                : static_cast<UnkCentralUnit_le9d7fc*>(object);
        void* link = TargetOf_le9d7fc(*fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(unit->part)));
        if (!link)
            continue;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710077d9b4()))
            continue;
        UnkTracker_le9d7fc* tracker = reinterpret_cast<UnkTracker_le9d7fc*>(fn_710028aca8(link));
        if (!tracker || !tracker->view)
            continue;
        if (!HoldsPlayer(tracker->view))
            continue;

        // The unit's own flag, when its link holds a target.
        if (TargetOf_le9d7fc(*reinterpret_cast<UnkBreakableTarget**>(
                fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(unit->link))))) {
            UnkSubId_7100fc4b34 key = SubId(reinterpret_cast<UnkGameManagerNamedDef&>(g_unk_71727c9968), unit->def->name);
            SetBool(&manager->field_0x968, section_id, key, true);
        }

        // Every door's flag.
        UnkDoorList_b0193* doors = fn_71007b5d90();
        UnkDoorEntry_le9d7fc** door_it = reinterpret_cast<UnkDoorEntry_le9d7fc**>(doors->items);
        for (UnkDoorEntry_le9d7fc** door_end = door_it + doors->count; door_it != door_end; ++door_it) {
            UnkDoor_le9d7fc* door = *door_it ? (*door_it)->object : nullptr;
            UnkSubId_7100fc4b34 key = SubId(reinterpret_cast<UnkGameManagerNamedDef&>(g_unk_71727c9968), door->def->name);
            SetBool(&manager->field_0x968, section_id, key, true);
        }
    }
}
