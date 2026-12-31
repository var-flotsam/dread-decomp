// build-flags: debug-info
// The system start-up and shutdown that nnMain's main loop (fn_7100132d30) and its shutdown
// (fn_7100132e90) run around the game. fn_71001325d0 initialises the SDK heap over 32 MB of the
// .bss and hands it to the graphics driver with 8 MB of memory, mounts the RomFS as "rom" over a
// cache from the engine's allocator (aborting if the mount fails), opens the preselected user and
// keeps its id, makes a session UUID, and sets up nn::oe (both change notifications, the
// performance configuration, the operation mode) and nn::time. fn_7100132730 undoes it in reverse.
//
// The SDK calls are declared here in the form the imports carry (their mangled names): lib/nnsdk
// lacks several of them and the port's runtime defines the same names (port/runtime/include/nn/).
// Results are taken as s32, which is how they come back in w0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CRntVector.h"
#include "base/math/UnkProjected2D.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU107.h"
#include "game/UnkTU110.h"
#include "game/malloc.h"
#include "types.h"

namespace nn {
class Result;

namespace account {
struct Uid;
struct UserHandle;
void Initialize();
bool TryOpenPreselectedUser(UserHandle* out);
s32 GetUserId(Uid* out, const UserHandle& user);
void CloseUser(const UserHandle& user);
}  // namespace account

namespace diag::detail {
[[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, s32 line,
                            const Result* result, const char* format, ...);
}  // namespace diag::detail

namespace fs {
void SetAllocator(void* (*allocate)(u64 size), void (*deallocate)(void* pointer, u64 size));
s32 QueryMountRomCacheSize(u64* out_size);
s32 MountRom(const char* name, void* cache, u64 cache_size);
void Unmount(const char* name);
}  // namespace fs

namespace mem {
class StandardAllocator {
public:
    void Initialize(void* address, u64 size);
    void Finalize();
};
}  // namespace mem

namespace oe {
enum PerformanceMode : s32 {};
void Initialize();
void SetOperationModeChangedNotificationEnabled(bool enabled);
void SetPerformanceModeChangedNotificationEnabled(bool enabled);
void SetPerformanceConfiguration(PerformanceMode mode, s32 configuration);
s32 GetOperationMode();
void EnterExitRequestHandlingSection();
void LeaveExitRequestHandlingSection();
}  // namespace oe

namespace time {
void Initialize();
void Finalize();
}  // namespace time

namespace util {
struct Uuid {
    u64 words[2];
};
Uuid GenerateUuid();
}  // namespace util
}  // namespace nn

namespace nv {
void SetGraphicsAllocator(void* (*allocate)(u64 size, u64 alignment, void* user),
                          void (*free)(void* pointer, void* user),
                          void* (*reallocate)(void* pointer, u64 size, void* user), void* user);
void InitializeGraphics(void* memory, u64 size);
void FinalizeGraphics();
}  // namespace nv

// The SDK heap (constructed by the unit's initialiser fn_7100132b80) and what it manages.
extern u8 g_unk_7108b70000[];  // the heap's 32 MB
extern u8 g_unk_710ab71000[];  // the graphics driver's 8 MB
extern u64 g_unk_710b371018;   // the RomFS cache's size
extern void* g_unk_710b371020;  // the RomFS cache
extern nn::account::UserHandle g_unk_710b371040;
extern nn::util::Uuid g_unk_710b371058;  // the session id
extern u8 g_unk_710b37106c;

// The graphics allocator's callbacks (the heap as `user`) and nn::fs's allocator: this unit's own
// (their addresses are taken PC-relatively, not through the GOT).
void* fn_71001322b0(u64 size, u64 alignment, void* user) __attribute__((visibility("hidden")));
void fn_71001322d0(void* pointer, void* user) __attribute__((visibility("hidden")));
void* fn_71001322e0(void* pointer, u64 size, void* user) __attribute__((visibility("hidden")));
void* fn_7100132b20(u64 size) __attribute__((visibility("hidden")));
void fn_7100132b54(void* pointer, u64 size) __attribute__((visibility("hidden")));

namespace nn::os {
// What QueryMemoryInfo reports; the game reads the first two sizes.
struct MemoryInfo {
    u64 total_available_memory_size;
    u64 total_used_memory_size;
    u8 rest[0x28];
};
void QueryMemoryInfo(MemoryInfo* info);
s32 SetMemoryHeapSize(u64 size);
s32 AllocateMemoryBlock(u64* address, u64 size);
}  // namespace nn::os

// The memory heap's block (reached through the GOT).
extern u64 g_unk_7108b6fed0;

// The SDK calls this before the static initialisers: the memory heap takes everything the
// application has not used (in 2 MB units), and its first 0x4e700000 bytes become the default
// allocator (fn_7100083870, include/base/UnkDefaultAllocator.h).
extern "C" void nninitStartup() {
    nn::os::MemoryInfo info;
    nn::os::QueryMemoryInfo(&info);
    static u64 s_available = info.total_available_memory_size;
    static u64 s_used = info.total_used_memory_size;
    const u64 size = (s_available - s_used) & ~0x1FFFFFull;
    nn::os::SetMemoryHeapSize(size);
    nn::os::AllocateMemoryBlock(&g_unk_7108b6fed0, size);
    InitDefaultAllocator(reinterpret_cast<void*>(g_unk_7108b6fed0), 0x4e700000);
}

void fn_71001325d0() {
    g_unk_710ab70000.Initialize(g_unk_7108b70000, 0x2000000);
    nv::SetGraphicsAllocator(fn_71001322b0, fn_71001322d0, fn_71001322e0, &g_unk_710ab70000);
    nv::InitializeGraphics(g_unk_710ab71000, 0x800000);
    nn::fs::SetAllocator(fn_7100132b20, fn_7100132b54);
    nn::fs::QueryMountRomCacheSize(&g_unk_710b371018);
    void* cache = AllocateArray(g_unk_710b371018, 0x16);
    g_unk_710b371020 = cache;
    if (cache) {
        alignas(8) s32 result = nn::fs::MountRom("rom", cache, g_unk_710b371018);
        if (result != 0)
            nn::diag::detail::AbortImpl("", "", "", 0, reinterpret_cast<const nn::Result*>(&result), "");
    }
    nn::oe::EnterExitRequestHandlingSection();
    nn::account::Initialize();
    if (nn::account::TryOpenPreselectedUser(&g_unk_710b371040))
        nn::account::GetUserId(reinterpret_cast<nn::account::Uid*>(g_unk_710b371030), g_unk_710b371040);
    g_unk_710b371058 = nn::util::GenerateUuid();
    nn::oe::Initialize();
    nn::oe::SetOperationModeChangedNotificationEnabled(true);
    nn::oe::SetPerformanceModeChangedNotificationEnabled(true);
    nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode(0), 0x20003);
    g_unk_710b37106c = 0;
    g_unk_710b371068 = nn::oe::GetOperationMode();
    nn::time::Initialize();
}

