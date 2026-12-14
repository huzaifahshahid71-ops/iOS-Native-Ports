#include "engine/zstdlib/zmessage.h"
#include "engine/enginedata/enginedatabase.h"

// 0x001266e0: ZMessageResolver::ZMessageResolver (56 bytes)
ZMessageResolver::ZMessageResolver(const char *message_name)
    : m_MessageName(message_name) {
    m_MessageID = 0;
    GetResolvers().Add(*this);
}

// 0x00126718: ZMessageResolver::ZResolverList::ResolveAll (104 bytes)
void ZMessageResolver::ZResolverList::ResolveAll() {
    ZMessageResolver *node;

    for (ZSListIterator<ZMessageResolver, 0> i = Begin(); i != End(); ++i) {
        node = i;
        node->m_MessageID = g_pEngineData->RegisterZMsg(node->m_MessageName, 0, 0, 0);
    }
}

// 0x00126780: ZMessageResolver::ZResolverList::ClearAll (56 bytes)
void ZMessageResolver::ZResolverList::ClearAll() {
    ZMessageResolver *node;

    for (ZSListIterator<ZMessageResolver, 0> i = Begin(); i != End(); ++i) {
        node = i;
        node->m_MessageID = 0;
    }
}

// 0x001267b8: ZMessageResolver::GetResolvers (84 bytes)
ZMessageResolver::ZResolverList &ZMessageResolver::GetResolvers() {
    static ZResolverList Resolvers;
    return Resolvers;
}

// 0x0012680c: ZMessageResolver::ZResolverList::ZResolverList (16 bytes)
ZMessageResolver::ZResolverList::ZResolverList() : m_Broken(false) {}

// 0x0012681c: __tcf_2 (32 bytes)
