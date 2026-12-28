// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): carries out the player change asked for:
// fn_7100df3984 swaps the first tracked actor in where the second one is (its pose, facing, movement and the triggers
// it stands in), and fn_7100dec7a0 runs the request (1: swap where the other actor fits, 2: put it back), unless the
// sub-area manager is loading, and gives the player in use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/CMovementComponent.h"
#include "game/CTriggerComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU363.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkRelocateActor;
extern char g_unk_7101a23cd8[];
extern const u8 g_unk_710164bda8[] __attribute__((visibility("hidden")));  // a zero vector
void fn_7100846ca0(UnkHyperBeamGun_b56* self);
char* fn_71008721dc(char* p0);
void fn_710094f818(char* p0);
void fn_7100a5fccc(UnkRelocateActor* actor);
void fn_7100df4610(UnkGameManager* manager);

// Where the player goes: starts at the origin, copied one coordinate at a time.
struct UnkSwapPosition {
    f32 x, y, z;
    UnkSwapPosition() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkSwapPosition(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkSwapPosition& operator=(const UnkSwapPosition& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// An object that counts its references and goes away (vf_0x10) with the last one.
struct UnkSwapCounted {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;

    void Release() {
        if (--ref_count == 0)
            vf_0x10();
    }
};

// A counted reference that lets go of its object when it dies.
struct UnkSwapRef {
    UnkSwapCounted* object;

    UnkSwapRef() : object(nullptr) {}
    ~UnkSwapRef() {
        if (object)
            object->Release();
    }
};

// A collision hit as fn_7100977e50 fills it (0x48 bytes).
struct UnkSwapHit {
    UnkSwapRef object;
    UnkSwapRef field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkSwapHit()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkSwapHit) == 0x48, "layout");

// A probe result, constructed by fn_71002878dc and destroyed by fn_7100287954.
struct UnkSwapProbe {
    s16 cell;
    u8 side;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkSwapProbe() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkSwapProbe() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsValid() const { return cell != -1 && side != 0xff; }
};

// An action's id, passed by reference.
struct UnkSwapActionId {
    u64 hash;
    UnkSwapActionId(u64 h) : hash(h) {}
    UnkSwapActionId(const UnkSwapActionId& other) : hash(other.hash) {}
};

// The request passed to the movement: the reflected params base (vtable g_unk_7101a22cb8) with the action insert
// request, then the part of the state asked for (its vtable).
struct UnkSwapParamsBase {
    void* vtable;
    UnkSwapParamsBase() { vtable = g_unk_7101a22cb8 + 2; }
};
struct UnkSwapSpeed {
    f32 x;
    f32 y;
};
struct UnkSwapParams : UnkSwapParamsBase {
    ActionInsertRequest params;  // 0x8
    u32 mode;                    // 0x38
    UnkSwapSpeed speed;          // 0x3c
    u32 field_0x44;

    UnkSwapParams(void* state_vtable, const ActionBlendTime& time, const AnimTimeRef& start)
        : params(time, start, base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed = UnkSwapSpeed();
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(__builtin_offsetof(UnkSwapParams, mode) == 0x38, "layout");

// The class of the first actor's movement: how fast it walks.
struct UnkSwapSamusClass : ReflectedObject {
    u8 pad_0x8[0xb8];
    f32 field_0xc0;
};

// The first actor's movement component.
struct UnkSwapInMovement;
struct UnkSwapInMovementVtbl {
    void* pad_0x0[0x41];
    void (*vf_0x208)(UnkSwapInMovement* self, const Vector3* dir);
    void* pad_0x210;
    void (*vf_0x218)(UnkSwapInMovement* self, const UnkSwapHit* ground);
    void* pad_0x220[8];
    void (*vf_0x260)(UnkSwapInMovement* self);
    void* pad_0x268[10];
    void (*vf_0x2b8)(UnkSwapInMovement* self);
    void* pad_0x2c0[5];
    void (*vf_0x2e8)(UnkSwapInMovement* self, UnkSwapProbe* first, bool* first_flag, UnkSwapProbe* second,
                     bool* second_flag);
};
struct UnkSwapInMovement {
    UnkSwapInMovementVtbl* vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0xe1];
    bool in_air;  // 0xf9
    u8 pad_0xfa[0xde];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x1c];
    f32 field_0x200;
    u8 pad_0x204[0x1a4];
    bool on_ground;  // 0x3a8
    u8 pad_0x3a9[0x27];
    u32 collision_mask;  // 0x3d0
    u8 pad_0x3d4[0x410];
    bool field_0x7e4;
    u8 pad_0x7e5[0x49bf];
    bool field_0x51a4;
    u8 pad_0x51a5[0x1eb];
    base::math::CVector2D push;  // 0x5390

    void SetInAir(bool value) {
        if (in_air != value) {
            in_air = value;
            vtable->vf_0x260(this);
        }
    }
    void SetOnGround(bool value) {
        if (on_ground != value) {
            on_ground = value;
            vtable->vf_0x2b8(this);
        }
    }
    void SetDirection(const Vector3* direction) { vtable->vf_0x208(this, direction); }
    void Land(const UnkSwapHit* ground) { vtable->vf_0x218(this, ground); }
    void Probe(UnkSwapProbe* first, bool* first_flag, UnkSwapProbe* second, bool* second_flag) {
        vtable->vf_0x2e8(this, first, first_flag, second, second_flag);
    }
    void Push(f32 x) {
        push.x = x;
        push.y = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkSwapInMovement, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkSwapInMovement, collision_mask) == 0x3d0, "layout");
static_assert(__builtin_offsetof(UnkSwapInMovement, field_0x51a4) == 0x51a4, "layout");
static_assert(__builtin_offsetof(UnkSwapInMovement, push) == 0x5390, "layout");

// The second actor's movement component.
struct UnkSwapOutMovement {
    u8 pad_0x0[0x58];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x95];
    bool in_air;  // 0xf9
    u8 pad_0xfa[0xde];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x510];
    bool field_0x6f4;
};
static_assert(__builtin_offsetof(UnkSwapOutMovement, field_0x6f4) == 0x6f4, "layout");

