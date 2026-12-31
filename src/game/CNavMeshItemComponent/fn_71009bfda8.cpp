// Switches the object's current source: unregisters its listener from every entry of the old source,
// registers it with every entry of the new one (skipping entries that already have it), then refreshes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/LinkedList.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CNavMeshItemStage.h"
#include "types.h"

// base::LinkedList with a search by value.
template <class T>
struct UnkList : base::LinkedList<T> {
    using Node = typename base::LinkedList<T>::Node;

    s32 IndexOf(const T& value) const {
        u32 i = 0;
        for (Node* node = this->first; node; node = node->next, ++i)
            if (node->value == value)
                return i;
        return -1;
    }

    bool Contains(const T& value) const { return IndexOf(value) >= 0; }

    void Remove(const T& value) {
        if (!Contains(value))
            return;
        Node* node = this->first;
        while (node && node->value != value)
            node = node->next;
        if (node)
            base::LinkedList<T>::Remove(node);
    }
};

struct UnkListener_9bfda8;

struct UnkEntry_71009bfda8 {
    char pad_0x0[0x128];
    UnkList<UnkListener_9bfda8*> field_0x128;
};

struct UnkSource {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual UnkEntry_71009bfda8* vf20(u32 index);
    char pad_0x8[0x30];
    u32 field_0x38;
    char pad_0x3c[0x10];
    u32 field_0x4c;
};

struct UnkListener_9bfda8 {
    char pad_0x0[0x8];
};

struct UnkOwner {
    char pad_0x0[0x40];
    UnkListener_9bfda8 field_0x40;
    char pad_0x48[0x138];
    UnkSource* field_0x180;
};

void fn_71009c6220(UnkSource* src);

void fn_71009bfda8(UnkOwner* self, UnkSource* src) {
    if (src && src->field_0x38 == 0)
        return;
    UnkSource* old = self->field_0x180;
    self->field_0x180 = src;
    if (old) {
        fn_71009c6220(old);
        for (u32 i = 0; i < old->field_0x4c; ++i) {
            UnkEntry_71009bfda8* e = old->vf20(i);
            if (e)
                e->field_0x128.Remove(&self->field_0x40);
        }
    }
    if (self->field_0x180) {
        fn_71009c5d6c(self->field_0x180);
        for (u32 i = 0; i < self->field_0x180->field_0x4c; ++i) {
            UnkEntry_71009bfda8* e = self->field_0x180->vf20(i);
            if (e && !e->field_0x128.Contains(&self->field_0x40))
                e->field_0x128.PushBack(&self->field_0x40);
        }
    }
    fn_71009bffdc(self, false);
}
