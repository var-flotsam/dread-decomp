// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py unit 694): picks a jump animation. When a spin
// jump is not allowed and the animation's name has "_spinjump" in it, the "_jump" one is used instead if the
// actor's animations have it; otherwise the base's choice (fn_710110fbc8). Names and layouts are placeholders.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// A string on 0x80 bytes of inline storage.
struct UnkString80_l471920 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkString80_l471920(const char* str) : UnkBufferString(str) {}
    // The first `length` characters of `str`.
    UnkString80_l471920(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    explicit UnkString80_l471920(const CRntString& str) { CRntString_Assign(Str(), &str); }
};

// A copy of `text` with every `from` replaced by `to`.
UnkString80_l471920 fn_7100471920(const CRntString* text, const char* from, const char* to);

struct UnkRobotSoldierTuning_ovb0002 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;  // the timer's limit
    u8 pad_0x30[0x20];
    f32 field_0x50;  // a chance, 0 to 1
};

struct UnkJumpActor_l4716e0 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animations;  // 0x220
};

struct UnkJumpInfo_l4716e0 {
    u8 pad_0x0[0x2];
    s16 field_0x2;
    u8 pad_0x4[0x4];
    f32 field_0x8;
    u8 pad_0xc[0x12];
    s16 field_0x1e;
    u8 pad_0x20[0x4];
    f32 field_0x24;
};

struct UnkRobotSoldierAI_l4716e0 {
    u8 pad_0x0[0x30];
    UnkJumpActor_l4716e0* actor;  // 0x30
    u8 pad_0x38[0x11e6];
    bool field_0x121e;
    u8 pad_0x121f[0x138fd];
    f32 timer;  // 0x14b1c
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l4716e0, timer) == 0x14b1c, "layout");

void fn_710110fbc8(UnkRobotSoldierAI_l4716e0* self, UnkJumpInfo_l4716e0* info, CStrId* anim);

// Whether one height is more than 50 above another.
static inline bool IsWellAbove(f32 height, f32 other) {
    return height - 50.0f > other;
}

void fn_71004716e0(UnkRobotSoldierAI_l4716e0* self, UnkJumpInfo_l4716e0* info, CStrId* anim) {
    bool replaced = false;
    if (info->field_0x2 != -1 && info->field_0x1e != -1 &&
        (!self->field_0x121e ||
         (!(self->timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.field_0x2c) && IsWellAbove(info->field_0x8, info->field_0x24)))) {
        ++anim->data->reads;
        const CRntString& name = anim->data->String();
        if (CRntString_Find(&name, "_spinjump", 0) >= 0) {
            CStrId jump(*fn_7100471920(&name, "_spinjump", "_jump").Str(), true);
            UnkStruct_7101176ea8* animations = self->actor->animations;
            if (animations && fn_7101176e78(animations, reinterpret_cast<void*>(jump.data->Key()), nullptr)) {
                *anim = jump;
                replaced = true;
            }
        }
    }
    if (!replaced)
        fn_710110fbc8(self, info, anim);
}
