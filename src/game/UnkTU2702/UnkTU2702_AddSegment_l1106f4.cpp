// Unit 2702 (hint CAIComponent): adds a path segment from a request's start to its end at the front of the AI
// component's segment list (shifted by the head's offset when the request is relative), then extends the path
// to the request's key. Names and layouts are placeholders.
#include "base/UnkIdKindKey.h"
#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "types.h"

float sqrtf(float);

struct UnkPathSeg_ovb0146 {
    UnkIdKindKey key;
    f32 start[2];  // 0x4
    f32 end[2];    // 0xc
    f32 length;    // 0x14
    f32 dir[2];    // 0x18
};

struct UnkPathNode_ovb0146 : UnkPathSeg_ovb0146 {
    UnkPathNode_ovb0146* next;  // 0x20
};
static_assert(sizeof(UnkPathNode_ovb0146) == 0x28, "UnkPathNode_ovb0146 layout");

struct UnkPathList_ovb0146 {
    u8 pad_0x0[8];
    base::UnkLinkedList<UnkPathNode_ovb0146> body;  // 0x8
};

struct UnkPathShape_ovb0146 {
    u8 pad_0x0[0x23c];
    f32 step;  // 0x23c
};

struct UnkPathAI_ovb0146 {
    u8 pad_0x0[0x1520];
    UnkPathList_ovb0146 list;  // 0x1520
    u8 pad_0x1550[0x1610 - 0x1550];
    UnkPathShape_ovb0146* shape;  // 0x1610
};
static_assert(__builtin_offsetof(UnkPathAI_ovb0146, shape) == 0x1610, "UnkPathAI_ovb0146 layout");

struct UnkAI_l97176c;
struct UnkObject_0x100;

// The request: a segment from `start` to `end`, the key the path goes on to, and whether the segment is
// relative to the end of the current head segment.
struct UnkPathRequest_l1106f4 {
    u8 pad_0x0[4];
    f32 start[2];  // 0x4
    u8 pad_0xc[0x10];
    u8 kind;  // 0x1c
    u8 pad_0x1d;
    u16 id;  // 0x1e
    f32 end[2];  // 0x20
    u8 pad_0x28[0x18];
    bool relative;  // 0x40
};

void fn_71002874bc(void* self);

// A key not set yet (fn_71002874bc builds it).
struct UnkBlankKey_l1106f4 {
    u16 id;
    u8 kind;
    u8 pad_0x3;

    UnkBlankKey_l1106f4() { fn_71002874bc(this); }
    ~UnkBlankKey_l1106f4() { fn_71002874dc(this); }
};

struct UnkNewSeg_l1106f4 {
    UnkBlankKey_l1106f4 key;
    f32 start[2];  // 0x4
    f32 end[2];    // 0xc
    f32 length;    // 0x14
    f32 dir[2];    // 0x18
};

void fn_7101110330(UnkPathList_ovb0146* list, f32 step);
void fn_71011104c0(UnkPathAI_ovb0146* self, UnkIdKindKey* key, f32* p);

static inline void SetEnd(UnkPathNode_ovb0146* n, const f32* p) {
    n->end[0] = p[0];
    n->end[1] = p[1];
    f32 dx = p[0] - n->start[0];
    f32 dy = p[1] - n->start[1];
    n->dir[0] = dx;
    n->dir[1] = dy;
    f32 len = sqrtf(dx * dx + dy * dy);
    n->length = len;
    n->dir[0] = n->dir[0] / len;
    n->dir[1] = n->dir[1] / len;
}

void fn_71011106f4(UnkAI_l97176c* ai, UnkObject_0x100* payload) {
    UnkPathAI_ovb0146* self = reinterpret_cast<UnkPathAI_ovb0146*>(ai);
    UnkPathRequest_l1106f4* request = reinterpret_cast<UnkPathRequest_l1106f4*>(payload);
    if (!(self->shape->step > 0.0f))
        return;
    f32 start[2] = {request->start[0], request->start[1]};
    f32 end[2] = {request->end[0], request->end[1]};
    if (UnkPathNode_ovb0146* head = self->list.body.head) {
        if (request->relative) {
            f32 dx = head->end[0] - start[0];
            f32 dy = head->end[1] - start[1];
            start[0] = dx + start[0];
            start[1] = dy + start[1];
            end[0] = dx + end[0];
            end[1] = dy + end[1];
        } else if (head->key.id != 0xffff && head->key.kind != 0xff) {
            SetEnd(head, start);
        }
    }
    UnkNewSeg_l1106f4 seg;
    seg.start[0] = start[0];
    seg.start[1] = start[1];
    seg.end[0] = end[0];
    seg.end[1] = end[1];
    seg.length = 0.0f;
    seg.dir[0] = end[0] - start[0];
    seg.dir[1] = end[1] - start[1];
    f32 len = sqrtf(seg.dir[0] * seg.dir[0] + seg.dir[1] * seg.dir[1]);
    seg.length = len;
    seg.dir[0] = seg.dir[0] / len;
    seg.dir[1] = seg.dir[1] / len;
    UnkPathNode_ovb0146* n = static_cast<UnkPathNode_ovb0146*>(
        self->list.body.allocator->Allocate(sizeof(UnkPathNode_ovb0146), 8, self->list.body.flags));
    if (n) {
        n->key = reinterpret_cast<const UnkIdKindKey&>(seg.key);
        n->start[0] = seg.start[0];
        n->start[1] = seg.start[1];
        n->end[0] = seg.end[0];
        n->end[1] = seg.end[1];
        n->length = seg.length;
        n->dir[0] = seg.dir[0];
        n->dir[1] = seg.dir[1];
        n->next = nullptr;
        self->list.body.PushFront(n);
    }
    fn_7101110330(&self->list, self->shape->step);
    UnkIdKindKey key(request->id, request->kind);
    fn_71011104c0(self, &key, end);
}
