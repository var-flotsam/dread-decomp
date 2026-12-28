// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaVec3_b0164.h"
#include "game/UnkStrIdHash_b0164.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

struct UnkTarget_b0164;
struct UnkTargetVTable_b0164 {
    void* pad_0x0[26];
    void (*vf_0xd0)(UnkTarget_b0164* self, const UnkLuaVec3_b0164* v, bool flag);
    void (*vf_0xd8)(UnkTarget_b0164* self, const UnkLuaVec3_b0164* v, bool flag);
};
struct UnkTarget_b0164 {
    UnkTargetVTable_b0164* vtable;
};

namespace lua_bind {
s32 TeleportEntityToRawPos(lua_State* L) {
    f32 speed;
    u32 flags;
    const char* name;
    f32 yaw;
    bool flag;
    UnkLuaVec3_b0164 v;
    if (fn_71010c0270(L, "sfbffff", &name, &speed, &flag, &v.x, &v.y, &v.z, &yaw)) {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkTarget_b0164* target;
        {
            u64 key;
            CStrId id(name, true);
            u32 k = g_unk_71727bebb8;
            u64 h = reinterpret_cast<UnkStrIdHash_b0164*>(id.data)->hash;
            key = h;
            flags = k;
            target = reinterpret_cast<UnkTarget_b0164*>(fn_7100debbc8(manager, &key, &flags));
        }
        if (!target)
            return 1;
        target->vtable->vf_0xd0(target, &v, true);
        {
            f32 turned = yaw * 1.57f;
            UnkLuaVec3_b0164 rot;
            rot.y = turned;
            target->vtable->vf_0xd8(target, &rot, true);
        }
        if (speed > 0.0f)
            fn_7100d7babc(reinterpret_cast<UnkWeakTarget*>(target), true, speed);
        if (flag) {
            CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
            if (!camera)
                return 0;
            fn_71010e46cc(camera, flag);
        }
        return 0;
    }
    return 0;
}
}  // namespace lua_bind
