// Unit 2510: registers an actor with the tracker. It keeps a weak reference to the actor, links the
// actor back to the tracker and either refreshes the tracker or keeps a second weak reference, or
// hands the actor to the tracker's records.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCollisionComponent.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2510.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

template <class Tag>
struct UnkSlotArray {
    UnkRefPtr* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};
struct UnkTag_71007ed25c;
struct UnkTag_7100864cec;
struct UnkRefPtr;
void fn_71007ed25c(UnkSlotArray<UnkTag_71007ed25c>* self, u32 capacity);

// fn_7100864cec reserves the CRntVector of handles that linked_actors is laid out as.
static inline void ReserveLinked(UnkSlotArray<UnkTag_7100864cec>* self, u32 capacity) {
    fn_7100864cec(reinterpret_cast<base::global::CRntVector<WeakHandle*>*>(self), capacity);
}

struct UnkHandleList_c782d0;

struct UnkActor_ld59994 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();

    u8 pad_0x8[0x28 - 0x8];
    bool linked;  // 0x28
    u8 pad_0x29[0x30 - 0x29];
    UnkTracker_71008618cc* owner;  // 0x30
    u32 index;                     // 0x38
    u8 pad_0x3c[0x40 - 0x3c];
    f32 x0;  // 0x40
    f32 y0;  // 0x44
    f32 x1;  // 0x48
    f32 y1;  // 0x4c
    u8 pad_0x50[0x60 - 0x50];
    bool moved;  // 0x60

    void Link(UnkTracker_71008618cc* tracker, u32 slot) {
        owner = tracker;
        index = slot;
    }
};

struct UnkTrackedGroup_ld59994 {
    u8 pad_0x0[8];
    u32 mask;  // 0x8
    u8 pad_0xc[0x90 - 0xc];
};

struct UnkTrackedGroups_ld59994 {
    u32 count;
    u8 storage[16 * sizeof(UnkTrackedGroup_ld59994)];

    UnkTrackedGroup_ld59994* begin() { return reinterpret_cast<UnkTrackedGroup_ld59994*>(storage); }
    UnkTrackedGroup_ld59994* end() { return begin() + count; }
};

struct UnkTracker_71008618cc {
    u8 pad_0x0[8];
    UnkSlotArray<UnkTag_71007ed25c> actors;  // 0x8
    u8 pad_0x30[0x58 - 0x30];
    bool track_motion;  // 0x58
    u8 pad_0x59[0x88 - 0x59];
    bool dirty;  // 0x88
    u8 pad_0x89[0x90 - 0x89];
    UnkSlotArray<UnkTag_7100864cec> linked_actors;  // 0x90
    UnkTrackedGroups_ld59994 groups;                // 0xb8
};
static_assert(__builtin_offsetof(UnkTracker_71008618cc, linked_actors) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkTracker_71008618cc, groups) == 0xb8, "layout");

// A counted reference to a weak handle, held for the length of a scope.
struct UnkHeldRef_ld59994 {
    WeakHandle* handle;

    explicit UnkHeldRef_ld59994(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_ld59994() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

template <class Tag, void (*Reserve)(UnkSlotArray<Tag>*, u32)>
static inline void Append(UnkSlotArray<Tag>* self, const UnkHeldRef_ld59994& value) {
    u32 n = self->count;
    u32 c = self->capacity;
    if (c <= n && self->step != 0)
        c = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    Reserve(self, c);
    WeakHandle** slot = reinterpret_cast<WeakHandle**>(self->data) + self->count;
    *slot = nullptr;
    AssignRef(slot, value.handle);
    ++self->count;
}

void fn_7100d59994(UnkTracker_71008618cc* self, base::reflection::ReflectedObject* object) {
    UnkActor_ld59994* actor = reinterpret_cast<UnkActor_ld59994*>(object);
    Append<UnkTag_71007ed25c, fn_71007ed25c>(&self->actors, UnkHeldRef_ld59994(GetWeakHandle(actor)));
    if (actor->linked) {
        actor->Link(self, self->linked_actors.count);
        self->dirty = true;
        if (self->track_motion) {
            if (actor->moved)
                actor->vf_0x98();
            f32 dx = actor->x1 - actor->x0;
            f32 dy = actor->y1 - actor->y0;
            if (dx * dx + dy * dy > 0.001f) {
                fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(self));
                return;
            }
        }
        Append<UnkTag_7100864cec, ReserveLinked>(&self->linked_actors, UnkHeldRef_ld59994(GetWeakHandle(actor)));
    } else {
        actor->Link(self, 0);
        for (UnkTrackedGroup_ld59994& group : self->groups) {
            if (actor->vf_0x58() & group.mask) {
                UnkHandleList_c782d0* list = reinterpret_cast<UnkHandleList_c782d0*>(&group);
                if (!fn_7100c77e78(list, actor))
                    fn_7100c782d0(list, actor);
            }
        }
    }
}
