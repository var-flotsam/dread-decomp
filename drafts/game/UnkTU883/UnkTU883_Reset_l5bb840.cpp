// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): the reset. It clears the counters, takes weak references
// to the life components of two entities found by name, binds and registers the six states and enters state 1,
// rebuilds the table of the nine polyps and sends the starting actions. Names and layouts are placeholders.
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "base/UnkDestructors.h"
#include "base/global/CName.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkHydrogigaEntry_b0166.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU883.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::global::timeline::AllLayers;
using base::global::timeline::NoLayers;

using UnkHydrogigaTable_b0166 = base::global::CRntSmallDictionary<base::UnkStrIdMember, UnkHydrogigaEntry_b0166>;

struct UnkHydrogigaAIReset_b63a3;

char* fn_71005bde40(void* object);  // The object's life component.
void fn_71005bdf1c(UnkHydrogigaEntry_b0166* self);
UnkHydrogigaEntry_b0166* fn_71005c4494(UnkHydrogigaTable_b0166* self, const base::UnkStrIdMember& key,
                                       const UnkHydrogigaEntry_b0166& value);

// The states' callbacks.
char* fn_71005c4370(char* p0);
char* fn_71005c4374(char* p0);
char* fn_71005c4378(char* p0);
void fn_71005c437c(UnkHydrogigaAIReset_b63a3* self);
char* fn_71005c4424(char* p0, f64 f0);
void fn_71005c4428();
char* fn_71005c442c(char* p0);
char* fn_71005c4430(char* p0);
char* fn_71005c4434(char* p0, f64 f0);
void fn_71005c4438(char* p0);
char* fn_71005c4488(char* p0, f64 f0);
char* fn_71005c448c(char* p0);
char* fn_71005c4490(char* p0, f64 f0);

struct UnkHydrogigaTunables_l5bb840 {
    u8 pad_0x0[0x13c];
    f32 blocking_tentacle_life;
};

// One polyp: its collider, its track, its two meshes, its impact event, its two fall actions, the property its
// fall speed is under and its two effects. The insertion takes it as UnkHydrogigaEntry_b0166.
struct UnkHydrogigaPolyp_l5bb840 {
    f32 time = -1.0f;
    CStrId collider = CStrId::Empty();
    CName track{base::global::PrecomputedHash(), ~0ull};
    CName mesh{base::global::PrecomputedHash(), ~0ull};
    CName breakable_mesh{base::global::PrecomputedHash(), ~0ull};
    CName impact_event{base::global::PrecomputedHash(), ~0ull};
    CStrId fall_action = CStrId::Empty();
    CStrId alternate_fall_action = CStrId::Empty();
    CStrId fall_speed = CStrId::Empty();
    CStrId sphere_effect = CStrId::Empty();
    CStrId trail_effect = CStrId::Empty();

    UnkHydrogigaPolyp_l5bb840() {}
    ~UnkHydrogigaPolyp_l5bb840() { fn_71005bdf1c(reinterpret_cast<UnkHydrogigaEntry_b0166*>(this)); }
};
static_assert(sizeof(UnkHydrogigaPolyp_l5bb840) == sizeof(UnkHydrogigaEntry_b0166), "layout");

using UnkHydrogigaPolyps_l5bb840 = base::global::CRntSmallDictionary<CStrId, UnkHydrogigaPolyp_l5bb840>;

enum { kNoState_l5bb840 = 7 };

struct UnkHydrogigaMachine_l5bb840;

struct UnkHydrogigaState_l5bb840 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous_id);
    virtual void OnLeave(s32 next_id);

    UnkHydrogigaMachine_l5bb840* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
    base::StateCallback on_enter;   // 0x30
    base::StateCallback on_leave;   // 0x40
    base::StateCallback on_update;  // 0x50
    u8 pad_0x60[0x10];
};
static_assert(sizeof(UnkHydrogigaState_l5bb840) == 0x70, "layout");

struct UnkHydrogigaMachine_l5bb840 {
    using State = UnkHydrogigaState_l5bb840;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(State* previous, State* next);
    virtual void OnLeft(State* current, State* next);

    void* owner;
    State* current;
    State* previous;
    base::UnkCountedArray<State*, 16> states;
    u32 pending;
    bool updating;

