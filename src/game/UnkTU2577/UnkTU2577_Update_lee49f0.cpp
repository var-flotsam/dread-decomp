// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee49f0 steps the sub-area change, then, while no
// change runs, switches to the sub-area whose id is pending (or forgets the pending ids) and handles one queued
// request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "types.h"

using base::global::CStrId;

struct CSubAreaManager;
struct UnkSubArea;
struct UnkRecB_b189;
struct UnkObjMgrB_b189;
struct UnkScreenFadeState_b48a3;

// The unit's tunable (g_tunable_sub_area_manager), as far as read here.
struct UnkTunableView_lee49f0 {
    u8 pad_0x0[0x2c];
    bool field_0x2c;
};

void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);
void fn_7100ee5588(CSubAreaManager* self);

struct UnkReqFlags_lee49f0 {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
};

// A queued request: an id and three flags.
struct UnkReq_lee49f0 {
    CStrId id;
    UnkReqFlags_lee49f0 flags;
};

struct UnkMgr_lee49f0 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
    u8 pad_0x114[0x2dc];
    UnkSubArea* field_0x3f0;
    u8 pad_0x3f8[0x20];
    UnkReq_lee49f0* read;  // 0x418
    UnkReq_lee49f0* write;
    u64 count;
    UnkReq_lee49f0 storage[64];
    u8 pad_0x830[0x188];
    bool field_0x9b8;
    CStrId field_0x9c0;
    CStrId field_0x9c8;
    CStrId field_0x9d0;
};
static_assert(__builtin_offsetof(UnkMgr_lee49f0, read) == 0x418, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee49f0, storage) == 0x430, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee49f0, field_0x9b8) == 0x9b8, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee49f0, field_0x9d0) == 0x9d0, "layout");

// An id moved out of another, which is left empty. Released as a CStrId.
struct UnkMovedId_lee49f0 : base::global::StrIdBase {
    explicit UnkMovedId_lee49f0(CStrId& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkMovedId_lee49f0() { static_cast<CStrId*>(static_cast<StrIdBase*>(this))->~CStrId(); }
};

// A request taken off the queue.
struct UnkPopped_lee49f0 {
    UnkMovedId_lee49f0 id;
    UnkReqFlags_lee49f0 flags;

    explicit UnkPopped_lee49f0(UnkReq_lee49f0& r) : id(r.id), flags(r.flags) {}
};

void fn_7100ee49f0(void* object, f32 dt) {
    UnkMgr_lee49f0* self = static_cast<UnkMgr_lee49f0*>(object);
    CSubAreaManager* manager = reinterpret_cast<CSubAreaManager*>(self);
    fn_7100ee4d34(manager, dt);
    if (self->field_0x110 == 0) {
        if (self->field_0x9c0.data == &g_string_pool->empty) {
            if (self->field_0x9c8.data != self->field_0x9c0.data) {
                self->field_0x9b8 = false;
                self->field_0x9d0.Reset();
                self->field_0x9c8.Reset();
            }
        } else {
            self->field_0x9d0 = self->field_0x9c0;
            UnkSubArea* area = reinterpret_cast<UnkSubArea*>(
                fn_7100ee2d84(reinterpret_cast<UnkObjMgrB_b189*>(self), &self->field_0x9c0));
            if (area && area != self->field_0x3f0)
                CSubAreaManager_SetCurrentSubArea(manager, area, true, false);
            self->field_0x9b8 = true;
            self->field_0x9c0.Reset();
            if (fn_7101053a0c(g_unk_7101d47310->field_0x1040) ||
                fn_7101053a1c(reinterpret_cast<UnkScreenFadeState_b48a3*>(g_unk_7101d47310->field_0x1040), 0.0f))
                fn_71010e46cc(fn_7100defcec(g_unk_7101d47310), true);
        }
        if (self->count != 0) {
            UnkPopped_lee49f0 request(*self->read);
            self->read->id.~CStrId();
            UnkReq_lee49f0* next = self->read + 1;
            self->read = next == self->storage + 64 ? self->storage : next;
            --self->count;
            const UnkPoppedRequest* popped = reinterpret_cast<const UnkPoppedRequest*>(&request);
            if (request.flags.field_0x0)
                fn_7100ee4550(manager, popped, request.flags.field_0x1 != 0, request.flags.field_0x2 != 0);
            else
                fn_7100ee4704(manager, popped, request.flags.field_0x1 != 0, request.flags.field_0x2 != 0);
        }
    }
    if (reinterpret_cast<const UnkTunableView_lee49f0&>(g_tunable_sub_area_manager).field_0x2c)
        fn_7100ee5588(manager);
}
