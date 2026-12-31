// CMorphBallMovement's unit: what happens when the ball's step hits a surface. Tells an E.M.M.I. that was touched,
// damages or breaks what the ball runs into in some modes, and otherwise lets the hit take its course. Returns
// whether the surface stops the ball.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CBreakableTileGroup.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU811.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkArg_l0dcab0;
struct UnkBreakableTile;
struct UnkCharacterMovementSlots_b45a2;
struct UnkCharacterMovement_ovb0021;
struct UnkMorphBallHit_d5b4;
struct UnkMorphBallHit_d75c;
struct UnkMorphBall_d5b4;
struct UnkMorphBall_d75c;
struct UnkMovementLinkTarget_b45a2;

// The thing hit: `component` is its collision component or tile group.
struct UnkHitThing_l94cad8;
struct UnkHitThingVtbl_l94cad8 {
    void* slots_0x0[0x58 / 8];
    u32 (*vf_0x58)(UnkHitThing_l94cad8* self);
};
struct UnkHitThing_l94cad8 {
    UnkHitThingVtbl_l94cad8* vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* component;  // 0x10

    u32 vf_0x58() { return vtable->vf_0x58(this); }
};

struct UnkHitObject_l94cad8;
struct UnkHitObjectVtbl_l94cad8 {
    void* slots_0x0[0x10 / 8];
    void (*vf_0x10)(UnkHitObject_l94cad8* self);
};
struct UnkHitObject_l94cad8 {
    UnkHitObjectVtbl_l94cad8* vtable;
    s32 count;                   // 0x8
    UnkHitThing_l94cad8* thing;  // 0x10

    void Release() {
        if (--count == 0)
            vtable->vf_0x10(this);
    }
};

// A reference to a counted object, assigned out of line.
struct UnkHitRef_l94cad8 {
    UnkHitObject_l94cad8* ptr;

    UnkHitRef_l94cad8() : ptr(nullptr) {}
    ~UnkHitRef_l94cad8() {
        if (ptr)
            ptr->Release();
    }
    UnkHitRef_l94cad8& operator=(const UnkHitRef_l94cad8& other) asm("fn_71002a5d1c");

    UnkHitThing_l94cad8* Get() const { return ptr ? ptr->thing : nullptr; }
};

struct UnkHitFlags_l94cad8 {
    u8 bits;
    u8 pad_0x1[3];
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two normals and flags.
struct UnkHit_l94cad8 {
    UnkHitRef_l94cad8 object;
    UnkHitRef_l94cad8 field_0x8;
    s32 id;              // 0x10
    Vector3 point;       // 0x14
    Vector3 normal;      // 0x20
    Vector3 field_0x2c;  // the surface's own normal
    u32 field_0x38;
    UnkHitFlags_l94cad8 flags;  // 0x3c
    u32 field_0x40;

    UnkHit_l94cad8()
        : id(-1),
          point(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f),
          field_0x2c(0.0f, 0.0f, 0.0f),
          field_0x38(0),
          flags(),
          field_0x40(0) {}

    UnkHit_l94cad8& operator=(const UnkHit_l94cad8& o) {
        if (&o == this)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        normal = o.normal;
        field_0x2c = o.field_0x2c;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l94cad8) == 0x48, "layout");

// The last argument: what the step is building up.
struct UnkMoveState_l94cad8 {
    u8 pad_0x0[0x2c];
    Vector3 field_0x2c;
    u8 pad_0x38[0x960 - 0x38];
    UnkHit_l94cad8 field_0x960;
};
static_assert(__builtin_offsetof(UnkMoveState_l94cad8, field_0x960) == 0x960, "layout");

// The damage request.
struct UnkDamageRequest_l94cad8 {
    u8 pad_0x0[0x60];
    void* field_0x60;
    s32 field_0x68;
    Vector3 position;  // 0x6c
    Vector3 field_0x78;
    Vector3 direction;  // 0x84
    f32 field_0x90;
    u32 field_0x94;
    u8 pad_0x98[0x18];
    u32 field_0xb0;
    u8 pad_0xb4[0x14];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];

