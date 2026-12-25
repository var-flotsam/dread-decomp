// CAreaFXComponent's unit: spawns one of up to 20 numbered effects through the owner's entity manager,
// sets its four-float value and, on the first forced spawn, registers the component's collision entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAreaFXComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CFrozenAsPlatformComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkAreaFXNames {
    u64 pad_0x0[6];
    u64 names[20];  // 0x30
};

struct UnkFXObject;
struct UnkFXManager;

struct UnkFXEntry {
    u8 pad_0x0[0x158];
    UnkFXObject* object;  // 0x158
};

struct UnkFXObjectVt {
    void* pad_0x0[3];
    int (*GetKind)(UnkFXObject*);  // 0x18
    void* pad_0x20[12];
    void (*Apply)(UnkFXObject*);  // 0x80
};

struct UnkFXObject {
    const UnkFXObjectVt* vt;
    u8 pad_0x8[0xa0];
    f32 value[4];  // 0xa8
};

struct UnkFXManagerVt {
    void* pad_0x0[45];
    UnkFXEntry* (*Create)(UnkFXManager*, const void* a, const void* b, const base::global::CStrId* id,
                          const void* table, int c, int d, int e, u64 f, int g, void* h, int i, u64 j, int k,
                          bool l, bool m, bool n);  // 0x168
};

struct UnkFXManager {
    const UnkFXManagerVt* vt;
};

struct UnkFXOwner_l7ff210 {
    u8 pad_0x0[0x2a0];
    UnkFXManager* manager;  // 0x2a0
};

struct UnkAreaFXSpawner {
    u8 pad_0x0[0x30];
    UnkFXOwner_l7ff210* owner;  // 0x30
    u8 pad_0x38[0x38c];
    s32 spawnCount;  // 0x3c4
    bool registered;  // 0x3c8
    u8 pad_0x3c9[7];
    u8 collisionEntry[8];  // 0x3d0
};

void fn_7100801344(UnkAreaFXSpawner* self, const f32* color, bool forced) {
    s32 index = self->spawnCount;
    if (index >= 20)
        return;
    int flags = forced ? 0x10000 : 0x2200;
    UnkFXManager* manager = self->owner->manager;
    self->spawnCount = index + 1;
    const u64* name = &g_unk_7172721508.names[index];
    UnkGameManagerIdTable& table = GameManagerIdTable();
    UnkFXEntry* entry = manager->vt->Create(manager, name, &g_unk_7172721530,
                                            &CStrId::Empty(), &table.field_0x628, flags, 0, 1, 0, -1,
                                            nullptr, -1, 0, -1, false, false, true);
    UnkFXObject* object = entry->object;
    if (object->vt->GetKind(object) != 4)
        object = nullptr;
    object->value[0] = color[0];
    object->value[1] = color[1];
    object->value[2] = color[2];
    object->value[3] = color[3];
    object->vt->Apply(object);
    if (!self->registered && forced) {
        self->registered = true;
        fn_71008656d8(manager, 0x10000, 0x10, self->collisionEntry);
    }
}
