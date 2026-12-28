// CAction's unit (timeline motion): an animation's frames turned into seconds through its table of time keys,
// found by binary search.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <iterator>

#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

// Walks the elements of an untyped array.
template <class T>
struct UnkArrayIter_lb8af0c {
    typedef std::random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef s64 difference_type;
    typedef T* pointer;
    typedef T& reference;
    void* address;

    T* get() const { return static_cast<T*>(address); }
    T& operator*() const { return *get(); }
    T& operator[](s64 n) const { return get()[n]; }
    UnkArrayIter_lb8af0c& operator++() {
        address = get() + 1;
        return *this;
    }
    UnkArrayIter_lb8af0c& operator+=(s64 n) {
        address = get() + n;
        return *this;
    }
    s64 operator-(const UnkArrayIter_lb8af0c& other) const { return get() - other.get(); }
};

// The table as it is stored: the address of its keys and how many there are.
struct UnkTimeKeyTable_lb8af0c {
    typedef UnkArrayIter_lb8af0c<UnkTimeKey> Iter;
    void* data;
    u32 count;

    Iter begin() { return {data}; }
    Iter end() { return {static_cast<UnkTimeKey*>(data) + count}; }
};

// The part of an animation's timing this conversion reads.
struct UnkAnimClock_lb8af0c {
    u8 pad_0x0[0x24];
    s32 frame_count;
    f32 length;
    u8 pad_0x2c[0x2c];
    UnkTimeKeyTable_lb8af0c keys;  // 0x58
};

f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing) {
    if (frames == 0.0f)
        return 0.0f;
    auto* clock = reinterpret_cast<UnkAnimClock_lb8af0c*>(const_cast<UnkAnimTiming*>(timing));
    if ((f32)clock->frame_count == frames)
        return clock->length;
    UnkTimeKeyTable_lb8af0c& keys = clock->keys;
    if (keys.count == 1)
        return frames / GetTimeKeyAtGrowingWithDefaults(reinterpret_cast<UnkTimeKeys*>(&keys), 0)->frame_time;
    // The first key past `frames`; the one before it holds it.
    UnkTimeKeyTable_lb8af0c::Iter after =
        std::lower_bound(keys.begin(), keys.end(), frames,
                         [](const UnkTimeKey& key, f32 value) { return key.time <= value; });
    const UnkTimeKey& key = after[-1];
    return key.frame + (frames - key.time) / key.frame_time;
}
