// CScorpiusAIComponent unit: resets the component: the boss base's reset, both phase histories emptied and
// started again at phase 1, the blend for the phase, and the range link moved to the list at +0x1828.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

struct CScorpiusAIComponent;
void fn_71006920f8(CScorpiusAIComponent* component, s32 phase, s32* current, u8* history_bytes, bool notify);

struct UnkScorpiusPhaseNode_l691f88 {
    s32 phase;
    UnkScorpiusPhaseNode_l691f88* next;
};

// A singly linked list of phases, newest first, with nodes from an allocator.
struct UnkScorpiusPhaseList_l691f88 {
    void** vtable;
    u32 count;                           // 0x8
    UnkScorpiusPhaseNode_l691f88* head;  // 0x10
    UnkScorpiusPhaseNode_l691f88* tail;  // 0x18
    base::IAllocator* allocator;         // 0x20
    u8 pad_0x28[0x70 - 0x28];

    void Clear() {
        for (UnkScorpiusPhaseNode_l691f88* node = head; node;) {
            UnkScorpiusPhaseNode_l691f88* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A link in a navigation list and the two pointers that go with it.
struct UnkScorpiusNav_l691f88 {
    void* list;
    void* field_0x8;
    void* field_0x10;

    UnkLinkList** Slot() { return reinterpret_cast<UnkLinkList**>(this); }

    void Unlink() {
        if (list) {
            fn_71002aeb9c(static_cast<UnkLinkList*>(list), Slot());
            list = nullptr;
        }
    }
    void Link(UnkLinkList* other) {
        list = other;
        fn_71002af070(other, Slot());
    }
};

struct UnkScorpiusTunables_l691f88 {
    u8 pad_0x0[0x58c];
    u32 field_0x58c;
};

struct UnkScorpiusAI_l691f88 {
    u8 pad_0x0[0x1828];
    u8 links[0x149a0 - 0x1828];                // 0x1828
    UnkScorpiusTunables_l691f88* tunables;     // 0x149a0
    u8 pad_0x149a8[0x14c2c - 0x149a8];
    f32 blend;                                 // 0x14c2c
    s32 phase;                                 // 0x14c30
    u8 pad_0x14c34[0x14c48 - 0x14c34];
    UnkScorpiusPhaseList_l691f88 history;      // 0x14c48
    u32 field_0x14cb8;
    u8 pad_0x14cbc[0x14cd0 - 0x14cbc];
    bool field_0x14cd0;
    UnkScorpiusNav_l691f88 range_link;         // 0x14cd8
    u8 pad_0x14cf0[8];
    u16 field_0x14cf8;
    u8 pad_0x14cfa[6];
    u32 field_0x14d00;
    u32 field_0x14d04;
    s32 range_phase;                           // 0x14d08
    UnkScorpiusPhaseList_l691f88 range_history;  // 0x14d10
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l691f88, blend) == 0x14c2c, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l691f88, history) == 0x14c48, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l691f88, range_link) == 0x14cd8, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l691f88, range_history) == 0x14d10, "layout");

void fn_7100691f88(UnkScorpiusAI_l691f88* self) {
    CScorpiusAIComponent* component = reinterpret_cast<CScorpiusAIComponent*>(self);
    fn_71003ad278(reinterpret_cast<UnkObject_71003ad278*>(self));
    self->history.Clear();
    self->range_history.Clear();
    self->field_0x14cb8 = 0;
    fn_71006920f8(component, 1, &self->phase, reinterpret_cast<u8*>(&self->history), false);
    f32 blend = self->phase == 3 ? 1.0f : self->phase == 2 ? 0.5f : 0.0f;
    self->blend = blend <= 0.0f ? 0.0f : blend;
    fn_71006920f8(component, 1, &self->range_phase, reinterpret_cast<u8*>(&self->range_history), false);
    self->field_0x14cf8 = 0;
    self->field_0x14cd0 = false;
    self->field_0x14d00 = self->tunables->field_0x58c;
    self->field_0x14d04 = 0;
    self->range_link.Unlink();
    self->range_link.Link(reinterpret_cast<UnkLinkList*>(self->links));
}