void fn_7100132730() {
    nn::time::Finalize();
    if (g_unk_710b371030[0] || g_unk_710b371030[1]) {
        nn::account::CloseUser(g_unk_710b371040);
        g_unk_710b371030[0] = 0;
        g_unk_710b371030[1] = 0;
    }
    if (g_unk_710b371058.words[1] || g_unk_710b371058.words[0])
        g_unk_710b371058 = nn::util::Uuid{};
    nv::FinalizeGraphics();
    g_unk_710ab70000.Finalize();
    nn::oe::LeaveExitRequestHandlingSection();
    nn::fs::Unmount("rom");
}

// ---------------------------------------------------------------------------------------------
// The same unit's 2D collision tests (the unit starts with the segment helpers of
// src/game/malloc/fn_7100125c64.cpp and its neighbours; src/game/UnkCollisionContacts.cpp calls them):
// a moving circle against a box and back (fn_710012deb0, fn_710012e5c0), a segment against an
// oriented box (fn_7100127bb0, fn_710012bb00, fn_710012d960), an oriented box's edges against a
// path set (fn_710012c580), and a polygon's corner angles (fn_71001306b0).

#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "engine/UnkCapsule2D.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCircle2D {
    UnkVec2Result center;
    f32 radius;
    UnkCircle2D(const UnkVec2Result& c, f32 r) : center(c), radius(r) {}
};

// A moving point: where it starts, where it ends and the step between them.
struct UnkSweep2D {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;
    UnkSweep2D() : start(0.0f, 0.0f), end(0.0f, 0.0f), delta(0.0f, 0.0f) {}
    UnkSweep2D(UnkVec2Result s, UnkVec2Result d)
        : start(s), end(d.x + s.x, d.y + s.y), delta(end.x - start.x, end.y - start.y) {}
    UnkSweep2D(const CVector2D& s, const CVector2D& e)
        : start(s.x, s.y), end(e.x, e.y), delta(end.x - start.x, end.y - start.y) {}
    UnkSweep2D& operator=(const UnkSweep2D& other) asm("fn_71001259f4");
};

// The segment's copy assignment (start, end and the cached length).
// The moving point against a segment; against a circle (fn_710012c840, `mode` 2 at the corners).

