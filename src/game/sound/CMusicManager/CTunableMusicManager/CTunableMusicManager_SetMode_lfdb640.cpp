// sound::CMusicManager::CTunableMusicManager unit: switches the manager's state machine to the mode named
// by a string, unless the game manager is in one of four states.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "types.h"

u32 fn_7100deac44(char* p0);
u32 fn_7100deac64(char* p0);
u32 fn_7100fdb794(char* p0);

struct UnkMusicMachine_lfdb640 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(base::State* previous, base::State* next);  // after entering
    virtual void vf_0x28(base::State* current, base::State* next);   // after leaving

    u64 field_0x8;
    base::State* current;
    base::State* previous;
    base::UnkCountedArray<base::State*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    // The state with the id, or null.
    base::State* FindState(s32 id) {
        u8* storage = states.storage;
        // Without this the search indexes from the machine; the original walks a pointer to the states.
        asm("" : "+r"(storage));
        base::State** slot;
        return base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMusicMachine_lfdb640, pending) == 0xa4, "layout");

struct UnkModeName_lfdb640 {
    char* data;
};

// CLEANUP(steering): empty barrier: FindState's, the state search walking a pointer to the states
void fn_7100fdb640(UnkMusicMachine_lfdb640* self, const UnkModeName_lfdb640* name) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (fn_7100deabe4(manager) || fn_7100deac04(manager) ||
        (fn_7100deac44(reinterpret_cast<char*>(manager)) & 1) ||
        (fn_7100deac64(reinterpret_cast<char*>(manager)) & 1))
        return;
    u32 mode = fn_7100fdb794(name->data ? name->data : const_cast<char*>(g_empty_text));
    if (mode == 0)
        mode = 3;
    s32 id = mode;
    self->pending = id;
    if (self->busy || mode > 7)
        return;
    base::State* cur = self->current;
    if (!cur || cur->id != id) {
        if (base::State* next = self->FindState(id)) {
            if (cur) {
                cur->OnLeave(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->OnEnter(self->previous ? self->previous->id : UnkMusicMachine_lfdb640::kNoState);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = UnkMusicMachine_lfdb640::kNoState;
}