struct UnkSwapAbilities;
struct UnkSwapAbilitiesVtbl {
    void* pad_0x0[0x2f];
    void (*vf_0x178)(UnkSwapAbilities* self);
};
struct UnkSwapAbilities {
    UnkSwapAbilitiesVtbl* vtable;
};

struct UnkSwapTrigger {
    u8 pad_0x0[0x1e8];
    UnkTriggerComponent_la601cc* component;
};

struct UnkSwapActor;
struct UnkSwapActorVtbl {
    void* pad_0x0[0x1a];
    void (*vf_0xd0)(UnkSwapActor* self, const UnkSwapPosition* position, bool flag);
    void (*vf_0xd8)(UnkSwapActor* self, const Vector3* direction, bool flag);
};
struct UnkSwapActor {
    UnkSwapActorVtbl* vtable;
    u8 pad_0x8[0x30];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x160];
    void* field_0x1d8;
    u8 pad_0x1e0[0x28];
    UnkSwapInMovement* in_movement;    // 0x208
    UnkSwapOutMovement* out_movement;  // 0x210
    u8 pad_0x218[0x8];
    void* animation;  // 0x220
    u8 pad_0x228[0x80];
    void* gun;  // 0x2a8
    u8 pad_0x2b0[0x30];
    UnkSwapAbilities* abilities;  // 0x2e0
    u8 pad_0x2e8[0x38];
    u32 trigger_count;  // 0x320
    UnkSwapTrigger** triggers;
    u8 pad_0x330[0x54];
    f32 field_0x384;
    u8 pad_0x388[0x4];
    f32 field_0x38c;

    void SetPosition(const UnkSwapPosition* position, bool flag) { vtable->vf_0xd0(this, position, flag); }
    void SetDirection(const Vector3* direction, bool flag) { vtable->vf_0xd8(this, direction, flag); }
    UnkSwapPosition Position() const { return UnkSwapPosition(transform.m[3], transform.m[7], transform.m[11]); }
};
static_assert(__builtin_offsetof(UnkSwapActor, field_0x1d8) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkSwapActor, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkSwapActor, abilities) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkSwapActor, field_0x384) == 0x384, "layout");

struct UnkSwapActorHandle {
    u8 pad_0x0[0x10];
    UnkSwapActor* target;
};

