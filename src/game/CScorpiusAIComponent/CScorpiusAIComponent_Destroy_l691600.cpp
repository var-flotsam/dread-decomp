// CScorpiusAIComponent unit: the component's destructor: its navigation links, callback lists, pool lists
// and attacks, last first, then CBossAIComponent's destructor (fn_71003ac388).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScorpiusMovingPoisonousGasAttack.h"
#include "game/UnkTU341.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a60f58[];  // CScorpiusAIComponent's vtable
extern char g_unk_7101a60590[];   // the listening attack's vtable
extern void* g_unk_7101a60890[];  // CScorpiusPoisonousGasAttack's vtable
extern char g_unk_7101a617a0[];
extern char g_unk_7101a617c0[];

struct UnkScorpiusCallbacks_l691600;
template <>
struct base::UnkCallbackTraits<UnkScorpiusCallbacks_l691600> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkScorpiusCallbackList_l691600 = base::UnkCallbackListShort<UnkScorpiusCallbacks_l691600>;

struct UnkScorpiusNodes_l691600;
template <>
struct base::UnkPoolListTraits<UnkScorpiusNodes_l691600> {
    static char* vtable() { return g_unk_7101a617a0; }
    static char* base_vtable() { return g_unk_7101a617c0; }
};
using UnkScorpiusNodeList_l691600 = base::UnkPoolList<UnkScorpiusNodes_l691600, 0x8, 0x10>;

// The counted link a listener holds; the object it is registered with is at +0x10.
struct UnkScorpiusLink_l691600 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;
    void* owner;
};

// A listener that unregisters from its link's owner (fn_710117b3f0) on destruction.
struct UnkScorpiusListener_l691600 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkScorpiusLink_l691600* link;

    ~UnkScorpiusListener_l691600() {
        vtable = &g_unk_7101a22d48[2];
        if (UnkScorpiusLink_l691600* l = link) {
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

// A link in the navigation list and the two pointers that go with it.
struct UnkScorpiusNav_l691600 {
    void* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkScorpiusNav_l691600() {
        if (list) {
            fn_71002aeb9c(static_cast<UnkLinkList*>(list), reinterpret_cast<UnkLinkList**>(this));
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

// CAttack's part, destroyed out of line.
struct UnkScorpiusAttack_l691600 {
    void** vtable;
    ~UnkScorpiusAttack_l691600() { fn_71003606c0(this); }
};

// An attack with a listener.
struct UnkScorpiusListeningAttack_l691600 : UnkScorpiusAttack_l691600 {
    u8 pad_0x8[0x30];
    UnkScorpiusListener_l691600 listener;  // 0x38

    ~UnkScorpiusListeningAttack_l691600() { vtable = reinterpret_cast<void**>(g_unk_7101a60590 + 0x10); }
};

struct UnkScorpiusGasAttack_l691600 : UnkScorpiusAttack_l691600 {
    u8 pad_0x8[0x30];
    UnkScorpiusLink_l691600* ref;  // 0x38
    u8 pad_0x40[0x28];

    ~UnkScorpiusGasAttack_l691600() {
        vtable = g_unk_7101a60890 + 2;
        UnkScorpiusLink_l691600* held = ref;
        if (held && --held->ref_count == 0)
            held->Release();
    }
};

struct UnkScorpiusMovingGasAttack_l691600 : UnkScorpiusGasAttack_l691600 {
    u8 pad_0x68[0x10];
    UnkScorpiusListener_l691600 listener;  // 0x78

    ~UnkScorpiusMovingGasAttack_l691600() { vtable = g_unk_7101a60790 + 2; }
};

struct UnkScorpiusAI_l691600 {
    void** vtable;
    u8 pad_0x8[0x149a0];
    u8 attack_a[0x38];                                     // 0x149a8
    u8 attack_b[0x48];                                     // 0x149e0
    u8 attack_c[0x38];                                     // 0x14a28
    UnkScorpiusListeningAttack_l691600 listening_attack;   // 0x14a60
    u8 attack_e[0x38];                                     // 0x14ab8
    UnkScorpiusGasAttack_l691600 gas_attack;               // 0x14af0
    UnkScorpiusMovingGasAttack_l691600 moving_gas_attack;  // 0x14b58
    u8 attack_h[0x38];                                     // 0x14bf0
    u8 pad_0x14c28[0x20];
    UnkScorpiusNodeList_l691600 nodes_a;  // 0x14c48
    u8 pad_0x14cb8[0x20];
    UnkScorpiusNav_l691600 range_link;  // 0x14cd8
    u8 pad_0x14cf0[0x20];
    UnkScorpiusNodeList_l691600 nodes_b;  // 0x14d10
    u8 pad_0x14d80[0x10];
    UnkScorpiusCallbackList_l691600 callbacks_a;  // 0x14d90
    UnkScorpiusCallbackList_l691600 callbacks_b;  // 0x14dd0
    UnkScorpiusCallbackList_l691600 callbacks_c;  // 0x14e10
    UnkScorpiusNav_l691600 nav_a;                 // 0x14e50
    UnkScorpiusNav_l691600 nav_b;                 // 0x14e68
    UnkScorpiusNav_l691600 nav_c;                 // 0x14e80
    UnkScorpiusNav_l691600 nav_d;                 // 0x14e98
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l691600, attack_h) == 0x14bf0, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l691600, range_link) == 0x14cd8, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l691600, nav_d) == 0x14e98, "layout");

void fn_7100691600(UnkScorpiusAI_l691600* self) {
    self->vtable = g_unk_7101a60f58 + 2;
    self->nav_d.~UnkScorpiusNav_l691600();
    self->nav_c.~UnkScorpiusNav_l691600();
    self->nav_b.~UnkScorpiusNav_l691600();
    self->nav_a.~UnkScorpiusNav_l691600();
    self->callbacks_c.~UnkScorpiusCallbackList_l691600();
    self->callbacks_b.~UnkScorpiusCallbackList_l691600();
    self->callbacks_a.~UnkScorpiusCallbackList_l691600();
    self->nodes_b.~UnkScorpiusNodeList_l691600();
    self->range_link.~UnkScorpiusNav_l691600();
    self->nodes_a.~UnkScorpiusNodeList_l691600();
    fn_71003606c0(self->attack_h);
    self->moving_gas_attack.~UnkScorpiusMovingGasAttack_l691600();
    self->gas_attack.~UnkScorpiusGasAttack_l691600();
    fn_71003606c0(self->attack_e);
    self->listening_attack.~UnkScorpiusListeningAttack_l691600();
    fn_71003606c0(self->attack_c);
    fn_71003606c0(self->attack_b);
    fn_71003606c0(self->attack_a);
    fn_71003ac388(reinterpret_cast<UnkBossAI_l3ac388*>(self));
}
