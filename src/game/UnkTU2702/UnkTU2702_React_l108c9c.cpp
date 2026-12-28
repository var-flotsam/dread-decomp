// Unit 2702 (CAIComponent): the AI reacts to another actor: picks the name of the reaction from where that actor
// is, sends the owner's animation the action of that name (with the data block's suffix), and turns and pushes the
// owner's movement. Says whether an action was sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::timeline::AllLayers;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

const base::reflection::CClass* fn_7100d10b68();  // CCharClassIgnorePushTrack::refl_GetClass

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a062d8;

struct UnkReactAI_l108c9c;
CStrId fn_7101109858(UnkReactAI_l108c9c* self, const CVector2D* offset);

// An action's name as it is put together.
struct UnkActionName_l108c9c : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkActionName_l108c9c(const CRntString& text) { CRntString_Assign(Str(), &text); }
    void Append(const CRntString& text) { CRntString_Append(Str(), &text); }
    u64 Key() const { return Str()->key; }
};

// The hash of the main track's name.
static const u64 kMainTrack_l108c9c = 0xf4061ff25a2163d6;

// The id table with the one more slot this function reads.
struct UnkReactIds_l108c9c {
    u8 pad_0x0[0xc78];
    CStrId field_0xc78;
};

struct UnkReactOwner_l108c9c;

struct UnkReactData_l108c9c {
    void** vtable;
    u8 pad_0x8[0x489 - 0x8];
    bool keepsFacing;  // 0x489
    u8 pad_0x48a[0x4e4 - 0x48a];
    bool remembersPlace;  // 0x4e4

    // The suffix of the reaction's action; may clear `towards`.
    const CStrId* Suffix(UnkReactOwner_l108c9c* owner, UnkReactOwner_l108c9c* other, bool* towards) {
        return reinterpret_cast<const CStrId* (*)(UnkReactData_l108c9c*, UnkReactOwner_l108c9c*, UnkReactOwner_l108c9c*, bool*)>(
            vtable[0x80 / 8])(this, owner, other, towards);
    }
    bool HoldsStill(UnkReactOwner_l108c9c* owner) {
        return reinterpret_cast<bool (*)(UnkReactData_l108c9c*, UnkReactOwner_l108c9c*)>(vtable[0x88 / 8])(this, owner);
    }
};
static_assert(__builtin_offsetof(UnkReactData_l108c9c, remembersPlace) == 0x4e4, "layout");

struct UnkReactMovement_l108c9c;

struct UnkReactOwner_l108c9c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkReactMovement_l108c9c* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x3c0 - 0x228];
    bool angleChanged;  // 0x3c0

    void SetAngle(const Vector3& angle) {
        xform.SetAngle(angle);
        angleChanged = true;
    }
};
static_assert(__builtin_offsetof(UnkReactOwner_l108c9c, angleChanged) == 0x3c0, "layout");

struct UnkReactAI_l108c9c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkReactOwner_l108c9c* owner;  // 0x30
    u8 pad_0x38[0x13d8 - 0x38];
    f32 distance;  // 0x13d8
    u8 pad_0x13dc[0x15d0 - 0x13dc];
    bool ignores;  // 0x15d0
    u8 pad_0x15d1[0x1610 - 0x15d1];
    UnkReactData_l108c9c* data;  // 0x1610
    u8 pad_0x1618[0x1469c - 0x1618];
    Vector3 place;  // 0x1469c

    void OnReact(UnkReactOwner_l108c9c* other) {
        reinterpret_cast<void (*)(UnkReactAI_l108c9c*, UnkReactOwner_l108c9c*)>(vtable[0x3a8 / 8])(this, other);
    }
};
static_assert(__builtin_offsetof(UnkReactAI_l108c9c, data) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkReactAI_l108c9c, place) == 0x1469c, "layout");

struct UnkReactMovement_l108c9c {
    void** vtable;
    u8 pad_0x8[0x6f8 - 0x8];
    u32 field_0x6f8;

    const base::reflection::CClass* GetClass() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkReactMovement_l108c9c*)>(vtable[0])(this);
    }
    void Push(UnkReactOwner_l108c9c* other, bool turned, bool towards, bool turning) {
        reinterpret_cast<void (*)(UnkReactMovement_l108c9c*, UnkReactOwner_l108c9c*, bool, bool, bool)>(vtable[0x358 / 8])(
            this, other, turned, towards, turning);
    }
    Vector3 GetAngle() {
        return reinterpret_cast<Vector3 (*)(UnkReactMovement_l108c9c*)>(vtable[0x360 / 8])(this);
    }
};

template <class T>
inline const T* AddressOf_l108c9c(const T& value) {
    return &value;
}

