// CAIManager::CTunableAIManager's unit (tools/tu_map.py): forgets `target` everywhere the AI manager keeps it
// (the held handle, its own list and the member lists that track targets).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkActor;
struct UnkVulkranAttackTargets_l6de940;
struct UnkTargetHolder_6bd128;
struct UnkAITargetSet_l63a43c;

void fn_71006de940(UnkVulkranAttackTargets_l6de940* self, UnkWeakTarget* target);
void fn_71006bd128(UnkTargetHolder_6bd128* self, UnkWeakTarget* target);
void fn_71006a21dc(char* self, UnkWeakTarget* target);
void fn_710063a43c(UnkAITargetSet_l63a43c* self, UnkWeakTarget* target);

struct UnkAITargetNode_lda9f60 {
    UnkWeakTarget* value;
    UnkAITargetNode_lda9f60* next;
};

struct UnkAITargetList_lda9f60 : base::UnkVtableList<UnkAITargetNode_lda9f60> {
    void Remove(UnkWeakTarget* target) {
        UnkAITargetNode_lda9f60* node = head;
        for (; node; node = node->next) {
            if (node->value == target)
                break;
        }
        if (!node)
            return;
        UnkAITargetNode_lda9f60* prev = nullptr;
        UnkAITargetNode_lda9f60* cur = head;
        UnkAITargetNode_lda9f60* next;
        UnkAITargetNode_lda9f60* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
        if (prev) {
            prev->next = next;
            if (tail == node)
                tail = prev;
        } else {
            head = next;
        }
        if (--count == 0) {
            head = nullptr;
            tail = nullptr;
        }
        allocator->Free(node);
    }
};

struct UnkAIManager_lda9f60 {
    WeakHandle* current;
    u8 pad_0x8[0x8];
    UnkAITargetList_lda9f60 targets;
    u8 pad_0x48[0x70 - sizeof(UnkAITargetList_lda9f60)];
    u8 set_0x80[0x2e8];
    u8 targets_0x368[0x88];
    u8 holder_0x3f0[0x80];
    u8 holder_0x470[0x170];
    char list_0x5e0[1];
};
static_assert(__builtin_offsetof(UnkAIManager_lda9f60, targets) == 0x10, "targets");
static_assert(__builtin_offsetof(UnkAIManager_lda9f60, set_0x80) == 0x80, "set_0x80");

void fn_7100daa2ac(UnkAIManager_lda9f60* self, bool flag);

// The manager's layout as this function sees it (game/UnkManager_71726af468.h leaves +0x0..+0x80 as padding).
void fn_7100da9f60(UnkManager_71726af468* manager, UnkActor* actor) {
    UnkAIManager_lda9f60* self = reinterpret_cast<UnkAIManager_lda9f60*>(manager);
    UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(actor);
    WeakHandle* current = self->current;
    if ((current ? current->target : nullptr) == target) {
        fn_7100daa2ac(self, false);
        ResetRef(&self->current);
    }
    self->targets.Remove(target);
    fn_710063a43c(reinterpret_cast<UnkAITargetSet_l63a43c*>(self->set_0x80), target);
    fn_71006de940(reinterpret_cast<UnkVulkranAttackTargets_l6de940*>(self->targets_0x368), target);
    fn_71006bd128(reinterpret_cast<UnkTargetHolder_6bd128*>(self->holder_0x3f0), target);
    fn_71006bd128(reinterpret_cast<UnkTargetHolder_6bd128*>(self->holder_0x470), target);
    fn_71006a21dc(self->list_0x5e0, target);
}
