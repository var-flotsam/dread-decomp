// Unit 2666 (lua_bind): places the entity a name finds at a landmark plus an offset (optionally
// snapped by its movement), turns it as the landmark is turned and tells its movement the direction;
// optionally passes a value and the camera flag on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
using base::math::Vector3;

struct lua_State;

struct UnkTeleportMovement_l07dfb0 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8();
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8();
    virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118();
    virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158();
    virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178();
    virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190();
    virtual Vector3 vf_0x198(const Vector3* position, f32 range, void* a, void* b);
    virtual void vf_0x1a0(); virtual void vf_0x1a8(); virtual void vf_0x1b0(); virtual void vf_0x1b8();
    virtual void vf_0x1c0(); virtual void vf_0x1c8(); virtual void vf_0x1d0(); virtual void vf_0x1d8();
    virtual void vf_0x1e0(); virtual void vf_0x1e8(); virtual void vf_0x1f0(); virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208(Vector3* direction);
    u8 pad_0x8[0x38];
    Vector3 direction;  // 0x40
};

struct UnkTeleportEntity_l07dfb0 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8();
    virtual void vf_0xd0(const Vector3* position, bool now);
    virtual void vf_0xd8(const Vector3* angle, bool now);

    u8 pad_0x8[0x1e8];
    UnkTeleportMovement_l07dfb0* movement;  // 0x1f0
};

static inline UnkTeleportEntity_l07dfb0* FindById(UnkGameManager* manager, const CStrId& id,
                                                    u32 flags_value) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = flags_value;
    return reinterpret_cast<UnkTeleportEntity_l07dfb0*>(fn_7100debbc8(manager, &key, &flags));
}

inline Vector3 Add(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

int fn_710107dfb0(lua_State* L) {
    const char* entity_name;
    const char* landmark_name;
    f32 value;
    bool camera;
    bool snap;
    Vector3 offset(0.0f, 0.0f, 0.0f);
    if (!fn_71010c0270(L, "ssbfbfff", &entity_name, &landmark_name, &snap, &value, &camera, &offset.x, &offset.y,
                       &offset.z))
        return 0;

    UnkTeleportEntity_l07dfb0* entity;
    {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(entity_name, true);
        entity = FindById(manager, id, g_unk_71727bebb8);
    }
    if (!entity)
        return 1;
    UnkLuaNode_b0160* node;
    {
        CStrId id(landmark_name, true);
        node = CLandmarkComponent_FindById(&id);
    }
    if (!node)
        return 1;

    Vector3 position = Add(fn_71008a32f8(node), offset);
    if (snap) {
        if (UnkTeleportMovement_l07dfb0* movement = entity->movement)
            position = movement->vf_0x198(&position, 1000.0f, nullptr, nullptr);
    }
    entity->vf_0xd0(&position, true);
    {
        Vector3 angle = fn_71008a3314(node);
        entity->vf_0xd8(&angle, true);
    }
    if (UnkTeleportMovement_l07dfb0* movement = entity->movement) {
        Vector3 direction(!(fn_71008a32f8(node).y >= 0.0f) ? -1.0f : 1.0f, 0.0f, 0.0f);
        movement->vf_0x208(&direction);
        movement->direction = direction;
    }
    if (value > 0.0f)
        fn_7100d7babc(reinterpret_cast<UnkWeakTarget*>(entity), true, value);
    if (camera) {
        if (CCameraComponent* component = fn_7100defcec(g_unk_7101d47310))
            fn_71010e46cc(component, camera);
    }
    return 0;
}