    UnkDamageRequest_l94cad8() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l94cad8() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }

    void SetAmount(f32 value) { fn_71008c1538(reinterpret_cast<UnkRequest*>(this), value); }

    void SetPlace(s32 id, Vector3 at, Vector3 other, Vector3 own, f32 blend, u32 word) {
        field_0x68 = id;
        position = at;
        field_0x78 = other;
        direction = own;
        field_0x90 = blend;
        field_0x94 = word;
    }
};
static_assert(sizeof(UnkDamageRequest_l94cad8) == 0x100, "layout");

struct UnkDamageReceiver_l94cad8;
struct UnkDamageReceiverVtbl_l94cad8 {
    void* slots_0x0[0x188 / 8];
    u32 (*vf_0x188)(UnkDamageReceiver_l94cad8* self, UnkDamageRequest_l94cad8* request);
};
struct UnkDamageReceiver_l94cad8 {
    UnkDamageReceiverVtbl_l94cad8* vtable;

    u32 Take(UnkDamageRequest_l94cad8* request) { return vtable->vf_0x188(this, request); }
};

struct UnkActor_l94cad8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkDamageReceiver_l94cad8* receiver;  // 0x1b8
    u8 pad_0x1c0[0x240 - 0x1c0];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x2e0 - 0x248];
    UnkAbilitySet* abilities;  // 0x2e0

    Vector3 Position() const { return Vector3(x, y, z); }
};

struct UnkCollision_l94cad8 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor_l94cad8* owner;  // 0x30
};

// What a movement does with a surface.
struct UnkSurface_l94cad8 {
    bool solid : 1;
    bool ignored : 1;
    u8 pad_0x1[3];

    UnkSurface_l94cad8(const UnkSurface_l94cad8& other);
};

struct UnkMorphMovement_l94cad8;
struct UnkMorphMovementVtbl_l94cad8 {
    void* slots_0x0[0x3d8 / 8];
    UnkSurface_l94cad8 (*vf_0x3d8)(UnkMorphMovement_l94cad8* self, UnkHit_l94cad8* hit);
    void* slots_0x3e0[(0x3f0 - 0x3e0) / 8];
    void (*vf_0x3f0)(UnkMorphMovement_l94cad8* self);
};

struct UnkMorphMovement_l94cad8 {
    UnkMorphMovementVtbl_l94cad8* vtable;
    u8 pad_0x8[0x28];
    UnkActor_l94cad8* owner;  // 0x30
    u8 pad_0x38[0x118 - 0x38];
    f32 field_0x118;
    u8 pad_0x11c[0x1d8 - 0x11c];
    Vector3 field_0x1d8;
    u8 pad_0x1e4[0x3c8 - 0x1e4];
    u32 field_0x3c8;  // the mask of its tree queries
    u8 pad_0x3cc[4];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x2288 - 0x3d4];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x2518 - 0x228c];
    bool field_0x2518;
    f32 field_0x251c;
    u8 pad_0x2520[0x2538 - 0x2520];
    bool field_0x2538;
    u8 pad_0x2539[0x25f4 - 0x2539];
    Vector3 field_0x25f4;

    bool IsMode2Or4Or5() const { return mode == 2 || mode == 4 || mode == 5; }
};
static_assert(__builtin_offsetof(UnkMorphMovement_l94cad8, field_0x25f4) == 0x25f4, "layout");

u32 fn_71010da6c0(UnkMorphMovement_l94cad8* self, UnkHit_l94cad8* hit, void* hits, void* b, void* step, void* start,
                  UnkMoveState_l94cad8* state);
struct UnkSlideMovement_l94d310;
struct UnkSlideContact_l94d310;
struct UnkSlideHits_l94d310;
struct UnkSlideFrom_l94d310;
struct UnkSlidePath_l94d310;
struct UnkSlideState_l94d310;
u32 fn_710094d310(UnkSlideMovement_l94d310* self, UnkSlideContact_l94d310* contact, UnkSlideHits_l94d310* hits, void* b,
                  UnkSlideFrom_l94d310* from, UnkSlidePath_l94d310* path, UnkSlideState_l94d310* state);
