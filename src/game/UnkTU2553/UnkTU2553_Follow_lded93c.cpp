// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): starts the cutscene that was asked for
// once the sub-area manager is idle: finds its actor by id, keeps a weak handle to its component and either puts
// the player where the cutscene is (dropping them on the floor below when asked) or runs the component. Without
// one it goes back to the main menu when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game/UnkVec_710048a194.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkMovement_71010d08d4;
struct UnkMovementVec_71010d08d4;

void fn_71007aa7e4(void* target);
void fn_71007aa7d0(void* target);
void* fn_7100d78508(void* target);
void fn_7100e0620c();

struct UnkSubAreaState_lded93c {
    u8 pad_0x0[0x10c];
    s32 busy;
};

struct UnkFollowPlayer_lded93c;
struct UnkFollowPlayerVtbl_lded93c {
    void* pad_0x0[0x1a];
    void (*vf_0xd0)(UnkFollowPlayer_lded93c* self, const Vector3* position, bool flag);
    void (*vf_0xd8)(UnkFollowPlayer_lded93c* self, const Vector3* rotation, bool flag);
};
struct UnkFollowPlayer_lded93c {
    const UnkFollowPlayerVtbl_lded93c* vtbl;
    u8 pad_0x8[0x5c];
    f32 z;  // 0x64

    void SetPosition(const Vector3& position, bool flag) { vtbl->vf_0xd0(this, &position, flag); }
    void SetRotation(const Vector3& rotation, bool flag) { vtbl->vf_0xd8(this, &rotation, flag); }
};
static_assert(__builtin_offsetof(UnkFollowPlayer_lded93c, z) == 0x64, "layout");

struct UnkFollowHandle_lded93c {
    u8 pad_0x0[0x10];
    UnkFollowPlayer_lded93c* target;
};

struct UnkFollowActor_lded93c {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;  // 0x54

    CVector2D Position() const { return CVector2D{x, y}; }
};

struct UnkFollowComponent_lded93c {
    u8 pad_0x0[0x216];
    bool field_0x216;
};

// What the floor query fills in.
struct UnkFollowHit_lded93c {
    UnkRefPtr object;
    UnkRefPtr field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkFollowHit_lded93c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkFollowHit_lded93c) == 0x48, "layout");

struct UnkFollowManager_lded93c {
    u8 pad_0x0[0x4a1];
    bool start;            // 0x4a1
    bool field_0x4a2;
    bool move_player;      // 0x4a3
    bool drop_to_floor;    // 0x4a4
    bool leave;            // 0x4a5
    bool field_0x4a6;
    bool field_0x4a7;
    WeakHandle* component;  // 0x4a8
    u8 pad_0x4b0[0xa0];
    CStrId actor;     // 0x550
    CStrId callback;  // 0x558
    u8 pad_0x560[0x8];
    f32 offset_x;  // 0x568
    f32 offset_y;
    u8 pad_0x570[0x58];
    bool mode_change;  // 0x5c8
    u8 pad_0x5c9[0x7];
    CRntString mode;  // 0x5d0
    u64 field_0x600;
    u8 pad_0x608[0xa38];
    u8 effects[0x1978];  // 0x1040
    UnkFollowHandle_lded93c* player;  // 0x29b8

    UnkFollowPlayer_lded93c* Player() { return player ? player->target : nullptr; }
};
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, actor) == 0x550, "layout");
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, mode_change) == 0x5c8, "layout");
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, effects) == 0x1040, "layout");
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, player) == 0x29b8, "layout");

static inline UnkSubAreaState_lded93c* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaState_lded93c*>(manager);
}

// The actor named `id`, looked up with the flags `value`.
static inline void* FindActor(UnkGameManager* manager, const CStrId& id, u32 value) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = value;
    return fn_7100deba8c(manager, &key, &flags);
}

static inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// Fades to `color` over `time` seconds.
static inline void StartFade(void* effects, const Vector3& color, f32 time) {
    fn_7101053850(effects, reinterpret_cast<const UnkVec_710048a194*>(&color), false, time, 1.0f);
}

void fn_7100ded93c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkFollowManager_lded93c*>(manager);
    if (self->actor.data == &g_string_pool->empty)
        return;

    if (!self->start) {
        if (self->leave) {
            self->actor.Reset();
            CRntString mode("MAINMENU");
            CRntString_Assign(&self->mode, &mode);
            self->mode_change = true;
            self->field_0x600 = 0x200000000;
        }
        return;
    }

    if (SubAreaManager()->busy)
        return;
    void* found = FindActor(manager, self->actor, g_unk_71727bebb8);
    if (!found || !fn_710009d50c(static_cast<ReflectedObject*>(found)->refl_GetDynamicClass(), fn_7100d70c20()))
        return;

    if (auto* component = static_cast<UnkWeakTarget*>(fn_71004067a4(found))) {
        AssignRef(&self->component, GetWeakHandle(component));
        if (self->Player()) {
            if (self->move_player) {
                StartFade(self->effects, Vector3(0.0f, 0.0f, 0.0f), 0.0f);
                auto* actor = static_cast<UnkFollowActor_lded93c*>(found);
                void* tree = g_unk_7101d47310->field_0x608->field_0x820;
                Vector3 position;
                CVector2D at = actor->Position();
                position.x = at.x + self->offset_x;
                position.y = at.y + self->offset_y;
                position.z = self->player->target->z;
                if (self->drop_to_floor) {
                    // Stand 200 above the floor below, when there is one.
                    UnkFollowHit_lded93c hit;
                    Vector3 below(position.x, position.y - 1e13f, position.z);
                    if (fn_7100d5b714(tree, 1, &position, &below, reinterpret_cast<UnkFloorRef_ovb0048*>(&hit), true,
                                      false, 0.1f))
                        position = hit.point + Vector3(0.0f, 200.0f, 0.0f);
                }

                void* movement = fn_7100d78508(self->Player());
                UnkFollowPlayer_lded93c* player = self->Player();
                if (movement) {
                    player->SetPosition(position, true);
                    {
                        Vector3 still(0.0f, 0.0f, 0.0f);
                        fn_71010d08d4(static_cast<UnkMovement_71010d08d4*>(movement),
                                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&still), true);
                    }
                    if (void* animation = fn_71007e4924(self->Player()))
                        UnkSendAction(animation, GameManagerIdTable().field_0x1d78.data->Key(), 0xf4061ff25a2163d6, 1,
                                      base::global::timeline::AllLayers().bits);
                } else {
                    fn_7100232864(reinterpret_cast<UnkEntityState*>(player), false);
                    self->player->target->SetPosition(position, true);
                    self->Player()->SetRotation(Vector3(0.0f, 1.5707964f, 0.0f), true);
                    fn_7100232864(reinterpret_cast<UnkEntityState*>(self->Player()), true);
                }
                self->move_player = false;
                return;
            }

            if (self->field_0x4a2)
                fn_71007aa604(component);
            if (self->callback.data != &g_string_pool->empty)
                fn_7100000790(self->callback.Text(), g_empty_text, false);
            if (self->field_0x4a6)
                fn_71007aa7e4(component);
            if (self->field_0x4a7)
                reinterpret_cast<UnkFollowComponent_lded93c*>(component)->field_0x216 = true;
            fn_71007aa7d0(component);
            {
                Vector3 black(0.0f, 0.0f, 0.0f);
                fn_7101053c14(self->effects, 0.033f, 1.0f, reinterpret_cast<const CVector3D*>(&black), 1.0f);
            }
            fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{manager, fn_7100e0620c});
        }
    }
    self->start = false;
}
