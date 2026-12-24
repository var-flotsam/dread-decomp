// CQuetzoaAIComponent's unit: chooses the point of the path to attack the target from and keeps it at +0x14af4:
// one at attack range on the near side of the target, the point kept before, one on the far side, or the nearest to
// where the owner is. Clears it when none will do. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CRntVector.h"
#include "game/CQuetzoaAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEnergyWaveAttack_ovb0102.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

struct UnkQuetzoaAIComponent;
bool fn_710064b228(UnkQuetzoaAIComponent* component, const UnkVec3_ovb0102* pos);

template <class R, u32 Offset, class T>
static inline R CallVirtual(T* self) {
    return reinterpret_cast<R (*)(T*)>((*reinterpret_cast<void***>(self))[Offset / 8])(self);
}

struct UnkVector3_l64ac98 {
    f32 x;
    f32 y;
    f32 z;

    UnkVector3_l64ac98(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVector3_l64ac98(const UnkVector3_l64ac98& other) : x(other.x), y(other.y), z(other.z) {}
    UnkVector3_l64ac98& operator=(const UnkVector3_l64ac98& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

inline UnkVector3_l64ac98 operator+(const UnkVector3_l64ac98& a, const UnkVector3_l64ac98& b) {
    return UnkVector3_l64ac98(a.x + b.x, a.y + b.y, a.z + b.z);
}

// Whether the vector is not zero, within a tolerance.
inline bool IsSet_l64ac98(const UnkVector3_l64ac98& v) {
    return v.x - 0.001f > 0.0f || v.x + 0.001f < 0.0f || v.y - 0.001f > 0.0f || v.y + 0.001f < 0.0f ||
           v.z - 0.001f > 0.0f || v.z + 0.001f < 0.0f;
}

inline UnkVector3_l64ac98 PositionOf_l64ac98(const UnkActor* actor) {
    return UnkVector3_l64ac98(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// A point of a path (0x20 bytes, polymorphic).
struct UnkPathNode_l64ac98 {
    virtual void vf_0x0();
    virtual ~UnkPathNode_l64ac98();
    virtual void vf_0x18();
    u8 pad_0x8[0x18];
};
static_assert(sizeof(UnkPathNode_l64ac98) == 0x20, "layout");

// A copy of a path item that frees its points when it goes.
struct UnkPathCopy_l64ac98 {
    void** vtable;
    UnkSub field_0x8;
    u8 field_0x30;
    u8 pad_0x31[3];
    u64_a4 field_0x34;
    u64_a4 field_0x3c;
    u64_a4 field_0x44;

    explicit UnkPathCopy_l64ac98(const UnkItem& other) {
        vtable = g_unk_7101cac938 + 2;
        fn_71003c00b0(&field_0x8, &other.field_0x8);
        field_0x30 = other.field_0x30;
        field_0x34 = 0;
        field_0x3c = 0;
        field_0x44 = 0;
    }
    ~UnkPathCopy_l64ac98() {
        vtable = g_unk_7101cac938 + 2;
        Nodes().Free();
    }

    base::global::CRntVector<UnkPathNode_l64ac98>& Nodes() {
        return *reinterpret_cast<base::global::CRntVector<UnkPathNode_l64ac98>*>(&field_0x8);
    }
};
static_assert(sizeof(UnkPathCopy_l64ac98) == 0x50, "layout");

struct UnkPathOwner_l64ac98 {
    u8 pad_0x0[0x40];
    UnkItem* item;  // 0x40
};

struct UnkPathHandle_l64ac98 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Load();
    u32 field_0x8;  // whether it is loaded
    UnkPathOwner_l64ac98* owner;  // 0x10

    UnkPathOwner_l64ac98* Get() {
        const bool loaded = field_0x8 != 0;
        UnkPathOwner_l64ac98* path = owner;
        if (!loaded)
            Load();
        return path;
    }
};

// The path a handle leads to, loaded when it has to be.
struct UnkPathRef_l64ac98 {
    UnkPathOwner_l64ac98* owner;

    explicit UnkPathRef_l64ac98(UnkPathHandle_l64ac98* handle) : owner(handle ? handle->Get() : nullptr) {}
    bool IsValid() const { return owner != nullptr; }
};

struct UnkAttackPath_l64ac98 {
    UnkPathHandle_l64ac98* path;
    u8 pad_0x8[0x2c];
    UnkVector3_l64ac98 point;  // 0x34: where to attack from
};
static_assert(__builtin_offsetof(UnkAttackPath_l64ac98, point) == 0x34, "layout");

struct UnkQuetzoaAI_l64ac98 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x14ac0 - 0x38];
    UnkAttackPath_l64ac98 attack;  // 0x14ac0

    f32 AttackRange() { return CallVirtual<f32, 0x838>(this); }
    bool CanAttackFrom(const UnkVector3_l64ac98& from) {
        return fn_710064b228(reinterpret_cast<UnkQuetzoaAIComponent*>(this),
                             reinterpret_cast<const UnkVec3_ovb0102*>(&from));
    }
};

// As src/game/CQuetzoaAIComponent/CQuetzoaAIComponent_PathPoint_l64b0b4.cpp declares it.
struct UnkQuetzoaVec_A3_b76 {
    f32 x, y, z;
    u32 unk_0xc;
    UnkQuetzoaVec_A3_b76() = default;
    UnkQuetzoaVec_A3_b76(const UnkQuetzoaVec_A3_b76& o) : x(o.x), y(o.y), z(o.z) {}
    UnkQuetzoaVec_A3_b76& operator=(const UnkQuetzoaVec_A3_b76& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

inline void Assign_l64ac98(UnkVector3_l64ac98& to, const UnkQuetzoaVec_A3_b76& from) {
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}

// The point of the path that is nearest to `point`.
inline UnkQuetzoaVec_A3_b76 NearestOnPath_l64ac98(UnkQuetzoaAI_l64ac98* self, const UnkVector3_l64ac98& point) {
    return fn_710064b0b4(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(self),
                         reinterpret_cast<const UnkQuetzoaPos_A3_b76&>(point));
}

// As src/game/behaviortree/CQuetzoaFollowInPathAction/CQuetzoaFollowInPathAction_Start_l646760.cpp declares it.
struct UnkQuetzoaAI_l646760 {
    u8 pad_0x0[0x14ae8];
    bool following;  // 0x14ae8
};

bool fn_710064ac98(UnkQuetzoaAI_l646760* ai) {
    UnkQuetzoaAI_l64ac98* self = reinterpret_cast<UnkQuetzoaAI_l64ac98*>(ai);
    UnkAttackPath_l64ac98* attack = &self->attack;
    UnkVector3_l64ac98 point(0.0f, 0.0f, 0.0f);
    UnkActor* target = fn_7100d7c990(self->actor);
    const UnkPathRef_l64ac98 path(attack->path);
    bool found = false;
    if (target && path.IsValid()) {
        const bool has_point = IsSet_l64ac98(attack->point);
        const UnkVector3_l64ac98 target_position = PositionOf_l64ac98(target);
        UnkPathCopy_l64ac98 copy(*path.owner->item);
        copy.Nodes()[0].vf_0x18();
        copy.Nodes()[copy.Nodes().count - 1].vf_0x18();

        const f32 distance = self->actor->field_0x44 - target_position.x;
        const f32 side = static_cast<f32>((distance > 0.0f) - (distance < 0.0f));
        point = target_position + UnkVector3_l64ac98(self->AttackRange() * side, 0.0f, 0.0f);
        Assign_l64ac98(point, NearestOnPath_l64ac98(self, point));
        found = self->CanAttackFrom(point);
        if (has_point && self->CanAttackFrom(attack->point)) {
            if (!(found && fabsf(point.x - target_position.x) > fabsf(attack->point.x - target_position.x)))
                point = attack->point;
            found = true;
        } else if (!found) {
            point = target_position + UnkVector3_l64ac98(self->AttackRange() * -side, 0.0f, 0.0f);
            Assign_l64ac98(point, NearestOnPath_l64ac98(self, point));
            found = self->CanAttackFrom(point);
            if (!has_point && !found) {
                point = PositionOf_l64ac98(self->actor);
                Assign_l64ac98(point, NearestOnPath_l64ac98(self, point));
                found = self->CanAttackFrom(point);
            }
        }
    }
    if (found)
        attack->point = point;
    else
        attack->point = UnkVector3_l64ac98(0.0f, 0.0f, 0.0f);
    return found;
}