// The game manager's tracked actors.
struct UnkSwapActors {
    u8 pad_0x0[0x2998];
    UnkSwapActorHandle* first;
    UnkSwapActorHandle* second;  // 0x29a0
    u8 pad_0x29a8[0x10];
    UnkSwapActorHandle* current;  // 0x29b8
    bool swapping;                // 0x29c0
};
static_assert(__builtin_offsetof(UnkSwapActors, swapping) == 0x29c0, "layout");

static inline UnkSwapActor* TargetOf(UnkSwapActorHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline f32 Sign(f32 value) {
    return static_cast<f32>((value > 0.0f) - (value < 0.0f));
}

// Whether `value` is within `tolerance` of `center`.
static inline bool Near(f32 center, f32 value, f32 tolerance) {
    return center - tolerance <= value && center + tolerance >= value;
}

static inline ReflectedObject* AsHyperBeam(ReflectedObject* gun) {
    return gun && fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008424e8()) ? gun : nullptr;
}

static inline UnkSwapSamusClass* AsSamusClass(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100795584()) ? static_cast<UnkSwapSamusClass*>(object)
                                                                         : nullptr;
}

static inline void SetVelocity(UnkSwapInMovement* movement, const void* velocity) {
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  static_cast<const UnkMovementVec_71010d08d4*>(velocity), true);
}

// The request for the state of `vtable` with the action `id`, at once.
static inline UnkSwapParams StateRequest(void* vtable, const UnkSwapActionId& id) {
    UnkSwapParams request(vtable, ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart());
    request.params.action = id.hash;
    request.params.time = g_action_blend_time_zero;
    request.params.insertFlags.bits = 2;
    return request;
}

static inline void Send(UnkSwapInMovement* movement, UnkSwapParams* request) {
    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), request);
}

// The ground under the player, looked for along `down` from `position`.
static inline bool FindGround(UnkShape* shape, u32 mask, const UnkSwapPosition* position, UnkSwapHit* ground,
                              const Vector3& down) {
    return fn_7100977e50(reinterpret_cast<UnkCharacterMovement*>(shape), -0.3f, 20.0f, 3.4028235e38f, 0.0f, mask,
                         reinterpret_cast<const CVector3D*>(position), nullptr,
                         reinterpret_cast<UnkCollisionHit*>(ground), reinterpret_cast<const CVector3D*>(&down));
}

