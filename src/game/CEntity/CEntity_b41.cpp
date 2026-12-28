// CEntity unit (tools/tu_map.py, the name from reflection): the reflected getter of the entity's
// bounding box ("oBBox": fn_7100d7bcc8, src/game/CEntity_2.cpp), returned as a reflected value of the
// box type g_unk_7108b6d3d0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBillboardComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEntityBox.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU105.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkEntityBounds;
UnkEntityBox fn_7100d7bcc8(const UnkEntityBounds* self);

UnkReflValue CEntity_InvokeGetter_oBBox(void*, char* obj) {
    UnkEntityBox box = fn_7100d7bcc8(
        static_cast<const UnkEntityBounds*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr));
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, &g_type_base_spatial_CAABox, &box, false);
    return r;
}

// A reflected getter (a bool): false when the entity's component at +0x228 says so (fn_7101173964);
// else what fn_7100729978 says of the object fn_7100d7c214 finds for it; else whether the render
// manager's test (fn_7100219588) passes for the entity's position (+0x44, +0x54, +0x64).

struct alignas(16) UnkEntityPos_b41a3 {
    u32 x, y, z;
};

UnkReflValue CEntity_InvokeGetter_bIsInFrustum(void*, char* obj) {
    char* self = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkActor* entity = reinterpret_cast<UnkActor*>(self);
    void* component = entity->field_0x228;
    UnkEntityPos_b41a3 pos;
    bool result;
    if (component && fn_7101173964(component)) {
        result = false;
    } else if (void* found = fn_7100d7c214(self)) {
        result = fn_7100729978(found);
    } else {
        UnkRenderManager* manager = g_unk_7101d47300;
        u32 x = reinterpret_cast<const u32&>(entity->field_0x44);
        u32 y = reinterpret_cast<const u32&>(entity->field_0x54);
        u32 z = reinterpret_cast<const u32&>(entity->field_0x64);
        pos.x = x;
        pos.y = y;
        pos.z = z;
        result = IsPositionOnScreen(manager, &pos, 0, 0);
    }
    bool value = result;
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