bool fn_71009790e8(UnkCharacterMovementSlots_b45a2* self, UnkMovementLinkTarget_b45a2** link);
u32 fn_71010dcab0(void*, UnkArg_l0dcab0* arg);  // 0 or 1; the callers test bit 0
bool fn_710094d5b4(UnkMorphBall_d5b4* self, UnkMorphBallHit_d5b4* hit);
bool fn_710094d75c(UnkMorphBall_d75c* self, const UnkMorphBallHit_d75c* hit);
void fn_7100979144(UnkCharacterMovement_ovb0021* self, UnkWeakTarget* target, f32 time);
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
char* fn_7100301f50(char* p0, char* p1, char* p2, u32 p3);

template <const CClass* (*Getter)()>
static inline bool IsKindOf(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), Getter());
}

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// Whether something is within 50 units of the ball on the side the surface faces.
static inline bool IsBlockedAhead(UnkMorphMovement_l94cad8* self, const UnkHit_l94cad8* hit) {
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    UnkTree* tree = scenario ? static_cast<UnkTree*>(scenario->field_0x820) : nullptr;
    CVector2D from;
    const Vector3 from_position = self->owner->Position();
    fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&from_position));
    CVector2D to;
    const Vector3 to_position = self->owner->Position();
    fn_710007b430(&to, reinterpret_cast<const CVector3D*>(&to_position));
    const f32 side = Sign(hit->field_0x2c.x);
    const CVector2D ahead = {side * 50.0f, side * 0.0f};
    const CVector2D end = {to.x + ahead.x, to.y + ahead.y};
    const UnkHitSegment2D segment(from, end);
    return fn_7100d5c518(tree, self->field_0x3c8, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
}

// Whether the ball goes on with what it hit.
static inline bool Accepts(UnkMorphMovement_l94cad8* self, UnkHit_l94cad8* hit) {
    if (!hit->object.Get())
        return false;
    if (!(hit->object.Get()->vf_0x58() & self->field_0x3d0))
        return true;
    if (self->field_0x251c > 0.0f) {
        fn_710094d5b4(reinterpret_cast<UnkMorphBall_d5b4*>(self), reinterpret_cast<UnkMorphBallHit_d5b4*>(hit));
        self->field_0x2518 = true;
        return true;
    }
    const bool done = fn_710094d75c(reinterpret_cast<UnkMorphBall_d75c*>(self),
                                    reinterpret_cast<const UnkMorphBallHit_d75c*>(hit));
    self->field_0x2518 = self->field_0x2518 || done;
    return done;
}

// The movement keeps a reference to what stopped it for a moment.
static inline void KeepReference(UnkMorphMovement_l94cad8* self, const UnkHit_l94cad8* hit) {
    if (UnkHitThing_l94cad8* thing = hit->object.Get())
        fn_7100979144(reinterpret_cast<UnkCharacterMovement_ovb0021*>(self), reinterpret_cast<UnkWeakTarget*>(thing),
                      0.05f);
}