static inline CVector2D UnkVec(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

static inline CVector2D operator+(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec(a.x + b.x, a.y + b.y);
}

static inline CVector2D operator-(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec(a.x - b.x, a.y - b.y);
}

static inline void UnkAssign(UnkSegment2D* dst, const UnkSegment2D& src) {
    fn_7100125b44(dst, &src);
}

static inline bool UnkHitCircle(const UnkSweep2D* sweep, const UnkCircle2D& c, UnkContact2D* out) {
    return fn_710012c840(sweep, &c, out, 2);
}

// Whether normal_b's direction lies in [lo, hi].
static inline bool UnkAngleIn(const UnkContact2D* out, f32 lo, f32 hi) {
    f32 angle = atan2f(out->normal_b.y, out->normal_b.x);
    return angle >= lo && angle <= hi;
}

static inline f32 UnkSign(f32 v) {
    return (f32)((s32)(v > 0.0f) - (s32)(v < 0.0f));
}

static inline void UnkSetPointInPlane(UnkContact2D* out, UnkVec2Result p) {
    out->point.x = p.x;
    out->point.y = p.y;
    out->point.z = 0.0f;
    out->flags |= 8;
}

// The unit vector along the axis `v` is nearer to, on `v`'s side.
static inline UnkVec2Result UnkSnapToAxis(const CVector3D& v) {
    if (fabsf(v.x) > fabsf(v.y))
        return UnkVec2Result(UnkSign(v.x), 0.0f);
    return UnkVec2Result(0.0f, UnkSign(v.y));
}

// A circle moving by `delta` against a box: the four edges pushed out by the radius first (left,
// top, right, bottom), then the four corners, each corner only for the quarter of directions it
// faces. On an edge hit the contact's point is moved back onto the edge and normal_a is the
// reverse of normal_b; on a corner hit the point is the corner and normal_b snaps to an axis.
bool fn_710012deb0(const UnkCircle2D* circle, const UnkVec2Result* delta, const UnkBox2D* box,
                   UnkContact2D* out) {
    UnkVec2Result center = circle->center;
    f32 r = circle->radius;
    UnkSweep2D sweep(center, *delta);
    UnkSegment2D edge(box->Corner(0) - UnkVec2Result(r, 0.0f),
                      box->Corner(1) - UnkVec2Result(r, 0.0f));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        out->SetPoint(CVector3D{r + out->point.x, out->point.y, out->point.z});
        out->SetNormalA(-out->normal_b);
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(UnkVec2Result(0.0f, r) + box->Corner(1),
                                  UnkVec2Result(0.0f, r) + box->Corner(2)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        out->SetPoint(CVector3D{out->point.x, out->point.y - r, out->point.z});
        out->SetNormalA(-out->normal_b);
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(UnkVec2Result(r, 0.0f) + box->Corner(2),
                                  UnkVec2Result(r, 0.0f) + box->Corner(3)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        out->SetPoint(CVector3D{out->point.x - r, out->point.y, out->point.z});
        out->SetNormalA(-out->normal_b);
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(box->Corner(3) - UnkVec2Result(0.0f, r),
                                  box->Corner(0) - UnkVec2Result(0.0f, r)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        out->SetPoint(CVector3D{out->point.x, r + out->point.y, out->point.z});
        out->SetNormalA(-out->normal_b);
        return true;
    }

    const f32 kPi = 3.1415927f;
    const f32 kHalfPi = 1.5707964f;
    if (UnkHitCircle(&sweep, UnkCircle2D(box->Corner(0), r), out) &&
        UnkAngleIn(out, -kPi, -kHalfPi)) {
        UnkSetPointInPlane(out, box->Corner(0));
    } else if (UnkHitCircle(&sweep, UnkCircle2D(box->Corner(3), r), out) &&
               UnkAngleIn(out, -kHalfPi, 0.0f)) {
        UnkSetPointInPlane(out, box->Corner(3));
    } else if (UnkHitCircle(&sweep, UnkCircle2D(box->Corner(2), r), out) &&
               UnkAngleIn(out, 0.0f, kHalfPi)) {
        UnkSetPointInPlane(out, box->Corner(2));
    } else if (UnkHitCircle(&sweep, UnkCircle2D(box->Corner(1), r), out) &&
               UnkAngleIn(out, kHalfPi, kPi)) {
        UnkSetPointInPlane(out, box->Corner(1));
    } else {
        return false;
    }
    const UnkVec2Result axis = UnkSnapToAxis(out->normal_b);
    out->normal_b.x = axis.x;
    out->normal_b.y = axis.y;
    out->flags |= 0x10;
    return true;
}

// An oriented box: its centre, its two unit axes and its full size along them.
struct UnkOrientedBox2D {
    CVector2D center;
    CVector2D axis_x;
    CVector2D axis_y;
    CVector2D size;
    f32 field_0x20;  // the rotation is the sum of these two angles
    f32 field_0x24;
    // A vector in the box's frame: its dot products with the two axes.
    UnkVec2Result ToLocal(const CVector2D& v) const asm("fn_71001106cc");
    // A vector of the box's frame back in the world's: rotated by the box's angle.
    UnkVec2Result ToWorld(const CVector2D& v) const asm("fn_71001106f8");

    // A segment in the box's frame, as a moving point from its start to its end.
    UnkSweep2D ToLocal(const UnkSegment2D& seg) const {
        UnkSweep2D r;
        f32 mx = (seg.end.x + seg.start.x) * 0.5f;
        f32 my = (seg.end.y + seg.start.y) * 0.5f;
        CVector2D d = UnkVec(seg.end.x - seg.start.x, seg.end.y - seg.start.y);
        CVector2D rel = UnkVec(mx - center.x, my - center.y);
        UnkVec2Result mid = ToLocal(rel);
        UnkVec2Result dir = ToLocal(d);
        f32 hx = dir.x * 0.5f;
        f32 hy = dir.y * 0.5f;
        r = UnkSweep2D(UnkVec(mid.x - hx, mid.y - hy), UnkVec(hx + mid.x, hy + mid.y));
        return r;
    }
    // The same as a segment.
    UnkSegment2D ToLocalSegment(const UnkSegment2D& seg) const;
};

// A list of contacts, filled by the tests that can report several.
struct UnkContactList2D {
    u32 count;
    UnkContact2D items[1];  // the real capacity is unknown

    // The contact at `index`; the contacts up to it are zeroed and counted when it lies past the count.
    UnkContact2D& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            for (u32 i = count; i < size; ++i)
                new (&items[i]) UnkContact2D{};
            count = size;
        }
        return items[index];
    }
};

// The unit vector along (x, y), or (x, y) itself when it is zero.
static inline void UnkNormalize(f32& x, f32& y) {
    f32 len = sqrtf(x * x + y * y);
    if (len != 0.0f) {
        x = x / len;
        y = y / len;
    }
}

// The contact where the segment, at `t` along `direction`, crosses the box's outline.
static inline UnkContact2D UnkCrossingAt(const UnkOrientedBox2D* box, const UnkSegment2D* seg,
                                         const CVector2D& direction, const UnkVec2Result& normal, f32 t) {
    CVector2D point = seg->start + direction * t;
    CVector2D outward = point - box->center;
    Normalize(outward);
    return UnkContact2D{
        {point.x, point.y, 0.0f}, {outward.x, outward.y, 0.0f}, {normal.x, normal.y, 0.0f}, t, 0x238};
}

static inline bool UnkIsBetween(f32 v, f32 low, f32 high) {
    return v >= low && v <= high;
}

// A segment against an oriented box: the segment is taken into the box's frame and clipped
// against its slabs. Each end of the clipped part that lies on the segment adds a contact (the
// point, the direction from the box's centre, the segment's normal and the parameter). With no
// crossing and `inside` set, a segment that starts inside the box gives one contact at its
// middle (the first one, added if the list is empty). Degenerate segments never hit. Returns
// whether the list holds any contact.
bool fn_7100127bb0(const UnkOrientedBox2D* box, const UnkSegment2D* seg, UnkContactList2D* list,
                   bool inside) {
    if (seg->start.x - g_unk_7101647774 <= seg->end.x && seg->start.x + g_unk_7101647774 >= seg->end.x &&
        seg->start.y - g_unk_7101647774 <= seg->end.y && seg->start.y + g_unk_7101647774 >= seg->end.y)
        return false;
    // The segment in the box's frame: its middle and its direction.
    f32 middle_x = (seg->end.x + seg->start.x) * 0.5f;
    f32 middle_y = (seg->end.y + seg->start.y) * 0.5f;
    CVector2D direction = UnkVec(seg->end.x - seg->start.x, seg->end.y - seg->start.y);
    CVector2D from_center = UnkVec(middle_x - box->center.x, middle_y - box->center.y);
    UnkVec2Result local_middle = box->ToLocal(from_center);
    UnkVec2Result local_direction = box->ToLocal(direction);

    // Where along the segment each side's line is crossed.
    f32 inv_x = 1.0f / local_direction.x;
    f32 inv_y = 1.0f / local_direction.y;
    f32 y1 = box->size.y * 0.5f;
    f32 x1 = box->size.x * 0.5f;
    f32 x0 = box->size.x * -0.5f;
    f32 y0 = box->size.y * -0.5f;
    f32 half_x = local_direction.x * 0.5f;
    f32 start_x = local_middle.x - half_x;
    f32 half_y = local_direction.y * 0.5f;
    f32 start_y = local_middle.y - half_y;
    f32 tx0 = inv_x * (x0 - start_x);
    f32 tx1 = inv_x * (x1 - start_x);
    f32 ty0 = inv_y * (y0 - start_y);
    f32 ty1 = inv_y * (y1 - start_y);
    f32 enter_y = ty0 < ty1 ? ty0 : ty1;
    f32 leave_y = ty0 > ty1 ? ty0 : ty1;
    f32 enter_x = tx0 < tx1 ? tx0 : tx1;
    f32 leave_x = tx0 > tx1 ? tx0 : tx1;
    f32 enter = enter_x > enter_y ? enter_x : enter_y;
    f32 leave = leave_x < leave_y ? leave_x : leave_y;

    if (leave < 0.0f || enter > leave || enter > 1.0f) {
        if (!inside)
            return false;
        if (UnkIsBetween(start_x, x0, x1) && UnkIsBetween(start_y, y0, y1)) {
            list->At(0).SetPoint((seg->start.x + seg->end.x) * 0.5f, (seg->start.y + seg->end.y) * 0.5f);
        }
        return list->count != 0;
    }

    UnkVec2Result normal = fn_7100125e78(seg);
    UnkNormalize(normal.x, normal.y);
    if (enter >= 0.0f)
        list->At(list->count) = UnkCrossingAt(box, seg, direction, normal, enter);
    if (leave >= 0.0f && leave <= 1.0f)
        list->At(list->count) = UnkCrossingAt(box, seg, direction, normal, leave);
    return list->count != 0;
}

// The contact seen from the other shape: normal_a takes normal_b, which is reversed.
static inline void UnkSwapNormals(UnkContact2D* out, const CVector3D& point) {
    out->SetPoint(point);
    out->SetNormalA(out->normal_b);
    out->SetNormalB(-out->normal_b);
}

// The step from the point to the circle's centre.
inline CVector2D UnkOffsetFrom_l12e5c0(const UnkVec2Result& center, const CVector2D& point) {
    return UnkVec(center.x - point.x, center.y - point.y);
}

// A corner's contact seen from the box: the corner moved by `offset`, normal_b reversed and
// normal_a against it.
inline void UnkSetCornerContact_l12e5c0(UnkContact2D* out, const CVector2D& offset, const UnkVec2Result& corner) {
    out->SetPoint(offset.x + corner.x, offset.y + corner.y);
    out->SetNormalB(-out->normal_b);
    out->SetNormalA(-out->normal_b);
}

// A box moving by `delta` against a circle: fn_710012deb0 with the circle moving the other way.
// On a hit the contact's point is the circle's point that touches the box (moved back by the
// step for a corner), normal_a is the box's normal and normal_b its reverse.
bool fn_710012e5c0(const UnkBox2D* box, const UnkVec2Result* delta, const UnkCircle2D* circle,
                   UnkContact2D* out) {
    UnkVec2Result center = circle->center;
    f32 r = circle->radius;
    UnkSweep2D sweep(center, UnkVec2Result(-delta->x, -delta->y));
    UnkSegment2D edge(box->Corner(0) - UnkVec2Result(r, 0.0f),
                      box->Corner(1) - UnkVec2Result(r, 0.0f));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        UnkSwapNormals(out, CVector3D{r + center.x, center.y, 0.0f});
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(UnkVec2Result(0.0f, r) + box->Corner(1),
                                  UnkVec2Result(0.0f, r) + box->Corner(2)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        UnkSwapNormals(out, CVector3D{center.x, center.y - r, 0.0f});
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(UnkVec2Result(r, 0.0f) + box->Corner(2),
                                  UnkVec2Result(r, 0.0f) + box->Corner(3)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        UnkSwapNormals(out, CVector3D{center.x - r, center.y, 0.0f});
        return true;
    }
    UnkAssign(&edge, UnkSegment2D(box->Corner(3) - UnkVec2Result(0.0f, r),
                                  box->Corner(0) - UnkVec2Result(0.0f, r)));
    if (fn_710012bcd0(&sweep, &edge, out)) {
        UnkSwapNormals(out, CVector3D{center.x, r + center.y, 0.0f});
        return true;
    }

    const f32 kPi = 3.1415927f;
    const f32 kHalfPi = 1.5707964f;
    {
        UnkCircle2D corner(box->Corner(0), r);
        if (fn_710012c840(&sweep, &corner, out, 2) && UnkAngleIn(out, -kPi, -kHalfPi)) {
            const CVector2D offset = UnkOffsetFrom_l12e5c0(center, UnkProjected2D(out->point));
            UnkSetCornerContact_l12e5c0(out, offset, box->Corner(0));
            return true;
        }
    }
    {
        UnkCircle2D corner(box->Corner(3), r);
        if (fn_710012c840(&sweep, &corner, out, 2) && UnkAngleIn(out, -kHalfPi, 0.0f)) {
            const CVector2D offset = UnkOffsetFrom_l12e5c0(center, UnkProjected2D(out->point));
            UnkSetCornerContact_l12e5c0(out, offset, box->Corner(3));
            return true;
        }
    }
    {
        UnkCircle2D corner(box->Corner(2), r);
        if (fn_710012c840(&sweep, &corner, out, 2) && UnkAngleIn(out, 0.0f, kHalfPi)) {
            const CVector2D offset = UnkOffsetFrom_l12e5c0(center, UnkProjected2D(out->point));
            UnkSetCornerContact_l12e5c0(out, offset, box->Corner(2));
            return true;
        }
    }
    bool hit = false;
    {
        UnkCircle2D corner(box->Corner(1), r);
        if (fn_710012c840(&sweep, &corner, out, 2) && UnkAngleIn(out, kHalfPi, kPi)) {
            const CVector2D offset = UnkOffsetFrom_l12e5c0(center, UnkProjected2D(out->point));
            UnkSetCornerContact_l12e5c0(out, offset, box->Corner(1));
            hit = true;
        }
    }
    return hit;
}

static inline CVector3D UnkLiftAt(const UnkVec2Result& v, const CVector2D& origin) {
    return CVector3D{v.x + origin.x, v.y + origin.y, 0.0f};
}

// A segment and an aligned box, tested in the box's frame (`mode` 2).

// A segment against an oriented box: fn_710012b7f0 in the box's frame, the contact (point and
// both normals) taken back to the world's.
bool fn_710012bb00(const UnkSegment2D* segment, const UnkOrientedBox2D* box, UnkContact2D* out) {
    UnkSweep2D seg = box->ToLocal(*segment);
    f32 x1 = box->size.x * 0.5f;
    f32 x0 = box->size.x * -0.5f;
    f32 y0 = box->size.y * -0.5f;
    f32 y1 = box->size.y * 0.5f;
    UnkBox2D aabb = {x0, y0, x1, y1};
    bool hit = fn_710012b7f0(&seg, &aabb, out, 2);
    if (out && hit) {
        out->SetPoint(UnkLiftAt(box->ToWorld(UnkProjected2D(out->point)), box->center));
        out->SetNormalA(box->ToWorld(UnkProjected2D(out->normal_a)));
        out->SetNormalB(box->ToWorld(UnkProjected2D(out->normal_b)));
    }
    return hit;
}

// A set of 2D paths (an array of 0x48-byte entries and their count at +8).
struct UnkPathSet2D;

// A segment against every edge of a path set, appending the contacts to the list.
bool fn_710012c3b0(const UnkSegment2D* seg, const UnkPathSet2D* paths, UnkContactList2D* list,
                   bool flag);

// An oriented box's four edges (its corners from the half size scaled by the cosine and sine of
// the box's angle) against a path set; whether any of them hit (all four are tested).
bool fn_710012c580(const UnkOrientedBox2D* box, const UnkPathSet2D* paths, UnkContactList2D* list,
                   bool) {
    f32 hw = box->size.x * 0.5f;
    f32 hh = box->size.y * 0.5f;
    f32 cx = box->center.x;
    f32 cy = box->center.y;
    f32 angle = box->field_0x24 + box->field_0x20;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 dy = hh * s;
    f32 dx = hw * c;
    CVector2D corners[4] = {
        {cx + dx, cy + dy}, {cx - dx, cy + dy}, {cx - dx, cy - dy}, {cx + dx, cy - dy}};
    UnkSegment2D e0(corners[0], corners[1]);
    UnkSegment2D e1(corners[1], corners[2]);
    UnkSegment2D e2(corners[2], corners[3]);
    UnkSegment2D e3(corners[3], corners[0]);
    bool hit = fn_710012c3b0(&e0, paths, list, false);
    hit |= fn_710012c3b0(&e1, paths, list, false);
    hit |= fn_710012c3b0(&e2, paths, list, false);
    hit |= fn_710012c3b0(&e3, paths, list, false);
    return hit;
}

// See UnkOrientedBox2D::ToLocal; the segment starts cleared (its cached length -1).
inline UnkSegment2D UnkOrientedBox2D::ToLocalSegment(const UnkSegment2D& seg) const {
    UnkSegment2D r;
    r.start.x = 0.0f;
    r.start.y = 0.0f;
    r.end.x = 0.0f;
    r.end.y = 0.0f;
    r.field_0x10 = -1.0f;
    f32 mx = (seg.end.x + seg.start.x) * 0.5f;
    f32 my = (seg.end.y + seg.start.y) * 0.5f;
    CVector2D d = UnkVec(seg.end.x - seg.start.x, seg.end.y - seg.start.y);
    CVector2D rel = UnkVec(mx - center.x, my - center.y);
    UnkVec2Result mid = ToLocal(rel);
    UnkVec2Result dir = ToLocal(d);
    f32 hx = dir.x * 0.5f;
    f32 hy = dir.y * 0.5f;
    UnkAssign(&r, UnkSegment2D(UnkVec(mid.x - hx, mid.y - hy), UnkVec(hx + mid.x, hy + mid.y)));
    return r;
}

// `v` scaled by `s`, as a 3D vector in the plane.
static inline CVector3D UnkScaledInPlane(const UnkVec2Result& v, f32 s) {
    CVector3D r = {v.x * s, v.y * s, 0.0f};
    return r;
}

static inline void UnkSwapVectors(CVector3D& a, CVector3D& b) {
    CVector3D old_a = a;
    a.x = b.x;
    a.y = b.y;
    a.z = b.z;
    b.x = old_a.x;
    b.y = old_a.y;
    b.z = old_a.z;
}

// A point of the box's frame in the world's: turned by the box's angle, then moved to its centre.
static inline CVector3D UnkPointToWorld(const UnkOrientedBox2D* box, const CVector2D& point) {
    return UnkLiftAt(box->ToWorld(point), box->center);
}

// An oriented box moving by `delta` against a segment: fn_710012ce70 in the box's frame (the
// segment moving the other way), then the contact moved along the step, its normals swapped and
// taken back to the world's frame.
bool fn_710012d960(const UnkSegment2D* segment, const CVector2D* delta, const UnkOrientedBox2D* box,
                   UnkContact2D* out) {
    UnkSegment2D seg = box->ToLocalSegment(*segment);
    f32 x1 = box->size.x * 0.5f;
    f32 x0 = box->size.x * -0.5f;
    f32 y0 = box->size.y * -0.5f;
    f32 y1 = box->size.y * 0.5f;
    UnkBox2D aabb = {x0, y0, x1, y1};
    UnkVec2Result step = box->ToLocal(*delta);
    bool hit = fn_710012ce70(&aabb, UnkVec2Result(-step.x, -step.y), &seg, out);
    if (out && hit) {
        out->SetPoint(UnkScaledInPlane(step, out->param) + out->point);
        UnkSwapVectors(out->normal_a, out->normal_b);
        out->SetPoint(UnkPointToWorld(box, UnkProjected2D(out->point)));
        out->SetNormalA(box->ToWorld(UnkProjected2D(out->normal_a)));
        out->SetNormalB(box->ToWorld(UnkProjected2D(out->normal_b)));
    }
    return hit;
}

// A polygon's vertex record: its angle and its position.
struct UnkPolygonVertex {
    u32 field_0x0;
    f32 angle;  // the angle at the vertex, in [0, 2 pi)
    const CVector3D* pos;
};

// A polygon of the same unit: its vertices (fn_7100130ab0, growing the storage on demand) and
// their count at +8.
struct UnkPolygon {
    u8 pad_0x0[0x8];
    u32 count;
};

UnkPolygonVertex* fn_7100130ab0(UnkPolygon* self, u32 index);

// Stores at vertex `index` (at p) the angle between its edges to `next` and `prev`, turning the
// way the polygon winds (pi for a straight or degenerate corner).
inline void UnkSetCornerAngle_l1306b0(UnkPolygon* self, u32 index, const CVector3D* p,
                                      const CVector3D* next, const CVector3D* prev) {
    CVector3D a = *next - *p;
    CVector3D b = *prev - *p;
    f32 cross = a.y * b.x - a.x * b.y;
    f32 c = Dot(a, b) / (Length(b) * Length(a));
    f32 angle;
    if (c >= 1.0f)
        angle = 0.0f;
    else if (c <= -1.0f)
        angle = 3.1415927f;
    else
        angle = acosf(c);
    f32 v = angle == 0.0f ? 3.1415927f : angle;
    v = cross < 0.0f ? v : 6.2831855f - v;
    fn_7100130ab0(self, index)->angle = v;
}

// Stores at each vertex the angle between the edges to its neighbours.
void fn_71001306b0(UnkPolygon* self) {
    u32 n = self->count;
    for (u32 i = 0; i != n; ++i) {
        if (i == 0)
            UnkSetCornerAngle_l1306b0(self, 0, fn_7100130ab0(self, 0)->pos, fn_7100130ab0(self, 1)->pos,
                                      fn_7100130ab0(self, n - 1)->pos);
        else if (i == n - 1)
            UnkSetCornerAngle_l1306b0(self, n - 1, fn_7100130ab0(self, i)->pos, fn_7100130ab0(self, 0)->pos,
                                      fn_7100130ab0(self, n - 2)->pos);
        else
            UnkSetCornerAngle_l1306b0(self, i, fn_7100130ab0(self, i)->pos, fn_7100130ab0(self, i + 1)->pos,
                                      fn_7100130ab0(self, i - 1)->pos);
    }
}

// ---------------------------------------------------------------------------------------------
// The unit's performance switch (src/game_s7/fn_71001587f0.cpp turns it on once the display is
// set up): g_unk_710b37106c keeps whether the boosted configuration (0x20004 instead of the
// normal 0x20003) is active, and the SDK is only called when that changes.
void fn_7100132a30(bool boosted) {
    if (g_unk_710b37106c == boosted)
        return;
    g_unk_710b37106c = boosted;
    nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode(0), boosted ? 0x20004 : 0x20003);
}

// ---------------------------------------------------------------------------------------------
// A box against a vertical capsule (fn_7100129ff0) and a circle against one (fn_710012a9a0): the
// capsule's two end circles and its two sides are tested one after the other and their contacts
// merged into the caller's list of four (src/game/UnkCollisionContacts.cpp calls both with its own
// names for these types: UnkShape8Geometry for the capsule, UnkContactBuffer<4> for the list).

#include <float.h>
#include <string.h>

#include "game/UnkCapsuleContact.h"

// The names src/game/UnkCollisionContacts.cpp declares the tests with.
struct UnkShape8Geometry;
template <u32 N>
struct UnkContactBuffer;

// Whether the point lies inside the capsule.
bool fn_710010f774(const UnkCapsule2D* capsule, const CVector2D* point);

// The side opposite to the given one, and a side's outward normal (left, right, top, bottom).
u32 fn_710010d00c(u32 side);
const CVector2D* fn_710010cffc(u32 side);

// The contact points found: a count, then the points.
struct UnkContactList_l128510 {
    u32 count;
    u8 storage[2 * sizeof(UnkContact2D)];

    UnkContact2D* Begin() { return reinterpret_cast<UnkContact2D*>(storage); }

    // The point at `index`, the points up to it zeroed and counted first when it lies past the count.
    UnkContact2D& At(u32 index) {
        if (count <= index) {
            for (u32 i = count; i <= index; ++i)
                new (Begin() + i) UnkContact2D{};
            count = index + 1;
        }
        return Begin()[index];
    }

    void Add(const UnkVec2Result& p, const CVector2D& side_normal, const UnkVec2Result& normal) {
        UnkContact2D c;
        c.param = 0.0f;
        c.flags = 0;
        c.SetPoint(p.x, p.y);
        c.SetNormalA(side_normal);
        c.SetNormalB(normal);
        *(Begin() + count) = c;
        count++;
    }
};
static_assert(__builtin_offsetof(UnkContactList_l128510, storage) == 4, "UnkContactList_l128510 layout");

// Whether the crossed part is empty or lies past either end of the segment.
static inline bool IsOffSegment(f32 enter, f32 leave) {
    return leave < 0.0f || (enter > leave || enter > 1.0f);
}

static inline UnkVec2Result PointAt(const UnkSegment2D* seg, f32 x, f32 y) {
    return UnkVec2Result(x + seg->start.x, y + seg->start.y);
}

static inline bool StartsInside(const UnkBox2D* box, const UnkSegment2D* seg) {
    return UnkIsBetween(seg->start.x, box->x0, box->x1) && UnkIsBetween(seg->start.y, box->y0, box->y1);
}

// A segment against an axis-aligned box: the points where it enters and leaves the box, each with the
// normal of the side crossed. With `inside`, a segment that starts in the box without crossing it counts
// too, at its middle.
bool fn_7100128510(const UnkBox2D* box, const UnkSegment2D* seg, UnkContactBuffer<2>* out, bool inside) {
    UnkContactList_l128510* list = reinterpret_cast<UnkContactList_l128510*>(out);
    // A segment of no length hits nothing.
    if (seg->start.x - g_unk_7101647774 <= seg->end.x && seg->start.x + g_unk_7101647774 >= seg->end.x &&
        seg->start.y - g_unk_7101647774 <= seg->end.y && seg->start.y + g_unk_7101647774 >= seg->end.y)
        return false;

    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 inv_x = 1.0f / dx;
    f32 inv_y = 1.0f / dy;

    // Where along the segment each side's line is crossed.
    f32 t[4];
    t[0] = inv_x * (box->x0 - seg->start.x);
    t[1] = inv_x * (box->x1 - seg->start.x);
    t[3] = inv_y * (box->y0 - seg->start.y);
    t[2] = inv_y * (box->y1 - seg->start.y);

    u32 near_x = t[0] <= t[1] ? 0 : 1;
    u32 near_y = t[2] <= t[3] ? 2 : 3;
    u32 enter_side = t[near_x] >= t[near_y] ? near_x : near_y;
    u32 leave_side = t[fn_710010d00c(near_x)] <= t[fn_710010d00c(near_y)] ? fn_710010d00c(near_x) : fn_710010d00c(near_y);

    f32 enter = t[enter_side];
    f32 leave = t[leave_side];

    if (IsOffSegment(enter, leave)) {
        if (inside && StartsInside(box, seg)) {
            list->At(0).SetPoint((seg->start.x + seg->end.x) * 0.5f, (seg->start.y + seg->end.y) * 0.5f);
            return true;
        }
        return false;
    }

    list->count = 0;
    UnkVec2Result normal = fn_7100125e78(seg);
    f32 enter_y = dy * enter;
    f32 enter_x = dx * enter;
    f32 leave_x = dx * leave;
    f32 leave_y = dy * leave;
    if (enter >= 0.0f)
        list->Add(PointAt(seg, enter_x, enter_y), *fn_710010cffc(enter_side), normal);
    if (leave >= 0.0f && leave <= 1.0f)
        list->Add(PointAt(seg, leave_x, leave_y), *fn_710010cffc(leave_side), normal);
    return list->count != 0;
}

// The contacts of one test: a count, then up to N contacts, built in place.
template <u32 N>
struct UnkContactArray2D {
    u32 count;
    u8 storage[N * sizeof(UnkCapsuleContact)];

    UnkCapsuleContact* Begin() { return reinterpret_cast<UnkCapsuleContact*>(storage); }
    const UnkCapsuleContact* Begin() const { return reinterpret_cast<const UnkCapsuleContact*>(storage); }

    // The contact at `index`; the contacts up to it are added, zeroed, when it lies past the count.
    UnkCapsuleContact& At(u64 index) {
        u32 size = index + 1;
        if (count < size) {
            for (u32 i = count; i <= index; ++i)
                new (&storage[i * sizeof(UnkCapsuleContact)]) UnkCapsuleContact{};
            count = size;
        }
        return Begin()[index];
    }

    // One more contact, zeroed.
    UnkCapsuleContact& Append() {
        u32 index = count;
        u32 size = index + 1;
        if (index < size) {
            new (&storage[index * sizeof(UnkCapsuleContact)]) UnkCapsuleContact{};
            count = size;
        }
        return Begin()[index];
    }
};

static inline void UnkSetContactPoint(UnkCapsuleContact& contact, f32 x, f32 y) {
    contact.point.x = x;
    contact.point.y = y;
    contact.point.z = 0.0f;
    contact.flags |= 8;
}

// Whether the list has a contact at the height `y` (within 0.001).
inline bool UnkHasContactAt_l129ff0(const UnkContactArray2D<4>* list, const f32& y) {
    bool found = false;
    u32 i = 0;
    while (i < list->count && !found)
        found = fabsf(list->Begin()[i++].point.y - y) < 0.001f;
    return found;
}

// Whether a normal points up or down, or lies level.
inline bool UnkFacesUp_l129ff0(const CVector3D& normal) {
    return normal.y > -FLT_MIN;
}

inline bool UnkFacesDown_l129ff0(const CVector3D& normal) {
    return normal.y < FLT_MIN;
}

// The capsule's end circles and sides.
static inline UnkCircle2D UnkUpperCircle(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    return UnkCircle2D(UnkVec2Result(capsule->center.x + 0.0f, half_height + capsule->center.y), capsule->radius);
}

static inline UnkCircle2D UnkLowerCircle(const UnkCapsule2D* capsule) {
    return UnkCircle2D(UnkVec2Result(capsule->center.x, capsule->center.y - capsule->half_height), capsule->radius);
}

static inline UnkSegment2D UnkLeftSide(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    f32 radius = capsule->radius;
    f32 x = capsule->center.x - radius;
    f32 y = capsule->center.y;
    return UnkSegment2D(UnkVec(x, y - half_height), UnkVec(0.0f + x, half_height + y));
}

static inline UnkSegment2D UnkRightSide(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    f32 radius = capsule->radius;
    f32 x = radius + capsule->center.x;
    f32 y = 0.0f + capsule->center.y;
    return UnkSegment2D(UnkVec(0.0f + x, half_height + y), UnkVec(x, y - half_height));
}

static inline void UnkSetAtCenter(UnkCapsuleContact& contact, const UnkCapsule2D* capsule) {
    UnkSetContactPoint(contact, capsule->center.x, capsule->center.y);
}

static inline const CVector2D& UnkLowCorner(const UnkBox2D* box) {
    return reinterpret_cast<const CVector2D&>(box->x0);
}

static inline const CVector2D& UnkHighCorner(const UnkBox2D* box) {
    return reinterpret_cast<const CVector2D&>(box->x1);
}

static inline CVector2D UnkCenterOf(const UnkBox2D* box) {
    return (UnkLowCorner(box) + UnkHighCorner(box)) * 0.5f;
}

static inline bool UnkIsInCapsule(const UnkCapsule2D* capsule, const CVector2D& point) {
    return fn_710010f774(capsule, &point);
}

// A box against a capsule: its upper circle (the contacts facing up), its lower circle (those
// facing down), its left side and its right side, stopping once the list has four contacts. With
// no contact and `flag` set, a capsule whose centre lies in the box, or that holds the box's centre,
// gives one contact at that centre. Returns whether any test hit (or the list's count after the
// centre test).
bool fn_7100129ff0(const UnkBox2D* box, const UnkShape8Geometry* shape, UnkContactBuffer<4>* buffer,
                   bool flag) {
    const UnkCapsule2D* capsule = reinterpret_cast<const UnkCapsule2D*>(shape);
    UnkContactArray2D<4>* out = reinterpret_cast<UnkContactArray2D<4>*>(buffer);
    bool hit = false;
    UnkContactArray2D<8> ends;
    ends.count = 0;
    {
        UnkCircle2D upper = UnkUpperCircle(capsule);
        if (fn_7100126bf0(box, &upper, reinterpret_cast<UnkContactBuffer<8>*>(&ends), false)) {
            for (u32 i = 0; i < ends.count && out->count < 4; ++i) {
                if (UnkFacesUp_l129ff0(ends.At(i).normal_b)) {
                    const UnkCapsuleContact& contact = ends.At(i);
                    if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                        out->Append() = contact;
                }
            }
            hit = true;
        }
    }
    if (out->count == 4)
        return true;

    ends.count = 0;
    {
        UnkCircle2D lower = UnkLowerCircle(capsule);
        if (fn_7100126bf0(box, &lower, reinterpret_cast<UnkContactBuffer<8>*>(&ends), false)) {
            for (u32 i = 0; i < ends.count && out->count < 4; ++i) {
                if (UnkFacesDown_l129ff0(ends.At(i).normal_b)) {
                    const UnkCapsuleContact& contact = ends.At(i);
                    if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                        out->Append() = contact;
                }
            }
            hit = true;
        }
    }
    if (out->count == 4)
        return true;

    UnkContactArray2D<2> sides;
    sides.count = 0;
    UnkSegment2D left = UnkLeftSide(capsule);
    if (fn_7100128510(box, &left, reinterpret_cast<UnkContactBuffer<2>*>(&sides), false)) {
        for (u32 i = 0; i < sides.count && out->count < 4; ++i) {
            const UnkCapsuleContact& contact = sides.At(i);
            if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                out->Append() = contact;
        }
        hit = true;
    }
    if (out->count == 4)
        return true;

    sides.count = 0;
    UnkSegment2D right = UnkRightSide(capsule);
    if (fn_7100128510(box, &right, reinterpret_cast<UnkContactBuffer<2>*>(&sides), false)) {
        for (u32 i = 0; i < sides.count && out->count < 4; ++i) {
            const UnkCapsuleContact& contact = sides.At(i);
            if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                out->Append() = contact;
        }
        hit = true;
    }

    // No side crosses the box: either one may still hold the other's centre.
    if (out->count == 0 && flag) {
        if (capsule->center.x >= box->x0 && capsule->center.x <= box->x1 && capsule->center.y >= box->y0 &&
            capsule->center.y <= box->y1)
            UnkSetAtCenter(out->At(0), capsule);
        else if (UnkIsInCapsule(capsule, UnkCenterOf(box)))
            UnkSetContactPoint(out->At(0), UnkCenterOf(box).x, UnkCenterOf(box).y);
        return out->count != 0;
    }
    return hit;
}

// A circle against a segment (declared as src/game/UnkCollisionContacts.cpp does; against two circles
// is in game/malloc.h), and whether a circle lies inside a capsule (within `tolerance`).
bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

// A circle against a capsule, as fn_7100129ff0 (the list is not checked for four contacts after the
// upper circle). With no contact and `flag` set, a circle inside the capsule gives a contact at the
// capsule's centre, else a capsule holding the circle's centre one at that centre.
bool fn_710012a9a0(const UnkCircle2D* circle, const UnkShape8Geometry* shape, UnkContactBuffer<4>* buffer,
                   bool flag) {
    const UnkCapsule2D* capsule = reinterpret_cast<const UnkCapsule2D*>(shape);
    UnkContactArray2D<4>* out = reinterpret_cast<UnkContactArray2D<4>*>(buffer);
    bool hit = false;
    UnkContactArray2D<2> crossed;
    crossed.count = 0;
    {
        UnkCircle2D upper = UnkUpperCircle(capsule);
        if (fn_7100127720(circle, upper, reinterpret_cast<UnkContactBuffer<2>*>(&crossed), false)) {
            for (u32 i = 0; i < crossed.count && out->count < 4; ++i) {
                if (UnkFacesUp_l129ff0(crossed.At(i).normal_b)) {
                    const UnkCapsuleContact& contact = crossed.At(i);
                    if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                        out->Append() = contact;
                }
            }
            hit = true;
        }
    }

    crossed.count = 0;
    {
        UnkCircle2D lower = UnkLowerCircle(capsule);
        if (fn_7100127720(circle, lower, reinterpret_cast<UnkContactBuffer<2>*>(&crossed), false)) {
            for (u32 i = 0; i < crossed.count && out->count < 4; ++i) {
                if (UnkFacesDown_l129ff0(crossed.At(i).normal_b)) {
                    const UnkCapsuleContact& contact = crossed.At(i);
                    if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                        out->Append() = contact;
                }
            }
            hit = true;
        }
    }
    if (out->count == 4)
        return true;

    crossed.count = 0;
    UnkSegment2D left = UnkLeftSide(capsule);
    if (fn_71001271d0(&left, circle, reinterpret_cast<UnkContactBuffer<2>*>(&crossed), false)) {
        for (u32 i = 0; i < crossed.count && out->count < 4; ++i) {
            const UnkCapsuleContact& contact = crossed.At(i);
            if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                out->Append() = contact;
        }
        hit = true;
    }
    if (out->count == 4)
        return true;

    crossed.count = 0;
    UnkSegment2D right = UnkRightSide(capsule);
    if (fn_71001271d0(&right, circle, reinterpret_cast<UnkContactBuffer<2>*>(&crossed), false)) {
        for (u32 i = 0; i < crossed.count && out->count < 4; ++i) {
            const UnkCapsuleContact& contact = crossed.At(i);
            if (!UnkHasContactAt_l129ff0(out, contact.point.y))
                out->Append() = contact;
        }
        hit = true;
    }

    // No side crosses the circle: either one may still hold the other's centre.
    if (out->count == 0 && flag) {
        if (fn_710010f838(circle, capsule, 0.0f))
            UnkSetAtCenter(out->At(0), capsule);
        else if (UnkIsInCapsule(capsule, reinterpret_cast<const CVector2D&>(circle->center)))
            UnkSetContactPoint(out->At(0), circle->center.x, circle->center.y);
        return out->count != 0;
    }
    return hit;
}

// The C library's allocation functions, which the game defines itself over its default allocator
// (fn_7100083990, flags 0xd): malloc, free, calloc, realloc and aligned_alloc. Named by address,
// because on the port malloc and free are the host's.
void* fn_7100132300(u64 size) {
    return GetDefaultAllocator()->Allocate(size, 8, 0xd);
}

void fn_7100132340(void* ptr) {
    GetDefaultAllocator()->Free(ptr);
}

void* fn_7100132370(u64 count, u64 size) {
    u64 total = size * count;
    void* p = GetDefaultAllocator()->Allocate(total, 8, 0xd);
    if (p)
        memset(p, 0, total);
    return p;
}

// Grows by copying into a new block; never shrinks.
void* fn_71001323d0(void* ptr, u64 size) {
    if (!ptr)
        return fn_7100132300(size);  // malloc, inlined
    if (!size) {
        fn_7100132340(ptr);
        return nullptr;
    }
    u64 old_size = GetDefaultAllocator()->GetAllocationSize(ptr);
    if (old_size >= size)
        return ptr;
    void* p = fn_7100132300(size);
    memcpy(p, ptr, old_size);
    fn_7100132340(ptr);
    return p;
}

void* fn_71001324b0(u64 align, u64 size) {
    return GetDefaultAllocator()->Allocate(size, align, 0xd);
}
