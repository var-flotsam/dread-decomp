// Unit 2206 (CActionInstance): restarts an action instance: clears and re-dispatches its two event sets,
// fires the definition's entries the instance's mask allows and hands the instance to its owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEventDispatch;
struct UnkEventDispatchA1;

void fn_7100068b40(UnkEventDispatchA1* self);
void fn_7100068bec(UnkEventDispatch* self, bool exclusive);
char* fn_7100c79950(u32 p0, char* p1);

struct UnkActionEntry_lc976e4 {
    u32 id;
    u32 bit;  // 0x4
    u8 pad_0x8[0x58];
};

struct UnkActionDef {
    u8 pad_0x0[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18[0xc];
    s32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x16c];
    UnkActionEntry_lc976e4* entries;  // 0x198
    u32 entry_count;          // 0x1a0
};
static_assert(__builtin_offsetof(UnkActionDef, entries) == 0x198, "");

struct UnkRefObj_b257a {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void Release() {
        if (--ref_count == 0)
            vf_0x10();
    }
};

struct UnkArgs_b257a {
    UnkRefObj_b257a* obj;
    s32 value;
    ~UnkArgs_b257a() {
        if (obj)
            obj->Release();
    }
};

// The arguments' flag at 0xc sits in the tail padding of the base.
struct UnkActionArgs : UnkArgs_b257a {
    bool finished;  // 0xc
};

struct UnkActionInstance : UnkRefObj_b257a {
    UnkActionDef* def;  // 0x10
    u64 field_0x18;
    void* field_0x20;
    u8 pad_0x28[0x8];
    u8 events_a[0x8];  // 0x30
    u64 field_0x38;
    u64 field_0x40;
    u8 pad_0x48[0x1c];
    f32 time;  // 0x64
    u8 pad_0x68[0x8];
    u32 mask;  // 0x70
    u8 pad_0x74[0x4];
    u8 events_b[0x8];  // 0x78
    u64 field_0x80;
    u8 pad_0x88[0x20];
    s32 field_0xa8;
};

struct UnkEntryCall {
    UnkActionEntry_lc976e4* entry;
    f32 priority;
    u64 field_0x10;
    u32 field_0x18;
};

void fn_710070da74(void* owner, UnkArgs_b257a* args);

void fn_7100c976e4(UnkRefObj_b257a* instance, UnkArgs_b257a* base_args) {
    UnkActionInstance* self = static_cast<UnkActionInstance*>(instance);
    UnkActionArgs* args = static_cast<UnkActionArgs*>(base_args);
    UnkActionDef* def = self->def;
    bool finished = def->field_0x10 == 0 && def->field_0x14 != 1 && self->time >= def->field_0x28 &&
                    self->field_0xa8 == 0;
    args->finished = finished;
    if (!finished) {
        fn_7100068b40((UnkEventDispatchA1*)self->events_b);
        fn_7100068b40((UnkEventDispatchA1*)self->events_a);
    }
    bool exclusive = (args->value & 6) == 2;
    fn_7100068bec((UnkEventDispatch*)self->events_b, exclusive);
    fn_7100068bec((UnkEventDispatch*)self->events_a, exclusive);
    self->field_0x80 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;

    UnkActionDef* d = self->def;
    UnkActionEntry_lc976e4* end = d->entries + d->entry_count;
    f32 priority = d->field_0x24 + 2.0f;
    for (UnkActionEntry_lc976e4* e = d->entries; e != end; ++e) {
        u32 bit = 1u << e->bit;
        if (self->mask & bit) {
            UnkEntryCall call;
            call.field_0x18 = 0;
            call.field_0x10 = self->field_0x18;
            call.entry = e;
            call.priority = priority;
            fn_7100c79950(e->id, (char*)&call);
        }
    }

    if (args->obj != self) {
        self->ref_count++;
        if (args->obj)
            args->obj->Release();
        args->obj = self;
    }
    fn_710070da74(self->field_0x20, args);
}
