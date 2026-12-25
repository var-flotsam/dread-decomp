// CSmartObjectComponent unit: whether `target`, on the owner's collision container, is one this object
// reacts to: the id table's entry at +0x20f0, or one listed as "smartobject_fake".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

struct UnkSmartObjectTarget_la04514;

// The collected records, freed when the list goes out of scope.
struct UnkRecordList_la04514 : base::global::CRntVector<UnkStruct_71008651c8_Entry*> {
    explicit UnkRecordList_la04514(u32 flags) : CRntVector(flags) {}
    ~UnkRecordList_la04514() { Free(); }
};

// A record the container collects: the object it stands for at +0x28.
struct UnkSmartObjectCollider_la04514 {
    u8 pad_0x0[0x28];
    UnkSmartObjectTarget_la04514* object;
};

struct UnkSmartObjectTarget_la04514 {
    u8 pad_0x0[0x10];
    UnkStruct_71008651c8* container;  // 0x10
    u8 pad_0x18[0x8];
    CStrId id;  // 0x20
};

struct UnkSmartObjectOwner_la04514 {
    u8 pad_0x0[0x2a0];
    UnkStruct_71008651c8* collision;  // 0x2a0
};

struct UnkSmartObject_la04514 {
    u8 pad_0x0[0x30];
    UnkSmartObjectOwner_la04514* owner;  // 0x30
};

struct UnkSmartObjectPlayer_la04514 {
    u8 pad_0x0[0x210];
    void* field_0x210;
};

// Whether the container lists `target` among its records of the kind; `found` receives them.
static inline u32 IsListed(UnkSmartObject_la04514* self, const UnkSmartObjectTarget_la04514* target, const CStrId& kind,
                           UnkRecordList_la04514& found) {
    CCollisionComponent_CollectRecordsBySecondaryId(self->owner->collision, reinterpret_cast<void* const*>(&kind),
                                                    &found);
    for (UnkStruct_71008651c8_Entry* record : found) {
        if (reinterpret_cast<UnkSmartObjectCollider_la04514*>(record)->object == target)
            return true;
    }
    return false;
}

static inline void* PlayerObject_la04514() {
    UnkSmartObjectPlayer_la04514* player =
        reinterpret_cast<UnkSmartObjectPlayer_la04514*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return nullptr;
    return player->field_0x210;
}

bool fn_7100a04514(UnkSmartObject_la04514* self, UnkSmartObjectTarget_la04514* target) {
    if (target && target->container == self->owner->collision) {
        const CStrId& table_id = GameManagerIdTable().field_0x20f0;
        if (target->id.data == table_id.data)
            return true;
        if (PlayerObject_la04514()) {
            u32 listed;
            {
                UnkRecordList_la04514 found(0xf);
                static CStrId s_fake("smartobject_fake", true);
                listed = IsListed(self, target, s_fake, found);
            }
            if (listed)
                return true;
        }
    }
    return false;
}
