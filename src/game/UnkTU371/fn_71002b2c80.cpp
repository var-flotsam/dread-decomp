// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"

// The record fn_71002b2afc initialises (value 0x8, scale 0xc, inverse scale 0x10, flag 0x14) and its list of 8-byte keys.
struct Unk1_71002b2c80 {
    u8 pad_0x0[0x8];
    f32 field_0x8;            // 0x8
    f32 field_0xc;            // 0xc
    f32 field_0x10;           // 0x10
    bool field_0x14;          // 0x14
    u8 pad_0x15[0x3];
    const void** field_0x18;  // 0x18
    u32 field_0x20;           // 0x20
};

// The cell's 8-byte key at +0x68, which include/game/UnkNavMeshCell.h does not spell out yet.
struct Unk0_71002b2c80 : UnkNavMeshCell {
    const void* field_0x68;  // 0x68
};

void fn_71002b2c80(void* e, u32 a, u8 b, f32* value) {
    u8 side = b;
    Unk1_71002b2c80* self = static_cast<Unk1_71002b2c80*>(e);
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (manager == nullptr) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    UnkNavMesh* mesh = manager->navmesh;
    if (mesh == nullptr)
        return;
    Unk0_71002b2c80* cell = static_cast<Unk0_71002b2c80*>(&fn_710027a328(mesh, a));
    UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
    if (self->field_0x14 && edge->field_0xc + edge->field_0x10 * -0.0f < 0.95f)
        return;
    Unk0_71002b2c80* other = nullptr;
    u16 otherId = edge->field_0x2;
    if (otherId != 0xffff)
        other = static_cast<Unk0_71002b2c80*>(&fn_710027a328(mesh, otherId));
    for (const void** it = self->field_0x18, **end = self->field_0x18 + self->field_0x20; it != end; ++it) {
        if (*it == cell->field_0x68 || (other != nullptr && other->field_0x68 == *it)) {
            if (self->field_0xc >= 1.0f)
                *value = self->field_0xc * *value;
            *value = self->field_0x8 + *value;
            return;
        }
    }
    if (self->field_0xc < 1.0f && self->field_0xc > 0.0f)
        *value = self->field_0x10 * *value;
}