// The id's text, counting the read.
inline const CRntString& UseText_l108c9c(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// The same, going through the entry.
inline const CRntString& UseEntry_l108c9c(const CStrId& id) {
    base::global::StringPoolEntry* entry = id.data;
    ++entry->reads;
    return entry->String();
}

// The difference of two positions, in the four words an actor's position has.
struct UnkActorOffset_l108c9c {
    f32 x, y, z, w;
    UnkActorOffset_l108c9c(const UnkActorPosition& to, const Vector3& from)
        : x(to.x - from.x), y(to.y - from.y), z(to.z - from.z) {}
};

// A 3D vector seen in the plane.
struct UnkFlatVec_l108c9c : CVector2D {
    explicit UnkFlatVec_l108c9c(const UnkActorOffset_l108c9c& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

inline f32 Sign_l108c9c(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}


inline const CStrId& TableSuffix_l108c9c() {
    return reinterpret_cast<const UnkReactIds_l108c9c&>(GameManagerIdTable()).field_0xc78;
}

// The component as the unit's header names it.
bool fn_7101108c9c(UnkReactAI_l108c9c* self, UnkDaivoArg_b46a1* arg) {
    UnkReactOwner_l108c9c* other = reinterpret_cast<UnkReactOwner_l108c9c*>(arg);
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || fn_710117b348(animation, fn_7100d10b68()) || self->ignores)
        return false;
    self->OnReact(other);

    bool towards = true;
    u32 sent = 0;
    {
        CStrId name = fn_7101109858(
            self, AddressOf_l108c9c(UnkFlatVec_l108c9c(UnkActorOffset_l108c9c(
                      fn_7100d7b7a8(reinterpret_cast<UnkActor*>(other)), self->owner->xform.GetTranslation()))));
        const CStrId* suffix = self->data->Suffix(self->owner, other, &towards);
        bool turned = false;
        if (fn_710117b348(animation, fn_7100cf3508())) {
            UnkActionName_l108c9c full(UseEntry_l108c9c(name));
            full.Append(UseText_l108c9c(TableSuffix_l108c9c()));
            full.Append(UseText_l108c9c(*suffix));
            if (UnkSendAction(animation, full.Key(), kMainTrack_l108c9c, 2, AllLayers().bits)) {
                sent = 1;
                turned = false;
            } else {
                UnkActionName_l108c9c plain(UseText_l108c9c(TableSuffix_l108c9c()));
                plain.Append(UseText_l108c9c(*suffix));
                bool played = UnkSendAction(animation, plain.Key(), kMainTrack_l108c9c, 0xa, AllLayers().bits);
                sent = played;
                turned = played;
            }
        } else {
            if (self->distance != -1.0f && self->distance < 2.2f) {
                UnkActionName_l108c9c full(UseEntry_l108c9c(name));
                full.Append(UseText_l108c9c(*suffix));
                full.Append(UseEntry_l108c9c(g_unk_7172a062d8));
                if (UnkSendAction(animation, full.Key(), kMainTrack_l108c9c, 2, AllLayers().bits)) {
                    sent = 1;
                } else {
                    UnkActionName_l108c9c plain(UseText_l108c9c(*suffix));
                    plain.Append(UseEntry_l108c9c(g_unk_7172a062d8));
                    bool played = UnkSendAction(animation, plain.Key(), kMainTrack_l108c9c, 0xa, AllLayers().bits);
                    sent = played;
                    turned = played;
                }
            }
            if (!sent) {
                UnkActionName_l108c9c full(UseEntry_l108c9c(name));
                full.Append(UseText_l108c9c(*suffix));
                if (UnkSendAction(animation, full.Key(), kMainTrack_l108c9c, 2, AllLayers().bits)) {
                    sent = 1;
                    turned = false;
                } else if (UnkSendAction(animation, suffix->data->Key(), kMainTrack_l108c9c, 0xa, AllLayers().bits)) {
                    sent = 1;
                    turned = true;
                }
            }
        }

        if (self->data) {
            if (self->data->HoldsStill(self->owner))
                turned = false;
            if (self->data->keepsFacing)
                towards = false;
        }

        if (sent) {
            if (UnkReactMovement_l108c9c* movement = self->owner->movement) {
                fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                              AddressOf_l108c9c(UnkMovementVec_71010d08d4{0.0f, 0.0f, 0.0f}), true);
                if (fn_710009d50c(movement->GetClass(), fn_71010c74e0())) {
                    UnkAnimationComponent* turner = self->owner->animation;
                    bool turning = turner && fn_710117b348(turner, fn_7100d2b3a8());
                    movement->Push(other, turned, towards, turning);
                    if (turned && fn_71010cc3a4(movement) != 1 &&
                        !fn_710009d50c(movement->GetClass(), fn_71009b57c4())) {
                        // Face the actor, or away from it.
                        Vector3 angle = movement->GetAngle();
                        UnkReactOwner_l108c9c* owner = self->owner;
                        const bool face = towards;
                        f32 side = other->xform.GetTranslation().x - owner->xform.GetTranslation().x;
                        if (!face)
                            side = -side;
                        angle.y = __builtin_fabsf(angle.y) * Sign_l108c9c(side);
                        owner->SetAngle(angle);
                    }
                    movement->field_0x6f8 = 1;
                }
            }
        }
    }
    if (sent == 0)
        return false;
    const UnkReactData_l108c9c* data = self->data;
    if (!other || !data)
        return true;
    if (data->remembersPlace)
        self->place = other->xform.GetTranslation();
    return true;
}
