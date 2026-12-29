// CPlayerInfo unit (tools/tu_map.py unit 2592): the pending gravity-suit update and the timed entries.
// fn_7100f0d7b0 runs fn_7100f0c248 now, or (while the lazily created manager g_unk_7101d47360 holds
// fn_7100eef674) records it as pending at +0xd4 with an optional position; fn_7100f0e100 refreshes the
// gravity-suit flag at +0x8e when the message's id is ITEM_GRAVITY_SUIT and tells fn_7100f0be58 about a
// change; fn_7100f0c988 counts down the timed entries (map at +0x320, 0x30-byte values) and erases the
// finished empty ones; fn_7100f0dd3c stops the effect behind the handle at +0x260 and frees +0x138;
// fn_7100f0bc50 resets everything.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerInfo.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerMembers.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU39.h"
#include "game/UnkTU50.h"
#include "game/UnkTimedEntry_ovb0071.h"
#include "game/UnkTimedHead_ovb0071.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "types.h"

struct UnkOwner;
struct UnkActorTarget;
struct UnkInventory;
struct UnkPlayer;
struct UnkManager;

using base::math::CVector3D;

struct UnkPendingPos_ovb0071 {
    CVector3D pos;
    bool has;  // 0xc
};

struct UnkHandleTarget_ovb0071 {
    void* target;
    u64 serial;
};

struct UnkHandle {
    UnkHandleTarget_ovb0071* target;
    u64 serial;

    void* Get() const {
        if (target && target->serial == serial && serial != ~0ull)
            return target->target;
        return nullptr;
    }
};

using UnkTimedMap_ovb0071 = base::global::CRntSmallDictionary<base::global::CStrId, UnkTimedEntry_ovb0071>;

struct UnkTileOutlines;

#pragma pack(push, 4)
struct UnkFlagEntry_ovb0071 {
    WeakHandle* handle;
    u32 value;
    bool flag;
    bool field_0xd;
    u8 pad_0xe[2];
};
#pragma pack(pop)

struct UnkPlayerInfo_ovb0071 {
    u8 pad_0x0[0x88];
    u32 field_0x88;
    bool field_0x8c;
    bool field_0x8d;
    bool field_0x8e;
    u8 pad_0x8f;
    u32 count;  // 0x90
    UnkFlagEntry_ovb0071 entries[4];  // 0x94
    u8 pending;  // 0xd4
    u8 pad_0xd5[3];
    UnkPendingPos_ovb0071 pending_pos;  // 0xd8
    f32 pending_time;  // 0xe8
    bool field_0xec;
    bool field_0xed;
    u8 pad_0xee[2];
    u32 field_0xf0;
    bool field_0xf4;
    u8 pad_0xf5[3];
    f32 field_0xf8;
    u8 pad_0xfc[8];
    bool field_0x104;
    u8 pad_0x105[3];
    f32 field_0x108;
    u8 pad_0x10c[0x2c];
    UnkTileOutlines* field_0x138;
    u8 pad_0x140[0xa8];
    void* field_0x1e8;
    u8 pad_0x1f0[0x70];
    UnkHandle field_0x260;
    u8 pad_0x270[0xb0];
    UnkTimedMap_ovb0071 timed;  // 0x320
    u8 timer[0x10];  // 0x348
    u8 pad_0x358[0xa0];
    bool field_0x3f8;
};
static_assert(__builtin_offsetof(UnkPlayerInfo_ovb0071, timer) == 0x348, "layout");

struct UnkPlayerInfoMsg_ovb0071 {
    base::global::CStrId id;
    u32 field_0x8;
    bool field_0xc;
};

UnkTimedEntry_ovb0071* fn_7100f0ca9c(UnkTimedMap_ovb0071* self, UnkTimedEntry_ovb0071* it);
void fn_7100f0d88c(UnkPlayerInfo_ovb0071* self, void* source);
void fn_7100f0be58(UnkPlayerInfo_ovb0071* self, bool flag);

static inline void* Manager_ovb0071() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

