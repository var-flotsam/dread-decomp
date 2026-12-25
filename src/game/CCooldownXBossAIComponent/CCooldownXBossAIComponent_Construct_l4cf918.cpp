// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): the constructor. The boss base, the vtable, the
// five attack parts, the bounds, the records, the callback lists, the navigation link, the track listener and
// the damage state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkNode_71004c3590;
struct UnkWindTunnelNode;

void CCooldownXBossLavaCarpetAttack_Construct(UnkNode_71004c3590* self);
struct UnkDropsAttack_l4c6168;
void fn_71004c6168(UnkDropsAttack_l4c6168* self);
char* fn_71004c9834(char* p0);
void fn_71004cb480(UnkWindTunnelNode* self);
void fn_71004c2698(char* p0);
u32 fn_71004d5584(char* p0);

struct UnkCooldownXCallbackSetBase_l4cf918 {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkCooldownXCallbackSetBase_l4cf918() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkCooldownXCallbackSet_l4cf918 : UnkCooldownXCallbackSetBase_l4cf918 {
    void* owner;

    explicit UnkCooldownXCallbackSet_l4cf918(void** derived_vtable) {
        vtable = derived_vtable + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkCooldownXCallbackSet_l4cf918) == 0x40, "layout");

// A link in a navigation list, with the object it is for and the function it calls.
struct UnkCooldownXNavLink_l4cf918 {
    void* list;
    UnkCallback_kr callback;

    explicit UnkCooldownXNavLink_l4cf918(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};

// A listener not yet registered with anything.
struct UnkCooldownXListener_l4cf918 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* link;

    UnkCooldownXListener_l4cf918() : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), link(nullptr) {}
};

struct UnkCooldownXBossAIComponent_l4cf918 {
    void** vtable;
    u8 pad_0x8[0x149a0 - 0x8];
    u64 field_0x149a0;
    u8 part_a[0x15130 - 0x149a8];
    u8 part_b[0x15480 - 0x15130];
    u8 part_c[0x15510 - 0x15480];
    u8 part_d[0x155a8 - 0x15510];
    u8 part_e[0x15640 - 0x155a8];
    f32 min_x;  // 0x15640
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u32 field_0x15650;
    bool field_0x15654;
    void* records_keys;    // 0x15658
    void* records_values;  // 0x15660
    void* records_count;   // 0x15668
    u32 records_capacity;  // 0x15670
    u32 records_flags;     // 0x15674
    base::IAllocator* records_allocator;
    void* field_0x15680;
    s64 field_0x15688;
    UnkCooldownXCallbackSet_l4cf918 callbacks_a;  // 0x15690
    UnkCooldownXCallbackSet_l4cf918 callbacks_b;  // 0x156d0
    UnkCooldownXCallbackSet_l4cf918 callbacks_c;  // 0x15710
    u32 field_0x15750;
    bool field_0x15754;
    UnkCooldownXNavLink_l4cf918 nav;              // 0x15758
    UnkCooldownXListener_l4cf918 listener;        // 0x15770
    UnkCooldownXCallbackSet_l4cf918 callbacks_d;  // 0x15790
    UnkCooldownXCallbackSet_l4cf918 callbacks_e;  // 0x157d0
    void* field_0x15810;
    u32 field_0x15818;
    void* field_0x15820;
    void* field_0x15828;
    void* field_0x15830;
    u8 damage[0x10];  // 0x15838
};
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, min_x) == 0x15640, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, records_keys) == 0x15658, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, callbacks_a) == 0x15690, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, nav) == 0x15758, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, callbacks_e) == 0x157d0, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponent_l4cf918, damage) == 0x15838, "layout");

void fn_71004cf918(UnkCooldownXBossAIComponent_l4cf918* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a3ed58 + 2;
    self->field_0x149a0 = 0;
    CCooldownXBossLavaCarpetAttack_Construct(reinterpret_cast<UnkNode_71004c3590*>(self->part_a));
    fn_71004c6168(reinterpret_cast<UnkDropsAttack_l4c6168*>(self->part_b));
    fn_71004c9834(reinterpret_cast<char*>(self->part_c));
    fn_71004cb480(reinterpret_cast<UnkWindTunnelNode*>(self->part_d));
    fn_71004c2698(reinterpret_cast<char*>(self->part_e));
    self->min_x = 3.40282347e+38f;
    self->min_y = 3.40282347e+38f;
    self->max_x = -3.40282347e+38f;
    self->max_y = -3.40282347e+38f;
    self->field_0x15650 = 0;
    self->field_0x15654 = false;
    self->records_count = nullptr;
    self->records_keys = nullptr;
    self->records_values = nullptr;
    self->records_capacity = 10;
    self->records_flags = 0xe;
    self->records_allocator = GetDefaultAllocator();
    self->field_0x15680 = nullptr;
    self->field_0x15688 = -1;
    new (&self->callbacks_a) UnkCooldownXCallbackSet_l4cf918(g_unk_7101a33fa0);
    new (&self->callbacks_b) UnkCooldownXCallbackSet_l4cf918(g_unk_7101a33fa0);
    new (&self->callbacks_c) UnkCooldownXCallbackSet_l4cf918(g_unk_7101a33fa0);
    self->field_0x15750 = 0;
    self->field_0x15754 = false;
    new (&self->nav) UnkCooldownXNavLink_l4cf918(
        UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71004d5584)});
    new (&self->listener) UnkCooldownXListener_l4cf918();
    new (&self->callbacks_d) UnkCooldownXCallbackSet_l4cf918(g_unk_7101a33fa0);
    new (&self->callbacks_e) UnkCooldownXCallbackSet_l4cf918(g_unk_7101a33fa0);
    self->field_0x15810 = nullptr;
    self->field_0x15818 = 0;
    self->field_0x15820 = nullptr;
    self->field_0x15828 = nullptr;
    self->field_0x15830 = nullptr;
    fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(self->damage));
}
