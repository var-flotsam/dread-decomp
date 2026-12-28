// Unit 1134 (the track actions of CanAnimationTrackAcceptRequest): a track accepts a request by creating an
// action instance of the action's class and starting it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;

struct UnkTrack;
struct UnkAnimPlayer;
struct UnkAnimTiming;

f32 fn_7100b8dff0(const AnimTimeRef* ref, const UnkAnimPlayer* player, const UnkAnimTiming* timing);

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

void fn_7100c976e4(UnkRefObj_b257a* self, UnkArgs_b257a* args);

// A request, as fn_7101177044 fills it.
struct UnkAnimRequest;
struct UnkRequestData_l70dffc {
    void* action;
    u32 flags;             // 0x8
    ActionBlendTime time;  // 0x10
    AnimTimeRef start;     // 0x20
    s32 idx;               // 0x2c
    u32 layers;            // 0x30
};

// The action asset a request names.
struct UnkActionAsset_l70dffc {
    void* vtable;
    const CType* type;  // 0x8: the class of its instances
    s32 group;          // 0x10
    u8 pad_0x14[4];
    AnimTimeUnit blend_unit;  // 0x18
    u8 pad_0x1c[0x10];
    f32 blend_time;  // 0x2c
    u8 pad_0x30[4];
    u32 flags;    // 0x34
    CStrId name;  // 0x38
};

struct UnkActionInstance_l70dffc : UnkRefObj_b257a {
    UnkActionAsset_l70dffc* def;  // 0x10
    u8 pad_0x18[0x48];
    f32 field_0x60;
};

// A counted reference to an instance.
struct UnkInstanceRef_l70dffc {
    UnkActionInstance_l70dffc* ptr;

    UnkInstanceRef_l70dffc(UnkActionInstance_l70dffc* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkInstanceRef_l70dffc() {
        if (ptr)
            ptr->Release();
    }
    UnkInstanceRef_l70dffc& operator=(const UnkInstanceRef_l70dffc& from) {
        if (ptr != from.ptr) {
            if (from.ptr)
                ++from.ptr->ref_count;
            if (ptr)
                ptr->Release();
            ptr = from.ptr;
        }
        return *this;
    }
    UnkActionInstance_l70dffc* operator->() const { return ptr; }
};

struct UnkTrackData_l70dffc {
    void* vtable;
    u64 field_0x8;
    u8 pad_0x10[0x10];
    u64 field_0x20;
    UnkInstanceRef_l70dffc current;      // 0x28
    CStrId name;                         // 0x30
    u8 pad_0x38[0x12c];
    f32 field_0x164;
    bool field_0x168;
    u8 pad_0x169[3];
    u32 layers;  // 0x16c
};

struct UnkContext_l70dffc {
    UnkTrackData_l70dffc* track;
    u64 field_0x8;
    u64 field_0x10;
};

// What the new instance is started with.
struct UnkStartArgs_l70dffc {
    UnkRefObj_b257a* obj;
    UnkActionAsset_l70dffc* action;  // 0x8
    u32 flags;                       // 0x10
    u32 layers;                      // 0x14
    s32 idx;                         // 0x18
    ActionBlendTime time;            // 0x20
    f32 start;                       // 0x30
    bool same_group;                 // 0x34

    UnkStartArgs_l70dffc()
        : obj(nullptr), action(nullptr), flags(0), layers(base::global::timeline::AllLayers().bits) {}
    ~UnkStartArgs_l70dffc() {
        if (obj)
            obj->Release();
    }
};

void fn_7100c97324(UnkRefObj_b257a* instance, UnkContext_l70dffc* context, UnkStartArgs_l70dffc* args);

static inline UnkInstanceRef_l70dffc CreateInstance(const CType* type) {
    void* obj = nullptr;
    if (fn_710009d50c(type, fn_7100c95b30()) && type->m_construct) {
        obj = GetDefaultAllocator()->Allocate(type->m_size, 8, 5);
        if (obj)
            reinterpret_cast<void (*)(void*)>(type->m_construct)(obj);
    }
    return static_cast<UnkActionInstance_l70dffc*>(obj);
}

static inline AnimTime MakeTime(f32 value, AnimTimeUnit unit) {
    AnimTime time;
    time.value = value;
    time.unit = unit;
    return time;
}

bool fn_710070dffc(UnkTrack* track, UnkAnimRequest* anim_request) {
    auto* self = reinterpret_cast<UnkTrackData_l70dffc*>(track);
    auto* request = reinterpret_cast<UnkRequestData_l70dffc*>(anim_request);
    auto* action = static_cast<UnkActionAsset_l70dffc*>(request->action);
    if (!action)
        return false;
    UnkActionInstance_l70dffc* current = self->current.ptr;
    if (current && current->def == action && !(request->flags & 2))
        return false;

    f32 blend_time = request->time.time.value;
    AnimTimeUnit blend_unit;
    if (blend_time < 0.0f) {
        blend_time = current && (current->def->flags & 4) ? 0.0f : action->blend_time;
        blend_unit = action->blend_unit;
    } else {
        blend_unit = request->time.time.unit;
    }
    f32 start = fn_7100b8dff0(&request->start, reinterpret_cast<UnkAnimPlayer*>(current),
                              reinterpret_cast<UnkAnimTiming*>(action));
    if (self->field_0x168) {
        self->field_0x164 = 1.0f;
        self->field_0x168 = false;
    }

    bool same_group = request->start.origin != kAnimTimeAbsolute && self->current.ptr &&
                      self->current->def->group == action->group;
    bool immediate = false;
    if (request->flags & 8)
        immediate = true;
    else if (request->flags & 0x10)
        immediate = self->current.ptr && self->current->field_0x60 <= 0.0f;

    if (self->current.ptr) {
        const u64 key = self->current->def->name.data->Key();
        UnkArgs_b257a args = {nullptr, static_cast<s32>((same_group ? 2 : 0) | ((request->flags & 0x400) >> 8) |
                                                         (immediate ? 1 : 0))};
        fn_7100c976e4(self->current.ptr, &args);
        if (self->name.data->Key() != key)
            return false;
    }

    self->current = CreateInstance(static_cast<UnkActionAsset_l70dffc*>(request->action)->type);

    UnkContext_l70dffc context = {self, self->field_0x8, self->field_0x20};
    UnkStartArgs_l70dffc args;
    args.action = static_cast<UnkActionAsset_l70dffc*>(request->action);
    args.flags = request->flags;
    args.start = start;
    args.idx = request->idx;
    args.time = ActionBlendTime{kNoBoneMask, MakeTime(blend_time, blend_unit)};
    args.same_group = same_group;
    args.layers = self->layers & request->layers;
    fn_7100c97324(self->current.ptr, &context, &args);
    return true;
}
