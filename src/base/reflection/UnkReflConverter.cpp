// The registry of conversions between reflected types (base/reflection/UnkReflConverter.h): a
// singly linked list of converters, newest first, that the static initialisers push onto. A
// converter's link is only written when the list already has a head, so the first one keeps its
// zero-initialised link.
#include "base/reflection/UnkReflConverter.h"

using base::reflection::TypeConverter;

void fn_71000a16c4(TypeConverter* converter) {
    if (TypeConverter* head = g_unk_7101d5bdc8)
        converter->next = head;
    g_unk_7101d5bdc8 = converter;
}