// Puts the first actor in the second one's place, at `position` when there is one.
void fn_7100df3984(UnkGameManager* self, const UnkSwapPosition* position, bool* on_ground, bool* snapped, bool raised,
                   u32 kind, CStrId id) {
    UnkSwapActors* actors = reinterpret_cast<UnkSwapActors*>(self);
    actors->swapping = true;
    UnkSwapActor* player = TargetOf(actors->first);
    if (player) {
        UnkSwapInMovement* movement = player->in_movement;
        movement->field_0x51a4 = false;
        if (TargetOf(actors->current) != player) {
            if (void* gun = player->gun) {
                const CStrId* current = fn_71008407fc(static_cast<UnkGunComponent*>(gun));
                if (*current == GameManagerIdTable().field_0x1848) {
                    ReflectedObject* beam = AsHyperBeam(
                        static_cast<ReflectedObject*>(fn_710083cd30(static_cast<UnkComponent_710035131c*>(gun))));
                    if (fn_7100845fac(beam))
                        fn_7100846ca0(reinterpret_cast<UnkHyperBeamGun_b56*>(beam));
                }
            }

            UnkSwapActor* other = TargetOf(actors->second);
            UnkSwapOutMovement* from = other->out_movement;
            bool grounded = on_ground && *on_ground;
            bool snap = snapped && *snapped;
            UnkSwapPosition place;
            if (position) {
                place = *position;
            } else {
                const UnkSwapPosition spot = other->Position();
                place = spot;
                place.y = spot.y + ((player->field_0x384 - other->field_0x384) +
                                    (player->field_0x38c - other->field_0x38c) * 0.5f);
            }

            if (void* animation = player->animation) {
                if (!(id == CStrId::Empty())) {
                    UnkSendAction(animation, id.data->Key(), 0xf4061ff25a2163d6, 1,
                                  base::global::timeline::AllLayers().bits);
                } else {
                    movement->SetDirection(&from->direction);
                    player->SetDirection(&from->direction, true);
                    player->SetPosition(&place, true);
                    if (!snap) {
                        UnkSwapActionId low(0x24984f6076baef20);
                        UnkSwapActionId high(0xdbc5378c30e13b28);
                        UnkSwapParams request = StateRequest(g_unk_7101a22ce8 + 0x10, raised ? high : low);
                        Send(movement, &request);
                    } else {
                        bool turned = movement->field_0x7e4;
                        switch (kind) {
                        case 1: {
                            UnkSwapActionId left(0x12b01ddc91d44e5f);
                            UnkSwapActionId right(0x253232d3e4ff550d);
                            UnkSwapParams request = StateRequest(g_unk_7101a23cd8 + 0x10, turned ? right : left);
                            Send(movement, &request);
                            break;
                        }
                        case 2: {
                            UnkSwapActionId left(0x52cd5783845a3d49);
                            UnkSwapActionId right(0xe5245f7aaca6f8f7);
                            UnkSwapParams request = StateRequest(g_unk_7101a22d18 + 2, turned ? right : left);
                            Send(movement, &request);
                            break;
                        }
                        case 3: {
                            UnkSwapParams request = StateRequest(g_unk_7101a22d18 + 2, 0x61399b8edb94aa0c);
                            Send(movement, &request);
                            break;
                        }
                        }
                    }
                }
                fn_7101176a88(static_cast<UnkActorTarget*>(player->animation), true);
            }

            // fn_710007a7f0 takes its direction by value; here the original passes the movement's own.
            Vector3 angles = reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(from->direction);
            fn_7100df492c(g_unk_7101d47310, player, &place, &angles);
            fn_71009e0160(reinterpret_cast<UnkSamusMovement*>(movement), true, 0.0f);
            if (player->field_0x1d8)
                fn_71008721dc(static_cast<char*>(player->field_0x1d8));

            if (grounded && !snap) {
                Vector3 velocity = from->velocity;
                SetVelocity(movement, &velocity);
                f32 speed = __builtin_fabsf(velocity.x);
                if (!Near(speed, 0.0f, 0.1f)) {
                    Vector3 faster = movement->velocity;
                    const f32 way = Sign(velocity.x);
                    faster.x = (!(speed < 150.0f) ? speed : 150.0f) * way;
                    SetVelocity(movement, &faster);
                }
            } else {
                if (from->in_air) {
                    SetVelocity(movement, &from->velocity);
                    movement->SetDirection(&from->direction);
                } else {
                    SetVelocity(movement, g_unk_710164bda8);
                }
            }

            movement->SetInAir(!(grounded && snap));
            movement->SetOnGround(snap);
            if (snap) {
                UnkSwapHit ground;
                UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(movement));
                if (FindGround(shape, movement->collision_mask, position, &ground, Vector3(0.0f, -1.0f, 0.0f)))
                    movement->Land(&ground);
            }

            if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(from)) &&
                !fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(movement)) && movement->in_air)
                movement->field_0x200 = AsSamusClass(movement->char_class)->field_0xc0 + 1.1920929e-07f;
            if (UnkSwapAbilities* abilities = player->abilities)
                abilities->vtable->vf_0x178(abilities);
            fn_710093fab8(reinterpret_cast<UnkMorphBall_l93f98c*>(from), 1.0f, false);
            from->field_0x6f4 = false;
            fn_710094f818(reinterpret_cast<char*>(from));
            while (other->trigger_count != 0)
                CTriggerComponent_ReplaceEntityInside(other->triggers[0]->component,
                                                      reinterpret_cast<UnkTriggerTarget_la601cc*>(player),
                                                      reinterpret_cast<UnkTriggerTarget_la601cc*>(other));
            fn_7100a5fccc(reinterpret_cast<UnkRelocateActor*>(player));

            UnkSwapProbe front;
            UnkSwapProbe back;
            movement->Probe(&front, nullptr, &back, nullptr);
            // Push the player away from an edge right behind or in front of it, unless both edges are close.
            if (!(back.IsValid() && front.IsValid() && back.distance < 84.0f && front.distance < 84.0f)) {
                if (back.IsValid() && back.distance < 42.0f)
                    movement->Push(Sign(fn_710002614c(&player->transform).m[2]) * 42.0f);
                else if (front.IsValid() && front.distance < 42.0f)
                    movement->Push(Sign(fn_710002614c(&player->transform).m[2]) * -42.0f);
            }
        }
    }
    actors->swapping = false;
}

