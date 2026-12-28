// Unit 2563 (CMinimapData?): fills in a door's record from its actor: the position, the one or two icons its
// kind of door shows, and the rectangles they cover on the map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU341.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

// The id of an actor's definition.
struct UnkNameHolder_b0161 {
    CStrId id;
};

struct UnkDoorActor_le3d080 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    UnkVec3 Position() const { return {x, y, z}; }
    const CStrId& Kind() { return fn_7100232fcc(this)->id; }
};

struct UnkDoorBox_le3d080 {
    CVector2D min;
    CVector2D max;
};

struct UnkDoorRecord_le3d080 {
    CVector2D position;            // 0x0
    UnkDoorBox_le3d080 leftBox;    // 0x8
    UnkDoorBox_le3d080 rightBox;   // 0x18
    CStrId leftIcon;               // 0x28
    CStrId rightIcon;              // 0x30

    void SetIcons(const CStrId& left, const CStrId& right) {
        leftIcon = left;
        rightIcon = right;
    }
};

// The kinds of doors, one id each.
extern CStrId g_unk_71727c7198 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71a0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71a8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71d8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71e0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71e8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71f0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c71f8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c7200 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c7208 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c7210 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c7218 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727c7220 __attribute__((visibility("hidden")));

struct UnkActor_le41f80;
struct UnkDoorFields_le41f80;
void fn_7100e3d080(UnkActor_le41f80* owner, UnkDoorFields_le41f80* fields) {
    UnkDoorActor_le3d080* actor = reinterpret_cast<UnkDoorActor_le3d080*>(owner);
    UnkDoorRecord_le3d080* door = reinterpret_cast<UnkDoorRecord_le3d080*>(fields);

    CStrId kind = actor->Kind();
    UnkVec3 position = actor->Position();
    fn_710007b444(&door->position, &position);

    if (kind == g_unk_71727c7208)
        door->leftIcon = g_unk_71727c81b0;
    else if (actor->Kind() == g_unk_71727c7200)
        door->SetIcons(g_unk_71727c8108, g_unk_71727c8110);
    else if (kind == g_unk_71727c7198)
        door->leftIcon = g_unk_71727c81e0;
    else if (kind == g_unk_71727c71b8)
        door->SetIcons(g_unk_71727c8138, g_unk_71727c8140);
    else if (kind == g_unk_71727c71c8)
        door->SetIcons(g_unk_71727c8138, g_unk_71727c8120);
    else if (kind == g_unk_71727c71c0)
        door->SetIcons(g_unk_71727c8118, g_unk_71727c8140);
    else if (kind == g_unk_71727c71a0)
        door->SetIcons(g_unk_71727c8158, g_unk_71727c8160);
    else if (kind == g_unk_71727c71a8)
        door->SetIcons(g_unk_71727c8158, g_unk_71727c8120);
    else if (kind == g_unk_71727c71b0)
        door->SetIcons(g_unk_71727c8118, g_unk_71727c8160);
    else if (kind == g_unk_71727c71d0)
        door->SetIcons(g_unk_71727c8198, g_unk_71727c81a0);
    else if (kind == g_unk_71727c71d8)
        door->SetIcons(g_unk_71727c8198, g_unk_71727c8110);
    else if (kind == g_unk_71727c71e0)
        door->SetIcons(g_unk_71727c8108, g_unk_71727c81a0);
    else if (kind == g_unk_71727c71e8)
        door->SetIcons(g_unk_71727c8178, g_unk_71727c8180);
    else if (kind == g_unk_71727c71f0)
        door->SetIcons(g_unk_71727c8178, g_unk_71727c8120);
    else if (kind == g_unk_71727c71f8)
        door->SetIcons(g_unk_71727c8118, g_unk_71727c8180);
    else if (kind == g_unk_71727c7210)
        door->leftIcon = g_unk_71727c81c0;
    else if (kind == g_unk_71727c7220)
        door->leftIcon = g_unk_71727c81d0;
    else if (kind == g_unk_71727c7218)
        door->leftIcon = g_unk_71727c81a8;

    if (door->rightIcon.data == &g_string_pool->empty) {
        if (door->leftIcon == g_unk_71727c81d0) {
            door->leftBox = {door->position - CVector2D{200.0f, 50.0f}, door->position + CVector2D{200.0f, 50.0f}};
        } else if (door->leftIcon == g_unk_71727c81e0) {
            door->leftBox = {door->position - CVector2D{100.0f, 0.0f}, door->position + CVector2D{100.0f, 300.0f}};
        } else {
            door->leftBox = {door->position - CVector2D{100.0f, 0.0f}, door->position + CVector2D{100.0f, 400.0f}};
        }
    } else {
        if (door->leftIcon == g_unk_71727c8198)
            door->leftBox = {door->position + CVector2D{-400.0f, 0.0f}, door->position + CVector2D{0.0f, 300.0f}};
        else
            door->leftBox = {door->position + CVector2D{-150.0f, 0.0f}, door->position + CVector2D{-50.0f, 300.0f}};
        if (door->rightIcon == g_unk_71727c81a0)
            door->rightBox = {door->position + CVector2D{0.0f, 0.0f}, door->position + CVector2D{400.0f, 300.0f}};
        else
            door->rightBox = {door->position + CVector2D{50.0f, 0.0f}, door->position + CVector2D{150.0f, 300.0f}};
    }
}
