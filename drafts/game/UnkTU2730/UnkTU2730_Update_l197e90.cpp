// Unit 2730 (tools/tu_map.py): the cutscene manager's step: copies the current camera's position, direction
// and field of view, steps the player at +0x58 (snapping the time to its frame grid when asked), then runs the
// tracked targets twice, dropping the entries whose target is gone. Names and layouts are placeholders.
#include "base/UnkLinkedList.h"
#include "game/UnkGameManager.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCutsceneManager_l19818c;
struct UnkEventSource_b0188;
void fn_710119818c(UnkCutsceneManager_l19818c* self);
void fn_7101198348(UnkEventSource_b0188* self);

void fn_7100d7b068(UnkWeakTarget* target, f32 time, bool flag);
void fn_7100d7b1c0(UnkWeakTarget* target, f32 time, bool flag);

struct UnkCameraDef_l197e90 {
    u8 pad_0x0[0x80];
    f32 fov;  // 0x80
    u8 pad_0x84[0x30];
    base::math::Vector3 dir;  // 0xb4
};

struct UnkCamera_l197e90 {
    u8 pad_0x0[0x20];
    UnkXformNode node;           // 0x20
    UnkCameraDef_l197e90* def;  // 0x130
};

struct UnkCameraHolder_l197e90 {
    u8 pad_0x0[0x40];
    UnkCamera_l197e90* camera;  // 0x40
};

struct UnkPlayer_l197e90 {
    u8 pad_0x0[0x68];
    s32 frames;  // 0x68
    u8 pad_0x6c[0xac];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0x394];
    u32 state;  // 0x4b0
    u8 pad_0x4b4[0x8];
    f32 offset;  // 0x4bc
};

void fn_710106b490(UnkPlayer_l197e90* player, f32 time);

struct UnkTargetNode_l197e90 {
    WeakHandle* handle;
    UnkTargetNode_l197e90* next;

    ~UnkTargetNode_l197e90() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

typedef base::UnkLinkedList<UnkTargetNode_l197e90> UnkTargetList_l197e90;

// Unlinks `node`, destroys and frees it, and returns the node after it (null if it is not in the list).
inline UnkTargetNode_l197e90* EraseTarget(UnkTargetList_l197e90& list, UnkTargetNode_l197e90* node) {
    UnkTargetNode_l197e90* prev = nullptr;
    UnkTargetNode_l197e90* cur = nullptr;
    UnkTargetNode_l197e90* next = list.head;
    while (next) {
        prev = cur;
        cur = next;
        next = next->next;
        if (cur == node) {
            if (prev) {
                prev->next = next;
                if (list.tail == node)
                    list.tail = prev;
            } else {
                list.head = next;
            }
            if (--list.count == 0) {
                list.head = nullptr;
                list.tail = nullptr;
            }
            node->~UnkTargetNode_l197e90();
            list.allocator->Free(node);
            break;
        }
    }
    return next;
}

struct UnkCutscene_l197e90 {
    u8 pad_0x0[0x58];
    UnkPlayer_l197e90* player;  // 0x58
    u8 pad_0x60[0x8];
    UnkTargetList_l197e90 targets;  // 0x68
    u8 pad_0x90[0x30];
    base::math::Vector3 cam_pos;  // 0xc0
    base::math::Vector3 cam_dir;  // 0xcc
    f32 cam_fov;                  // 0xd8
    u8 pad_0xdc[0xa35];
    bool snap_to_frames;  // 0xb11
};
static_assert(__builtin_offsetof(UnkCutscene_l197e90, snap_to_frames) == 0xb11, "layout");

void fn_7101197e90(UnkCutscene_l197e90* self, f32 time) {
    UnkCamera_l197e90* camera =
        static_cast<UnkCameraHolder_l197e90*>(fn_7100defcec(g_unk_7101d47310))->camera;
    self->cam_pos = fn_7100206154(&camera->node);
    self->cam_dir = camera->def->dir;
    self->cam_fov = camera->def->fov;

    if (self->snap_to_frames) {
        UnkPlayer_l197e90* player = self->player;
        s32 frame = (player->frame_time + player->offset) * player->frames + 0.5f;
        time = player->frame_time * (u32)frame - player->offset;
    }
    fn_710106b490(self->player, time);

    UnkPlayer_l197e90* player = self->player;
    if (!player)
        return;
    u32 state = player->state;
    if (state != 2 && state != 3 && state != 6)
        return;

    fn_710119818c(reinterpret_cast<UnkCutsceneManager_l19818c*>(self));
    for (UnkTargetNode_l197e90* node = self->targets.head; node;) {
        if (node->handle && node->handle->target) {
            fn_7100d7b068(node->handle->target, time, true);
            node = node->next;
        } else {
            node = EraseTarget(self->targets, node);
        }
    }
    for (UnkTargetNode_l197e90* node = self->targets.head; node;) {
        if (node->handle && node->handle->target) {
            fn_7100d7b1c0(node->handle->target, time, true);
            node = node->next;
        } else {
            node = EraseTarget(self->targets, node);
        }
    }
    fn_7101198348(reinterpret_cast<UnkEventSource_b0188*>(self));
}
