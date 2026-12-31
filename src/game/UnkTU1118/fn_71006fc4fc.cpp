// Unit 1118: constructor of a large AI object: runs the base constructor, then builds every member, the
// follow-path request at +0x100 and the path at +0x208 among them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/Vector3.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU2702NavRequest.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

extern char g_unk_7101a6b910[];

struct UnkUnit1124Base_l6fc4fc {
    void* vtable;
    u8 pad_0x8[0xa0];

    explicit UnkUnit1124Base_l6fc4fc(u32 id) { fn_7100703814(reinterpret_cast<UnkUnit1124Object*>(this), id); }
};

// The object's vtable goes in before its members are built.
struct UnkTU1118Head_l6fc4fc : UnkUnit1124Base_l6fc4fc {
    explicit UnkTU1118Head_l6fc4fc(u32 id) : UnkUnit1124Base_l6fc4fc(id) { vtable = g_unk_7101a6b910 + 0x10; }
};

struct UnkOptionalPoint2_l6fc4fc {
    f32 x = 0.0f;
    f32 y = 0.0f;
    bool has = false;
};

struct UnkOptionalPoint_l6fc4fc {
    base::math::Vector3 value{0.0f, 0.0f, 0.0f};
    bool has = false;
};

struct UnkPath_l6fc4fc {
    u8 storage[0x12a88];

    UnkPath_l6fc4fc() { fn_71002acfe4(this); }
};

struct UnkFollowState_l6fc4fc : UnkTU1118Head_l6fc4fc {
    u8 pad_0xa8[4];
    s32 field_0xac = -0x7fffffff;
    u8 pad_0xb0[4];
    s32 field_0xb4 = -0x7fffffff;
    u8 pad_0xb8[4];
    s32 field_0xbc = 0;
    UnkOptionalPoint2_l6fc4fc field_0xc0;
    f32 field_0xcc = 0.0f;
    f32 field_0xd0 = 0.0f;
    f32 field_0xd4 = 0.0f;
    f32 field_0xd8 = 0.0f;
    f32 field_0xdc = 0.0f;
    f32 field_0xe0 = 0.0f;
    f32 field_0xe4 = 0.0f;
    f32 field_0xe8 = 0.0f;
    f32 field_0xec = 0.0f;
    f32 field_0xf0 = 0.0f;
    f32 field_0xf4 = 0.0f;
    f32 field_0xf8 = 0.0f;
    UnkTU2702NavRequest request;         // 0x100
    UnkPath_l6fc4fc path;                // 0x208
    UnkOptionalPoint_l6fc4fc field_0x12c90;
    f32 field_0x12ca0 = 3.4028235e38f;

    explicit UnkFollowState_l6fc4fc(u32 id) : UnkTU1118Head_l6fc4fc(id) {}
};
static_assert(__builtin_offsetof(UnkFollowState_l6fc4fc, request) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fc4fc, field_0x12c90) == 0x12c90, "layout");

void fn_71006fc4fc(UnkTU1118Object* self, u32 id) {
    new (self) UnkFollowState_l6fc4fc(id);
}
