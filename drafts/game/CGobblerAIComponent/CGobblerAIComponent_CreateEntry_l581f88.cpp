// CGobblerAIComponent's unit: creates an entry through the owner's entity manager. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern char g_unk_71726e5130[];

struct UnkGobblerManager;

struct UnkGobblerManagerVt {
    void* pad_0x0[45];
    void* (*Create)(UnkGobblerManager*, const void* a, const void* b, const base::global::CStrId* id,
                    const void* table, int c, int d, int e, u64 f, int g, void* h, int i, u64 j, int k,
                    bool l, bool m, bool n);  // 0x168
};

struct UnkGobblerManager {
    const UnkGobblerManagerVt* vt;
};

struct UnkGobblerOwner {
    u8 pad_0x0[0x2a0];
    UnkGobblerManager* manager;  // 0x2a0
};

struct UnkGobblerAI_l581de0 {
    u8 pad_0x0[0x30];
    UnkGobblerOwner* owner;  // 0x30
};

void fn_7100581f88(UnkGobblerAI_l581de0* self) {
    UnkGobblerManager* manager = self->owner->manager;
    if (!manager)
        return;
    UnkGameManagerIdTable& table = GameManagerIdTable();
    manager->vt->Create(manager, g_unk_71726e5130 + 8, g_unk_71726e5130, &base::global::CStrId::Empty(),
                        &table.field_0x628, 0x180, 0, 1, 0, -1, nullptr, -1, 0, -1, false, false, true);
}
