// CChozoCommanderAIComponent's unit (tools/tu_map.py unit 665): the destructor. Its members go last first:
// the navigation links, listeners, the callback lists, then the attacks and helper parts, then the boss
// base destructor (fn_71003ac388).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CChozoCommanderAirChargeAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderBeamBurstAttack.h"
#include "game/CChozoCommanderHypersparkAttack.h"
#include "game/CChozoCommanderLandingSlamAttack.h"
#include "game/CChozoCommanderTriComboAttack.h"
#include "game/CChozoCommanderZeroLaserGroundedAttack.h"
#include "game/UnkTU341.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a36078[];
extern void* g_unk_7101a355b0[];
extern void* g_unk_7101a35a10[];
struct UnkKiGrab_b0266;
void fn_710043348c(UnkKiGrab_b0266*);
struct UnkUltimateGrab_441658;
void fn_7100441658(UnkUltimateGrab_441658*);

struct UnkChozoCallbacksA_l44f230;
template <>
struct base::UnkCallbackTraits<UnkChozoCallbacksA_l44f230> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkChozoCallbackListA_l44f230 = base::UnkCallbackListShort<UnkChozoCallbacksA_l44f230>;

struct UnkChozoCallbacksB_l44f230;
template <>
struct base::UnkCallbackTraits<UnkChozoCallbacksB_l44f230> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a20950); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkChozoCallbackListB_l44f230 = base::UnkCallbackListShort<UnkChozoCallbacksB_l44f230>;

// The counted link a listener holds; the object it is registered with is at +0x10.
struct UnkChozoLink_l44f230 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;
    void* owner;
};

// A listener that unregisters from its link's owner (fn_710117b3f0) on destruction.
struct UnkChozoListener_l44f230 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkChozoLink_l44f230* link;

    ~UnkChozoListener_l44f230() {
        vtable = &g_unk_7101a22d48[2];
        if (UnkChozoLink_l44f230* l = link) {
            bool held = true;
            if (void* owner = l->owner) {
                fn_710117b3f0(static_cast<UnkWeakTarget*>(owner), this);
                l = link;
                held = l != nullptr;
            }
            if (held && --l->ref_count == 0)
                l->Release();
        }
    }
};

// The attacks and parts share a base destroyed by fn_71003606c0.
struct UnkChozoPartBase_l44f230 {
    void** vtable;
    ~UnkChozoPartBase_l44f230() { fn_71003606c0(this); }
};

struct UnkChozoTriCombo_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x58];
    UnkChozoListener_l44f230 listener;  // 0x60
    ~UnkChozoTriCombo_l44f230() { vtable = g_unk_7101a36190 + 2; }
};

struct UnkChozoRefPartA_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x50];
    UnkChozoLink_l44f230* ref;  // 0x58
    u8 pad_0x60[8];
    ~UnkChozoRefPartA_l44f230() {
        vtable = g_unk_7101a36078 + 2;
        UnkChozoLink_l44f230* held = ref;
        if (held && --held->ref_count == 0)
            held->Release();
    }
};

struct UnkChozoRefPartF_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x50];
    UnkChozoLink_l44f230* ref;  // 0x58
    ~UnkChozoRefPartF_l44f230() {
        vtable = g_unk_7101a355b0 + 2;
        UnkChozoLink_l44f230* held = ref;
        if (held && --held->ref_count == 0)
            held->Release();
    }
};

// A link in the navigation list and the two pointers that go with it.
struct UnkChozoNav_l44f230 {
    UnkLinkList* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkChozoNav_l44f230() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

// The same, unregistered through the component's own routine.
struct UnkChozoNavB_l44f230 {
    UnkLinkList* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkChozoNavB_l44f230() {
        if (list) {
            fn_71004567dc(list, reinterpret_cast<void**>(&list));
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

struct UnkChozoNavPart_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x58];
    UnkChozoNav_l44f230 nav;  // 0x60
    ~UnkChozoNavPart_l44f230() { vtable = g_unk_7101a35a10 + 2; }
};

struct UnkChozoLanding_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x58];
    UnkChozoListener_l44f230 listener;  // 0x60
    ~UnkChozoLanding_l44f230() { vtable = g_unk_7101a35e48 + 2; }
};

struct UnkChozoAir_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x60];
    UnkChozoListener_l44f230 listener;  // 0x68
    ~UnkChozoAir_l44f230() { vtable = g_unk_7101a35130 + 2; }
};

struct UnkChozoVecPart_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x60];
    base::global::CRntVector<u32> items;  // 0x68
    u8 pad_0x90[0x10];
    ~UnkChozoVecPart_l44f230() {
        vtable = g_unk_7101a364e8 + 2;
        items.Free();
    }
};

struct UnkChozoBeam_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x80];
    UnkChozoListener_l44f230 listener;  // 0x88
    u8 pad_0xa8[8];
    ~UnkChozoBeam_l44f230() { vtable = g_unk_7101a35498 + 2; }
};

struct UnkChozoHyper_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x70];
    UnkChozoListener_l44f230 listener;  // 0x78
    ~UnkChozoHyper_l44f230() { vtable = g_unk_7101a358f8 + 2; }
};

// A vector that frees itself when it goes.
struct UnkChozoItems_l44f230 {
    base::global::CRntVector<u32> items;
    ~UnkChozoItems_l44f230() { items.Free(); }
};