bool fn_710094cad8(UnkMorphMovement_l94cad8* self, UnkHit_l94cad8* hit, void* hits, void* b, void* step, void* start,
                   UnkMoveState_l94cad8* state) {
    if (hit->object.Get()) {
        ReflectedObject* component = hit->object.Get()->component;
        if (IsKindOf<fn_710085fc44>(component)) {
            UnkActor_l94cad8* actor = static_cast<UnkCollision_l94cad8*>(component)->owner;
            if (actor) {
                ReflectedObject* ai = actor->ai;
                if (IsKindOf<fn_710053b934>(ai)) {
                    if ((IsNearZero(self->field_0x118) && self->field_0x1d8.y < 0.0f) || IsBlockedAhead(self, hit))
                        fn_7100552f10(reinterpret_cast<UnkEmmyAIStagger_b57a3*>(ai));
                }
            }
        }
    }

    if (!fn_71010da6c0(self, hit, hits, b, step, start, state))
        return false;
    if (fn_71009790e8(reinterpret_cast<UnkCharacterMovementSlots_b45a2*>(self),
                      reinterpret_cast<UnkMovementLinkTarget_b45a2**>(hit)))
        return false;
    const UnkSurface_l94cad8 surface = self->vtable->vf_0x3d8(self, hit);
    if (surface.ignored || reinterpret_cast<bool (*)(void*, UnkArg_l0dcab0*)>(fn_71010dcab0)(self, reinterpret_cast<UnkArg_l0dcab0*>(hit)))
        return false;

    if (self->mode == 3) {
        const bool has_bit_9 = hit->object.Get() && (hit->object.Get()->vf_0x58() & 0x200);
        ReflectedObject* component = hit->object.Get()->component;
        if (has_bit_9) {
            if (IsKindOf<fn_710085fc44>(component)) {
                UnkDamageReceiver_l94cad8* receiver = static_cast<UnkCollision_l94cad8*>(component)->owner->receiver;
                if (receiver) {
                    UnkDamageRequest_l94cad8 request;
                    request.SetPlace(-1, hit->point, -hit->normal, Vector3(0.0f, 0.0f, 0.0f), 0.0f, 0x28);
                    request.field_0xb0 = 0;
                    request.field_0xc8 = 4;
                    request.SetAmount(g_tunable_player_life_component.fMorphImplulseDefaultDamage);
                    request.field_0x60 = hit->object.Get();
                    if (receiver->Take(&request) == 1) {
                        state->field_0x960 = UnkHit_l94cad8();
                        return true;
                    }
                }
            }
        } else if (IsKindOf<fn_7100ca0484>(component)) {
            Vector3 towards;
            if (!(hit->flags.bits & 0x20))
                towards = hit->point - self->owner->Position();
            else
                towards = hit->normal;
            UnkQueryObj* tile = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(component, &hit->point, &towards, true));
            if (tile && fn_7100c9e960(tile) == 7 && hit->normal.y <= 1.1920929e-7f) {
                fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), 0, 0, false, false);
                return true;
            }
        }
        if (!Accepts(self, hit)) {
            KeepReference(self, hit);
            return false;
        }
    }
    if (self->IsMode2Or4Or5() && !Accepts(self, hit)) {
        KeepReference(self, hit);
        return false;
    }

    self->field_0x25f4 = state->field_0x2c;
    fn_710094d310(reinterpret_cast<UnkSlideMovement_l94d310*>(self), reinterpret_cast<UnkSlideContact_l94d310*>(hit),
                  static_cast<UnkSlideHits_l94d310*>(hits), b, static_cast<UnkSlideFrom_l94d310*>(step),
                  static_cast<UnkSlidePath_l94d310*>(start), reinterpret_cast<UnkSlideState_l94d310*>(state));

    ReflectedObject* group = hit->object.ptr->thing->component;
    if (IsKindOf<fn_7100ca0484>(group)) {
        UnkQueryObj* tile = fn_7100ca2048(group, &hit->point, 1);
        if (tile && fn_7100c9e960(tile) == 7 && hit->field_0x2c.y >= -1.1920929e-7f &&
            hit->normal.y <= 1.1920929e-7f) {
            const s32 ability_state =
                reinterpret_cast<CAbility*>(fn_71003012f8(self->owner->abilities, fn_710033b6a4()))->State();
            const bool state_is_6 = ability_state == 6;
            fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), state_is_6, 0, false, false);
            fn_7100301f50(reinterpret_cast<char*>(self->owner->abilities), reinterpret_cast<char*>(tile),
                          reinterpret_cast<char*>(group), state_is_6);
            if (!self->IsMode2Or4Or5() && ability_state != 6) {
                self->vtable->vf_0x3f0(self);
                state->field_0x2c = self->field_0x1d8;
                return true;
            }
        }
    }
    if (self->mode == 1)
        self->field_0x2538 = false;
    return true;
}