    // Registers `state` unless one with its id is registered already.
    void Add(State* state) {
        State** end = states.end();
        for (State** it = states.begin(); it != end; ++it)
            if ((*it)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    void ChangeState(u32 id) {
        if (current && current->id == id)
            return;
        State* next = base::FindState(states, id);
        if (!next)
            return;
        if (current) {
            current->OnLeave(id);
            OnLeft(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : kNoState_l5bb840);
        OnEntered(previous, next);
    }

    // Changes to the state `id` now, or leaves it pending while the machine updates.
    void Request(u32 id) {
        pending = id;
        if (!updating) {
            ChangeState(id);
            pending = kNoState_l5bb840;
        }
    }
};
static_assert(sizeof(UnkHydrogigaMachine_l5bb840) == 0xb0, "layout");

struct UnkHydrogigaAI_l5bb840 {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5bf3cc* owner;  // 0x30
    u8 pad_0x38[0x149a8 - 0x38];
    WeakHandle* parts[2];  // 0x149a8: life components
    bool field_0x149b8;
    bool field_0x149b9;
    f32 tentacle_life;  // 0x149bc
    bool field_0x149c0;
    u32 field_0x149c4;
    f32 field_0x149c8;
    f32 field_0x149cc;
    f32 field_0x149d0;
    f32 field_0x149d4;
    f32 field_0x149d8;
    UnkHydrogigaPolyps_l5bb840 polyps;    // 0x149e0
    UnkHydrogigaState_l5bb840 state_a;    // 0x14a08
    UnkHydrogigaState_l5bb840 state_b;    // 0x14a78
    UnkHydrogigaState_l5bb840 state_c;    // 0x14ae8
    UnkHydrogigaState_l5bb840 state_d;    // 0x14b58
    UnkHydrogigaState_l5bb840 state_e;    // 0x14bc8
    UnkHydrogigaState_l5bb840 state_f;    // 0x14c38
    UnkHydrogigaMachine_l5bb840 machine;  // 0x14ca8

    template <class Function>
    base::StateCallback Callback(Function* function) {
        return {this, reinterpret_cast<void (*)()>(function)};
    }
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb840, tentacle_life) == 0x149bc, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb840, field_0x149d8) == 0x149d8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb840, polyps) == 0x149e0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb840, state_a) == 0x14a08, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb840, machine) == 0x14ca8, "layout");

// The weak handle of the life component of the entity called `name`, or null.
static inline WeakHandle* FindLife(UnkGameManager* manager, const CStrId& name) {
    u64 key = name.data->Key();
    u32 kind = g_unk_71727bebb8;
    UnkWeakTarget* entity = fn_7100debbc8(manager, &key, &kind);
    return entity ? GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(fn_71005bde40(entity))) : nullptr;
}

static inline void AddPolyp(UnkHydrogigaPolyps_l5bb840& polyps, const UnkHydrogigaPolyp_l5bb840& polyp) {
    fn_71005c4494(reinterpret_cast<UnkHydrogigaTable_b0166*>(&polyps),
                  reinterpret_cast<const base::UnkStrIdMember&>(polyp.collider),
                  reinterpret_cast<const UnkHydrogigaEntry_b0166&>(polyp));
}