static inline const CGameBBPropID& GetQualifiedId_ovb0071(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

bool CPlayerInfo_RefreshHasItemFlagOnMessage(UnkPlayerInfo_ovb0071* self, UnkPlayerInfoMsg_ovb0071 msg) {
    const CGameBBPropID& item = GetQualifiedId_ovb0071(g_unk_717275a458);
    if (msg.id.data == item.id.data) {
        UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
        UnkInventory* inventory = player->field_0x270;
        bool old = self->field_0x8e;
        bool has = fn_71011428bc(inventory, GetQualifiedId_ovb0071(g_unk_717275a458));
        self->field_0x8e = has;
        if (old != has && (self->count || self->pending))
            fn_7100f0be58(self, !has);
    }
    return false;
}

// The callback that hands CPlayerInfo_RefreshHasItemFlagOnMessage a copy of the message.
bool fn_7100f0f4d0(UnkPlayerInfo_ovb0071* self, const UnkPlayerInfoMsg_ovb0071& msg) {
    CPlayerInfo_RefreshHasItemFlagOnMessage(self, msg);
    return false;
}

u32 fn_7100f0d7b0(UnkPlayerInfo_ovb0071* self, void* source, const CVector3D* pos) {
    fn_7100f0d88c(self, source);
    if (self->count == 0) {
        if (fn_7100eef674(Manager_ovb0071())) {
            self->pending = 2;
            self->pending_pos.has = pos != nullptr;
            self->pending_time = fn_7100902abc(source);
            if (self->pending_pos.has) {
                self->pending_pos.pos.x = pos->x;
                self->pending_pos.pos.y = pos->y;
                self->pending_pos.pos.z = pos->z;
            }
        } else {
            fn_7100f0c248(self, pos, fn_7100902abc(source));
        }
    }
    return self->count;
}

void CPlayerInfo_TickTimedEntries(UnkPlayerInfo_ovb0071* self, f32 dt) {
    UnkTimedMap_ovb0071& map = self->timed;
    for (UnkTimedEntry_ovb0071* it = map.values; map.values + map.count != it;) {
        UnkTimedEntry_ovb0071* next = it + 1;
        if (it->head.counter && !fn_7100eef674(Manager_ovb0071())) {
            if (--it->head.counter == 0 && it->properties.count == 0)
                next = fn_7100f0ca9c(&map, it);
        } else {
            it->head.time += dt;
        }
        it = next;
    }
}

void fn_7100f0dd3c(UnkPlayerInfo_ovb0071* self) {
    self->field_0x104 = false;
    if (self->field_0x260.Get() != g_unk_7101d586c0.Get())
        fn_7100072328(self->field_0x260.Get(), 0.2f, 0.0f);
    if (self->field_0x138) {
        fn_7100d633ec(self->field_0x138);
        self->field_0x138 = nullptr;
    }
}

void fn_7100f0bc50(UnkPlayerInfo_ovb0071* self) {
    self->field_0xf4 = false;
    self->field_0xf8 = 0.0f;
    self->field_0x104 = false;
    self->field_0x88 = 0;
    self->field_0x8c = false;
    self->field_0x8d = false;
    for (u64 i = 0; i < self->count; ++i) {
        if (WeakHandle* handle = self->entries[i].handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    self->count = 0;
    self->pending = 0;
    self->pending_time = 0.0f;
    self->pending_pos = UnkPendingPos_ovb0071();
    UnkTimedMap_ovb0071& map = self->timed;
    if (map.keys && map.count) {
        for (u64 i = 0; i < map.count; ++i)
            map.keys[i].Reset();
    }
    if (map.values && map.count) {
        for (u64 i = 0; i < map.count; ++i)
            fn_7100f0e85c(&map.values[i]);
    }
    map.count = 0;
    self->field_0x8e = false;
    if (UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310)))
        fn_7101178e08(static_cast<UnkActorTarget*>(player->field_0x220), 1, 1, 1, -1.0f);
    WeakHandle* entry = g_unk_7101d47310->field_0x29a0;
    if (entry) {
        if (UnkActor* owner = reinterpret_cast<UnkActor*>(entry->target))
            fn_7101178e08(static_cast<UnkActorTarget*>(owner->field_0x220), 1, 1, 1, -1.0f);
    }
    self->field_0xec = true;
    self->field_0xed = false;
    self->field_0xf0 = 0;
    if (self->field_0x1e8) {
        fn_7100840f50(self->field_0x1e8, &self->field_0x1e8);
        self->field_0x1e8 = nullptr;
    }
    self->field_0x1e8 = reinterpret_cast<UnkGameManagerMembers*>(g_unk_7101d47310)->dispatcher;
    fn_7100841270(self->field_0x1e8, &self->field_0x1e8);
    self->field_0x3f8 = false;
}
