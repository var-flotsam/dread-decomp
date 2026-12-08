// Unit 2666 Lua binding: places the entity a name finds at a landmark (plus an offset), optionally
// snapped by its component at +0x1f0, turns it as the landmark is turned, and optionally hands the
// value and the camera flag on. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CCameraComponent.h"
#include "game/CLandmarkComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct UnkLuaNode_b0160;
base::math::Vector3 fn_71008a32f8(UnkLuaNode_b0160* node);
base::math::Vector3 fn_71008a3314(UnkLuaNode_b0160* node);

struct UnkTeleportPos {
    f32 x, y, z;
};

struct UnkTeleportSnap {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::Vector3 field_0x40;

    UnkTeleportPos Snap(const UnkTeleportPos* pos, f32 range) {
        return reinterpret_cast<UnkTeleportPos (*)(UnkTeleportSnap*, const UnkTeleportPos*, f32, void*, void*)>(
            vtable[0x198 / 8])(this, pos, range, nullptr, nullptr);
    }
    void AdjustDirection(base::math::Vector3* dir) {
        reinterpret_cast<void (*)(UnkTeleportSnap*, base::math::Vector3*)>(vtable[0x208 / 8])(this, dir);
    }
};

struct UnkTeleportEntity {
    void** vtable;
    u8 pad_0x8[0x1e8];
    UnkTeleportSnap* field_0x1f0;

    void SetPosition(const UnkTeleportPos* pos, bool flag) {
        reinterpret_cast<void (*)(UnkTeleportEntity*, const UnkTeleportPos*, bool)>(vtable[0xd0 / 8])(this, pos,
                                                                                                     flag);
    }
    void SetOrientation(const base::math::Vector3* rot, bool flag) {
        reinterpret_cast<void (*)(UnkTeleportEntity*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(
            this, rot, flag);
    }
};

s32 fn_710107dfb0(lua_State* L) {
    const char* name;
    const char* landmark;
    f32 value;
    bool camera;
    bool snap;
    UnkTeleportPos offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (!fn_71010c0270(L, "ssbfbfff", &name, &landmark, &snap, &value, &camera, &offset.x, &offset.y, &offset.z))
        return 0;

    UnkWeakTarget* target;
    {
        UnkGameManager* manager = g_unk_7101d47310;
        u64 key;
        CStrId id(name, true);
        u32 kind;
        u32 kind_value = g_unk_71727bebb8;
        key = id.data->Key();
        kind = kind_value;
        target = fn_7100debbc8(manager, &key, &kind);
    }
    if (!target)
        return 1;
    UnkLuaNode_b0160* node;
    {
        CStrId id(landmark, true);
        node = CLandmarkComponent_FindById(&id);
    }
    if (!node)
        return 1;

    UnkTeleportEntity* entity = reinterpret_cast<UnkTeleportEntity*>(target);
    UnkTeleportPos pos;
    {
        base::math::Vector3 base_pos = fn_71008a32f8(node);
        pos.x = base_pos.x + offset.x;
        pos.y = base_pos.y + offset.y;
        pos.z = base_pos.z + offset.z;
    }
    if (snap) {
        if (UnkTeleportSnap* snapper = entity->field_0x1f0) {
            UnkTeleportPos snapped = snapper->Snap(&pos, 1000.0f);
            pos = snapped;
        }
    }
    entity->SetPosition(&pos, true);
    {
        base::math::Vector3 rot = fn_71008a3314(node);
        entity->SetOrientation(&rot, true);
    }

    if (UnkTeleportSnap* snapper = entity->field_0x1f0) {
        base::math::Vector3 landmark_pos = fn_71008a32f8(node);
        base::math::Vector3 dir(landmark_pos.y < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f);
        snapper->AdjustDirection(&dir);
        snapper->field_0x40 = dir;
    }
    if (value > 0.0f)
        fn_7100d7babc(target, true, value);
    if (camera) {
        if (void* cam = fn_7100defcec(g_unk_7101d47310))
            fn_71010e46cc(cam, camera);
    }
    return 0;
}
