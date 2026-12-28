// Unit 2702 (CAIComponent?): the navigation-mesh side of the owner's target, by the target's kind
// (a path segment, a remembered hit, or the owner's own position). False when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/math/CVector.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkPath442.h"
#include "game/UnkTU361.h"
#include "game/UnkTU362.h"
#include "game/UnkTU376.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// Constructs a hit from a cell, a side and a point.
void fn_71002875d8(UnkNavMeshHit* self, u16 cell, u8 side, const CVector2D* at);

// The point a hit is built at: a copy of a 2D point, or the projection of a 3D one.
struct UnkAITargetPoint : CVector2D {
    explicit UnkAITargetPoint(const CVector2D& v) {
        x = v.x;
        y = v.y;
    }
    explicit UnkAITargetPoint(const CVector3D& v) { fn_710007b430(this, &v); }
};

// A packed cell and side.
struct UnkAITargetCell {
    u16 cell;
    u8 side;

    UnkAITargetCell(const UnkAITargetCell& other) : cell(other.cell), side(other.side) {}
};

// A navigation-mesh hit as this unit builds one, from a cell and a side or from the two packed.
struct UnkAITargetHit {
    u16 cell;
    u8 side;
    CVector2D point;

    UnkAITargetHit(u16 cell_, u8 side_, const CVector2D& at) {
        fn_71002875d8(reinterpret_cast<UnkNavMeshHit*>(this), cell_, side_, &at);
    }
    UnkAITargetHit(UnkAITargetCell from, const CVector2D& at) {
        fn_71002875d8(reinterpret_cast<UnkNavMeshHit*>(this), from.cell, from.side, &at);
    }
    UnkAITargetHit(const u32& cell_side, const CVector2D& at) {
        fn_71002875bc(reinterpret_cast<UnkNavMeshHit*>(this), &cell_side, &at);
    }
    ~UnkAITargetHit() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

// A 4-byte packed cell and side, built and destroyed out of line.
struct UnkAITargetKey {
    u32 value;
    UnkAITargetKey() { fn_71002874bc(this); }
    ~UnkAITargetKey() { fn_71002874dc(this); }
};

// The remembered target record (0x100 bytes).
struct UnkAITargetRecord {
    u8 pad_0x0[0x2];
    s16 field_0x2;
    u8 pad_0x4[0x18];
    u8 side;  // 0x1c
    u8 pad_0x1d;
    u16 cell;  // 0x1e
    CVector2D point;  // 0x20
    u8 pad_0x28[0xd8];

    UnkAITargetRecord() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    ~UnkAITargetRecord() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkAITargetRecord& operator=(const UnkAITargetRecord& other) {
        fn_71002b5c90(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
        return *this;
    }
};
static_assert(sizeof(UnkAITargetRecord) == 0x100, "UnkAITargetRecord layout");

struct UnkAITarget {
    u8 pad_0x0[0x974];
    CVector2D point;  // 0x974
    u8 pad_0x97c[0x8];
    u32 segment;  // 0x984
    u8 pad_0x988[0xee8];
    UnkAITargetRecord record;  // 0x1870
    bool has_record;  // 0x1970
};
static_assert(__builtin_offsetof(UnkAITarget, record) == 0x1870, "UnkAITarget layout");
static_assert(__builtin_offsetof(UnkAITarget, has_record) == 0x1970, "UnkAITarget layout");

struct UnkAITargetComponent {
    u8 pad_0x0[0x68];
    UnkPath442 path;  // 0x68
};

struct UnkAITargetSelf {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

inline UnkAITarget* Target(const UnkAITargetSelf* self) {
    return static_cast<UnkAITarget*>(self->owner->field_0x218);
}

// The cell and side of the path segment the target stands for.
inline const UnkAITargetCell& SegmentCell(const UnkActor* owner, const UnkAITarget* target) {
    UnkAITargetComponent* ai = static_cast<UnkAITargetComponent*>(owner->field_0x240);
    return *reinterpret_cast<const UnkAITargetCell*>(GetPathSegmentEntryOrFallback(&ai->path, target->segment));
}

inline CVector3D Translation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

inline void SetHit(UnkNavMeshHit* to, u16 cell, u8 side, const CVector2D& at) {
    to->side = side;
    to->cell = cell;
    to->point.x = at.x;
    to->point.y = at.y;
}

struct UnkAIComponent_CAIComponent;

bool fn_7101109e8c(UnkAIComponent_CAIComponent* component, UnkNavMeshHit* side) {
    const UnkAITargetSelf* self = reinterpret_cast<const UnkAITargetSelf*>(component);
    side->cell = 0xffff;
    side->side = 0xff;
    side->point.x = 0.0f;
    side->point.y = 0.0f;

    UnkAITarget* target = Target(self);
    if (target && fn_71010cc3a4(target) == 1) {
        UnkAITargetHit hit(SegmentCell(self->owner, target), UnkAITargetPoint(target->point));
        SetHit(side, hit.cell, hit.side, hit.point);
        return true;
    }

    target = Target(self);
    if (target && fn_71010cc3a4(target) == 4) {
        UnkAITargetRecord record;
        if (target->has_record) {
            record = target->record;
            if (target->has_record && record.field_0x2 != -1 && record.cell != 0xffff) {
                UnkAITargetHit hit(record.cell, record.side, UnkAITargetPoint(record.point));
                SetHit(side, hit.cell, hit.side, hit.point);
                return true;
            }
        }
    }

    target = Target(self);
    if (!target || fn_71010cc3a4(target) != 3)
        return false;
    UnkAITargetKey key;
    UnkAITargetHit hit(key.value, UnkAITargetPoint(Translation(self->owner)));
    SetHit(side, hit.cell, hit.side, hit.point);
    return true;
}
