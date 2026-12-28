// Unit 2506: per-frame update of the owner: pairs up its two object arrays, runs two member
// callbacks over the game manager, then flushes both pending release lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2506.h"
#include "types.h"

struct UnkTU2506ObjectTag;
struct UnkTU2506PendingTag;
struct UnkTU2506Owner_ld46ca0;
using UnkObjectNode_ld46ca0 = base::UnkSList<UnkTU2506ObjectTag>::Node;
struct UnkColliderSet_ld46e8c;
struct UnkColliderNode_ld46e8c;
struct UnkPendingTag_ld46e8c;

void fn_7100d46ca0(UnkTU2506Owner_ld46ca0* self, UnkObjectNode_ld46ca0** entry);
void fn_7100d46e8c(UnkColliderSet_ld46e8c* self, UnkColliderNode_ld46e8c** handle);

struct UnkTU2506World_ld4787c {
    u8 pad_0x0[0x118];
    void** sources;
    void** targets;
    u32 pairCount;
    u8 pad_0x12c[0x1c];
    base::UnkSList<UnkTU2506PendingTag> pendingObjects;
    base::UnkSList<UnkPendingTag_ld46e8c> pendingColliders;
};
static_assert(__builtin_offsetof(UnkTU2506World_ld4787c, pendingObjects) == 0x148, "layout");
static_assert(__builtin_offsetof(UnkTU2506World_ld4787c, pendingColliders) == 0x178, "layout");

struct UnkCallableBase_ld4787c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyDeallocate();
};

// A std::function-like holder of a virtual member function pointer, kept in its small buffer.
struct UnkMemberFunction_ld4787c {
    struct Callable {
        char* vtable;
        u64 offset;
        u64 adjust;
        u64 pad;
    };
    Callable buf;
    UnkCallableBase_ld4787c* target;
    u64 field_0x28;

    explicit UnkMemberFunction_ld4787c(u64 vtableOffset) {
        buf.vtable = g_unk_7101aa87e8 + 0x10;
        buf.offset = vtableOffset;
        buf.adjust = 1;
        target = reinterpret_cast<UnkCallableBase_ld4787c*>(this);
    }
    ~UnkMemberFunction_ld4787c() {
        if (reinterpret_cast<void*>(this) == reinterpret_cast<void*>(target))
            target->Destroy();
        else if (target)
            target->DestroyDeallocate();
    }
};

void fn_7100dec73c(UnkGameManager* manager, UnkMemberFunction_ld4787c&& f, bool flag, f32 dt);
void fn_7100d47a40(UnkTU2506World_ld4787c* self);

void fn_7100d4787c(UnkTU2506World_ld4787c* self, f32 dt) {
    void** target = self->targets;
    for (void** source = self->sources; source != self->sources + self->pairCount;)
        fn_7100978f18(*source++, *target++);

    fn_7100dec73c(g_unk_7101d47310, UnkMemberFunction_ld4787c(0xb0), true, dt);
    fn_7100dec73c(g_unk_7101d47310, UnkMemberFunction_ld4787c(0xb8), true, dt);
    fn_7100d47a40(self);

    for (auto* node = self->pendingObjects.head; node; node = node->next)
        fn_7100d46ca0(reinterpret_cast<UnkTU2506Owner_ld46ca0*>(self),
                      reinterpret_cast<UnkObjectNode_ld46ca0**>(node));
    self->pendingObjects.Clear();

    for (auto* node = self->pendingColliders.head; node; node = node->next)
        fn_7100d46e8c(reinterpret_cast<UnkColliderSet_ld46e8c*>(self),
                      reinterpret_cast<UnkColliderNode_ld46e8c**>(node));
    self->pendingColliders.Clear();
}