void fn_71005bb840(UnkHydrogigaAI_l5bb840* self) {
    fn_71003ad278(reinterpret_cast<UnkObject_71003ad278*>(self));
    self->tentacle_life = reinterpret_cast<const UnkHydrogigaTunables_l5bb840&>(g_tunable_char_class_life_component)
                              .blocking_tentacle_life;
    self->field_0x149c0 = false;
    self->field_0x149c8 = -1.0f;
    self->field_0x149b8 = false;
    self->field_0x149b9 = false;
    self->field_0x149cc = 0.0f;
    self->field_0x149d0 = 0.0f;
    self->field_0x149d4 = 0.0f;
    self->field_0x149d8 = 0.0f;

    AssignRef(&self->parts[0], FindLife(g_unk_7101d47310, g_unk_71726eb458));
    AssignRef(&self->parts[1], FindLife(g_unk_7101d47310, g_unk_71726eb460));

    self->machine.owner = self;
    self->state_b.on_enter = self->Callback(fn_71005c4370);
    self->state_b.on_update = self->Callback(fn_71005c4374);
    self->state_b.on_leave = self->Callback(fn_71005c4378);
    self->state_a.on_enter = self->Callback(fn_71005c437c);
    self->state_a.on_update = self->Callback(fn_71005c4424);
    self->state_c.on_enter = self->Callback(fn_71005c4428);
    self->state_c.on_update = self->Callback(fn_71005c442c);
    self->state_d.on_enter = self->Callback(fn_71005c4430);
    self->state_d.on_update = self->Callback(fn_71005c4434);
    self->state_e.on_enter = self->Callback(fn_71005c4438);
    self->state_e.on_update = self->Callback(fn_71005c4488);
    self->state_f.on_enter = self->Callback(fn_71005c448c);
    self->state_f.on_update = self->Callback(fn_71005c4490);
    self->machine.Add(&self->state_b);
    self->machine.Add(&self->state_a);
    self->machine.Add(&self->state_c);
    self->machine.Add(&self->state_d);
    self->machine.Add(&self->state_e);
    self->machine.Add(&self->state_f);
    self->machine.Request(1);

    self->polyps.Clear();
    UnkHydrogigaPolyp_l5bb840 polyp;

    polyp.collider.ReleaseAndTake(CStrId("Polyp01", true));
    polyp.track = CName("Polyp01");
    polyp.mesh = CName("Mesh_Spore_Projectile_01");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_01");
    polyp.impact_event = CName("onimpactmeshsporeprojectile01");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall01", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall01_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp01FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_01", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_01", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp02", true));
    polyp.track = CName("Polyp02");
    polyp.mesh = CName("Mesh_Spore_Projectile_02");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_02");
    polyp.impact_event = CName("onimpactmeshsporeprojectile02");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall02", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall02_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp02FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_02", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_02", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp03", true));
    polyp.track = CName("Polyp03");
    polyp.mesh = CName("Mesh_Spore_Projectile_03");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_03");
    polyp.impact_event = CName("onimpactmeshsporeprojectile03");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall03", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall03_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp03FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_03", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_03", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp04", true));
    polyp.track = CName("Polyp04");
    polyp.mesh = CName("Mesh_Spore_Projectile_04");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_04");
    polyp.impact_event = CName("onimpactmeshsporeprojectile04");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall04", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall04_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp04FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_04", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_04", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp05", true));
    polyp.track = CName("Polyp05");
    polyp.mesh = CName("Mesh_Spore_Projectile_05");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_05");
    polyp.impact_event = CName("onimpactmeshsporeprojectile05");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall05", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall05_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp05FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_05", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_05", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp06", true));
    polyp.track = CName("Polyp06");
    polyp.mesh = CName("Mesh_Spore_Projectile_06");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_06");
    polyp.impact_event = CName("onimpactmeshsporeprojectile06");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall06", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall06_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp06FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_06", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_06", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp07", true));
    polyp.track = CName("Polyp07");
    polyp.mesh = CName("Mesh_Spore_Projectile_07");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_07");
    polyp.impact_event = CName("onimpactmeshsporeprojectile07");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall07", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall07_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp07FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_07", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_07", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp08", true));
    polyp.track = CName("Polyp08");
    polyp.mesh = CName("Mesh_Spore_Projectile_08");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_08");
    polyp.impact_event = CName("onimpactmeshsporeprojectile08");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall08", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall08_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp08FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_08", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_08", true));
    AddPolyp(self->polyps, polyp);

    polyp.collider.ReleaseAndTake(CStrId("Polyp09", true));
    polyp.track = CName("Polyp09");
    polyp.mesh = CName("Mesh_Spore_Projectile_09");
    polyp.breakable_mesh = CName("Mesh_Spore_Projectile_Breakable_09");
    polyp.impact_event = CName("onimpactmeshsporeprojectile09");
    polyp.fall_action.ReleaseAndTake(CStrId("attack_polyps-fall09", true));
    polyp.alternate_fall_action.ReleaseAndTake(CStrId("attack_polyps-fall09_alternate", true));
    polyp.fall_speed.ReleaseAndTake(CStrId("fHydrogigaPolyp09FallSpeed", true));
    polyp.sphere_effect.ReleaseAndTake(CStrId("polysphere_09", true));
    polyp.trail_effect.ReleaseAndTake(CStrId("polytrail_09", true));
    AddPolyp(self->polyps, polyp);

    void* animation = self->owner->field_0x220;
    UnkCollisionContainer* colliders = self->owner->colliders;
    if (!animation || !colliders)
        return;

    UnkSendAction(animation, 0xf8d7c7585050c061, 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                  g_anim_time_ref_start, AllLayers().bits);
    UnkSendAction(animation, 0xf8d7c7585050c061, 0xbd794f4bf6d1d598, 2, g_action_blend_time_zero,
                  g_anim_time_ref_start, NoLayers().bits);
    UnkSendAction(animation, 0xf8d7c7585050c061, 0x853f6fad912026e1, 2, g_action_blend_time_zero,
                  g_anim_time_ref_start, NoLayers().bits);
    UnkSendAction(animation, 0x252f517d6a8cfb08, 0x2b145cf4efb3d2c6, 2, g_action_blend_time_zero,
                  g_anim_time_ref_start, AllLayers().bits);
    u32 count = self->polyps.count;
    UnkHydrogigaPolyp_l5bb840* it = self->polyps.values;
    for (UnkHydrogigaPolyp_l5bb840* end = it + count; it != end; ++it) {
        UnkSendAction(animation, 0xf8d7c7585050c061, it->track.hash, 0, g_action_blend_time_default,
                      g_anim_time_ref_start, NoLayers().bits);
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(fn_71008640a4(colliders, &it->collider)), false);
    }
}
