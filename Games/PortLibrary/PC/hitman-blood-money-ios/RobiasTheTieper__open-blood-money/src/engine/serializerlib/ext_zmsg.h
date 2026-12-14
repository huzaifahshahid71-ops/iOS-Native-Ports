#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_EXT_ZMSG_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_EXT_ZMSG_H

#include "openblood/engine_types.h"
#include "common/basic/slist_.h"

struct ZMessageResolver : ZSListNode<ZMessageResolver, 0> {
    class ZResolverList : private ZSList<ZMessageResolver, false, 0> {
        bool m_Broken;

    public:
        ZResolverList();
        void Break() { m_Broken = true; }
        void ClearAll();
        void ResolveAll();
        void Add(ZMessageResolver &resolver);
    };

    ZMessageResolver(const char *message_name);
    ~ZMessageResolver() { GetResolvers().Break(); }

    static ZResolverList &GetResolvers();

    const char *const m_MessageName;
    uint32 m_MessageID;

    operator uint32() const { return m_MessageID; }
};

inline void ZMessageResolver::ZResolverList::Add(ZMessageResolver &resolver) {
    AddLast(&resolver);
}

#endif
