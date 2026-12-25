// Unit 2510: registers an actor with a scenario sub-object. It keeps a weak reference to the actor in the
// first array, links the actor back to the owner and either refreshes the owner or keeps a second weak
// reference, or hands the actor to the owner's records.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2510.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

template <class Tag>
struct UnkSlotArray_d59994 {
    WeakHandle** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};
struct UnkTagA_d59994;
struct UnkTagB_d59994;
void fn_71007ed25c(UnkSlotArray_d59994<UnkTagA_d59994>* self, u32 capacity);
void fn_7100864cec(UnkSlotArray_d59994<UnkTagB_d59994>* self, u32 capacity);
bool fn_7100c77e78(void* self, UnkWeakTarget* target);
void fn_7100c782d0(void* self, UnkWeakTarget* target);

struct UnkOwner_d59994;

struct UnkActor_d59994 : UnkWeakTarget {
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
    UnkOwner_d59994* owner;  // 0x30
    s32 index;               // 0x38
    u8 pad_0x3c[0x40 - 0x3c];
    f32 x0;  // 0x40
    f32 y0;  // 0x44
    f32 x1;  // 0x48
    f32 y1;  // 0x4c
    u8 pad_0x50[0x60 - 0x50];
    bool moved;  // 0x60
};

struct UnkRecord_d59994 {
    u8 pad_0x0[8];
    u32 mask;  // 0x8
    u8 pad_0xc[0x90 - 0xc];
};

struct UnkOwner_d59994 {
    u8 pad_0x0[8];
    UnkSlotArray_d59994<UnkTagA_d59994> first;  // 0x8
    u8 pad_0x30[0x58 - 0x30];
    bool track_motion;  // 0x58
    u8 pad_0x59[0x88 - 0x59];
    bool dirty;  // 0x88
    u8 pad_0x89[0x90 - 0x89];
    UnkSlotArray_d59994<UnkTagB_d59994> second;  // 0x90
    u32 record_count;  // 0xb8
    UnkRecord_d59994 records[1];  // 0xbc
};
static_assert(__builtin_offsetof(UnkOwner_d59994, second) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkOwner_d59994, records) == 0xbc, "layout");

// A counted reference to a weak handle, held for the length of a scope.
struct UnkHeldWeakRef_d59994 {
    WeakHandle* handle;

    explicit UnkHeldWeakRef_d59994(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldWeakRef_d59994() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

template <class Tag, void (*Reserve)(UnkSlotArray_d59994<Tag>*, u32)>
static inline void Append(UnkSlotArray_d59994<Tag>* self, WeakHandle* value) {
    u32 n = self->count;
    u32 c = self->capacity;
    if (c <= n && self->step != 0)
        c = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    Reserve(self, c);
    WeakHandle** slot = &self->data[self->count];
    *slot = nullptr;
    if (value) {
        ++value->ref_count;
        if (WeakHandle* old = *slot) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        *slot = value;
    }
    ++self->count;
}

void fn_7100d59994(UnkOwner_d59994* self, UnkActor_d59994* actor) {
    {
        UnkHeldWeakRef_d59994 ref(GetWeakHandle(actor));
        Append<UnkTagA_d59994, fn_71007ed25c>(&self->first, ref.handle);
    }
    if (!actor->linked) {
        actor->owner = self;
        actor->index = 0;
        UnkRecord_d59994* rec = self->records;
        for (u32 i = 0; i < self->record_count; ++i, ++rec) {
            if (rec->mask & actor->vf_0x58()) {
                if (!fn_7100c77e78(rec, actor))
                    fn_7100c782d0(rec, actor);
            }
        }
        return;
    }
    actor->owner = self;
    actor->index = self->second.count;
    self->dirty = true;
    if (self->track_motion) {
        if (actor->moved)
            actor->vf_0x98();
        f32 dy = actor->y1 - actor->y0;
        f32 dx = actor->x1 - actor->x0;
        if (dx * dx + dy * dy > 0.001f) {
            fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(self));
            return;
        }
    }
    UnkHeldWeakRef_d59994 ref(GetWeakHandle(actor));
    Append<UnkTagB_d59994, fn_7100864cec>(&self->second, ref.handle);
}