struct UnkSubAreaState_ldec7a0 {
    u8 pad_0x0[0x110];
    s32 state;
};

struct UnkSwapMovement_ldec7a0 {
    u8 pad_0x0[0x3a8];
    bool on_ground;
};

struct UnkSwapListener_ldec7a0;
struct UnkSwapListenerVtbl_ldec7a0 {
    void* pad_0x0[0x36];
    void (*vf_0x1b0)(UnkSwapListener_ldec7a0* self, const void* arg);
};
struct UnkSwapListener_ldec7a0 {
    const UnkSwapListenerVtbl_ldec7a0* vtbl;

    void Notify(const void* arg) { vtbl->vf_0x1b0(this, arg); }
};

struct UnkSwapPlayer_ldec7a0 {
    u8 pad_0x0[0x1b8];
    UnkSwapListener_ldec7a0* listener;
    u8 pad_0x1c0[0x40];
    UnkSwapMovement_ldec7a0* movement;
};
static_assert(__builtin_offsetof(UnkSwapPlayer_ldec7a0, movement) == 0x200, "layout");

struct UnkSwapHandle_ldec7a0 {
    u8 pad_0x0[0x10];
    UnkSwapPlayer_ldec7a0* target;

    static UnkSwapPlayer_ldec7a0* Get(UnkSwapHandle_ldec7a0* handle) { return handle ? handle->target : nullptr; }
};

struct UnkSwapFlags_ldec7a0 {
    bool use_position;
    bool force;
    bool retry;
    bool notify;
};

struct UnkSwapManager_ldec7a0 {
    u8 pad_0x0[0x2328];
    s32 request;
    u32 kind;
    CStrId id;
    UnkSwapFlags_ldec7a0 flags;  // 0x2338
    u8 pad_0x233c[0x4];
    u8 field_0x2340[0x660];
    UnkSwapHandle_ldec7a0* field_0x29a0;
    u8 pad_0x29a8[0x10];
    UnkSwapHandle_ldec7a0* field_0x29b8;  // the one in use

    UnkSwapPlayer_ldec7a0* Player() { return UnkSwapHandle_ldec7a0::Get(field_0x29b8); }
};
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, flags) == 0x2338, "layout");
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, field_0x29a0) == 0x29a0, "layout");
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, field_0x29b8) == 0x29b8, "layout");

static inline UnkSubAreaState_ldec7a0* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaState_ldec7a0*>(manager);
}

void* fn_7100dec7a0(void* game_manager) {
    auto* manager = static_cast<UnkGameManager*>(game_manager);
    auto* self = static_cast<UnkSwapManager_ldec7a0*>(game_manager);
    if (SubAreaManager()->state == 2)
        return self->Player();

    switch (self->request) {
    case 1: {
        UnkSwapPosition position;
        bool on_ground = false;
        bool snapped = false;
        bool raised = false;
        bool fits = fn_7100df34c8(manager, &position, &on_ground, &snapped, &raised, self->flags.retry, false);
        if (UnkSwapPlayer_ldec7a0* player = self->Player()) {
            UnkSwapMovement_ldec7a0* movement = player->movement;
            if (!(fits || movement == nullptr || movement->on_ground) && self->flags.use_position &&
                self->id.data == &g_string_pool->empty)
                fits = fn_7100df34c8(manager, &position, &on_ground, &snapped, &raised, self->flags.retry, true);
        }
        if (fits || self->flags.force) {
            if (self->flags.use_position)
                fn_7100df3984(manager, &position, &on_ground, &snapped, raised, self->kind, self->id);
            else
                fn_7100df3984(manager, nullptr, nullptr, nullptr, false, self->kind, self->id);
        }
        break;
    }
    case 2:
        if (self->Player() != UnkSwapHandle_ldec7a0::Get(self->field_0x29a0) || self->flags.force)
            fn_7100df4610(manager);
        break;
    }
    self->request = 0;

    if (self->flags.notify) {
        if (UnkSwapPlayer_ldec7a0* player = self->Player()) {
            if (UnkSwapListener_ldec7a0* listener = player->listener) {
                listener->Notify(self->field_0x2340);
                self->flags.notify = false;
            }
        }
    }
    return self->Player();
}