struct UnkChozoZero_l44f230 : UnkChozoPartBase_l44f230 {
    u8 pad_0x8[0x70];
    UnkChozoItems_l44f230 items;        // 0x78
    UnkChozoListener_l44f230 listener;  // 0xa0
    ~UnkChozoZero_l44f230() { vtable = g_unk_7101a36718 + 2; }
};

// Two listeners and the first navigation link, which the original reaches from one base.
struct UnkChozoTail_l44f230 {
    UnkChozoListener_l44f230 listener_a;  // 0x0
    UnkChozoListener_l44f230 listener_b;  // 0x20
    u8 pad_0x40[0x10];
    UnkChozoNav_l44f230 nav_a;  // 0x50
};

struct UnkChozoCommander_l44f230 {
    void** vtable;
    u8 pad_0x8[0x149a0];
    UnkChozoTriCombo_l44f230 tri_combo;  // 0x149a8
    u8 pad_0x14a28[0x88];
    UnkChozoRefPartA_l44f230 part_a;  // 0x14ab0
    u8 pad_0x14b18[0x78];
    u8 pad_0x14b90[0x60];
    UnkChozoNavPart_l44f230 nav_part;  // 0x14bf0
    UnkChozoLanding_l44f230 landing;   // 0x14c68
    UnkChozoAir_l44f230 air;           // 0x14ce8
    UnkChozoVecPart_l44f230 vec_part;  // 0x14d70
    UnkChozoBeam_l44f230 beam;         // 0x14e10
    UnkChozoHyper_l44f230 hyper;       // 0x14ec0
    UnkChozoRefPartF_l44f230 part_f;   // 0x14f58
    UnkChozoZero_l44f230 zero;         // 0x14fb8
    u8 pad_0x15078[0x58];
    u8 pad_0x150d0[0x720];
    u8 pad_0x157f0[0x4f0];
    UnkChozoNavB_l44f230 nav_b;  // 0x15ce0
    u8 pad_0x15cf8[0x38];
    UnkChozoCallbackListB_l44f230 list_f;  // 0x15d30
    u8 pad_0x15d70[8];
    UnkChozoCallbackListA_l44f230 list_e;  // 0x15d78
    UnkChozoCallbackListA_l44f230 list_d;  // 0x15db8
    UnkChozoCallbackListA_l44f230 list_c;  // 0x15df8
    UnkChozoCallbackListA_l44f230 list_b;  // 0x15e38
    UnkChozoCallbackListA_l44f230 list_a;  // 0x15e78
    u8 pad_0x15eb8[0x50];
    UnkChozoTail_l44f230 tail;  // 0x15f08
    UnkChozoNav_l44f230 nav_c;  // 0x15f70
};
static_assert(__builtin_offsetof(UnkChozoCommander_l44f230, tri_combo) == 0x149a8, "layout");
static_assert(__builtin_offsetof(UnkChozoCommander_l44f230, part_a) == 0x14ab0, "layout");
static_assert(__builtin_offsetof(UnkChozoCommander_l44f230, zero) == 0x14fb8, "layout");
static_assert(__builtin_offsetof(UnkChozoCommander_l44f230, list_a) == 0x15e78, "layout");
static_assert(__builtin_offsetof(UnkChozoCommander_l44f230, nav_c) == 0x15f70, "layout");

void fn_710044f230(UnkChozoCommander_l44f230* self) {
    self->vtable = g_unk_7101a36ac0 + 2;
    self->nav_c.~UnkChozoNav_l44f230();
    self->tail.nav_a.~UnkChozoNav_l44f230();
    self->tail.listener_b.~UnkChozoListener_l44f230();
    self->tail.listener_a.~UnkChozoListener_l44f230();
    self->list_a.~UnkChozoCallbackListA_l44f230();
    self->list_b.~UnkChozoCallbackListA_l44f230();
    self->list_c.~UnkChozoCallbackListA_l44f230();
    self->list_d.~UnkChozoCallbackListA_l44f230();
    self->list_e.~UnkChozoCallbackListA_l44f230();
    self->list_f.~UnkChozoCallbackListB_l44f230();
    self->nav_b.~UnkChozoNavB_l44f230();
    fn_710043348c(reinterpret_cast<UnkKiGrab_b0266*>(self->pad_0x157f0));
    fn_7100441658(reinterpret_cast<UnkUltimateGrab_441658*>(self->pad_0x150d0));
    fn_71003606c0(self->pad_0x15078);
    self->zero.~UnkChozoZero_l44f230();
    self->part_f.~UnkChozoRefPartF_l44f230();
    self->hyper.~UnkChozoHyper_l44f230();
    self->beam.~UnkChozoBeam_l44f230();
    self->vec_part.~UnkChozoVecPart_l44f230();
    self->air.~UnkChozoAir_l44f230();
    self->landing.~UnkChozoLanding_l44f230();
    self->nav_part.~UnkChozoNavPart_l44f230();
    fn_71003606c0(self->pad_0x14b90);
    fn_71003606c0(self->pad_0x14b18);
    self->part_a.~UnkChozoRefPartA_l44f230();
    fn_71003606c0(self->pad_0x14a28);
    self->tri_combo.~UnkChozoTriCombo_l44f230();
    fn_71003ac388(reinterpret_cast<UnkBossAI_l3ac388*>(self));
}
