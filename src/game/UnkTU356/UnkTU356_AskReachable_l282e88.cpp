// Unit 356 (navmesh query state): asks the navmesh manager whether the query's start cell connects to its
// target cell, or to any of its target cells (each distinct cell asked once); a query that is not enabled
// passes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshManager.h"
#include "types.h"

bool fn_7100ec1644(UnkNavMeshManager* self, u16 a, u16 b, u32 flags, u32 extra);

// A list of up to N elements with its count in front.
template <class T, u32 N>
struct UnkFixedList_l282e88 {
    u32 count;
    // Storage for the elements; only the first `count` are constructed.
    u8 storage[N * sizeof(T)];

    T* Data() { return reinterpret_cast<T*>(storage); }
    T* end() { return Data() + count; }
    T& operator[](u32 index) { return Data()[index]; }

    // The first element equal to `value`, or end().
    T* Find(const T& value) {
        T* it = Data();
        for (T* last = end(); it != last; ++it) {
            if (*it == value)
                break;
        }
        return it;
    }

    void Add(const T& value) {
        Data()[count] = value;
        ++count;
    }
};

struct UnkNavTarget_l282e88 {
    u16 cell;
    u8 side;
    f32 x;
    f32 y;
};

struct UnkNavRequest_l282e88 {
    u32 flags;  // 0x0
    u8 pad_0x4[0x10];
    u16 start;     // 0x14
    u32 mode;      // 0x18: 1, one target cell; 2, a list of them
    bool enabled;  // 0x1c
    f32 x;         // 0x20
    f32 y;         // 0x24
    u16 target;    // 0x28
    UnkFixedList_l282e88<UnkNavTarget_l282e88, 23> targets;  // 0x2c
};
static_assert(__builtin_offsetof(UnkNavRequest_l282e88, targets) == 0x2c, "layout");

struct UnkNavQueryState_l282e88 {
    u8 pad_0x0[0x5dc84];
    UnkNavRequest_l282e88 request;  // 0x5dc84
};

static inline UnkNavMeshManager* GetNavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 3));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

bool fn_7100282e88(UnkNavQueryState_l282e88* self) {
    UnkNavRequest_l282e88& request = self->request;
    if (!request.enabled)
        return true;

    switch (request.mode) {
    case 1:
        if (request.start == 0xffff || request.target == 0xffff)
            return false;
        return fn_7100ec1644(GetNavMeshManager(), request.start, request.target, request.flags, 0);
    case 2: {
        UnkFixedList_l282e88<u16, 18> asked;
        asked.count = 0;
        for (u32 i = 0; i < request.targets.count; ++i) {
            UnkNavTarget_l282e88& target = request.targets[i];
            if (asked.Find(target.cell) != asked.end())
                continue;
            asked.Add(target.cell);
            if (fn_7100ec1644(GetNavMeshManager(), request.start, target.cell, request.flags, 0))
                return true;
        }
        return false;
    }
    }
    return false;
}
