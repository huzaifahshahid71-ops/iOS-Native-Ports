#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTOVERRIDE_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTOVERRIDE_H

// Helpers for the port's versions of game functions (docs/development/port/overrides.md). The
// game marks a function the port may replace with OBM_FN
// (src/openblood/replaceable.h); the port defines it again as usual.
//
// A class's key function (its first virtual function that is not inline) is the
// exception: the file that defines it emits the class's vtable, and the game's
// file emits it too. The port's version is then a member of a port subclass
// under the game member's mangled name, which keeps the member's calling
// convention and the class's protected members in reach. Mach-O puts an
// underscore in front of every C name, which the label spells out:
//
//     struct PortOpenWindow : ZOpenWindow {
//         void PortClick(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
//             OBM_SYMBOL(_ZN11ZOpenWindow5ClickE13eZWUserEventsiP13ZXMLGUISystem);
//     };
//
// The member has another name, so it overrides nothing and the subclass has no
// vtable of its own. A destructor (D1, D2) returns this: Apple's arm64 ABI hands
// that value on to operator delete.
#define OBM_SYMBOL_PREFIX_STRING(prefix) #prefix
#define OBM_SYMBOL_PREFIX(prefix) OBM_SYMBOL_PREFIX_STRING(prefix)
#define OBM_SYMBOL(symbol) __asm__(OBM_SYMBOL_PREFIX(__USER_LABEL_PREFIX__) #symbol)

// Reading a private field of a game class from the port: C++ lets an explicit
// template instantiation name a private member, so the port gets a member
// pointer without a friend declaration in src/.
//
//     OBM_PRIVATE_MEMBER(IngameMapIcons, CIngameMap, REFTAB, m_rtIcons);
//     REFTAB &icons = pMap->*OBM_PRIVATE(IngameMapIcons);
//
// Use it at namespace scope in one port file per member.
template <class Tag, typename Tag::MemberType Member> struct PortPrivateMember {
    friend typename Tag::MemberType PortPrivate(Tag) { return Member; }
};

#define OBM_PRIVATE_MEMBER(tag, Class, Type, member) \
    struct tag { \
        typedef Type Class::*MemberType; \
        friend MemberType PortPrivate(tag); \
    }; \
    template struct PortPrivateMember<tag, &Class::member>

#define OBM_PRIVATE(tag) PortPrivate(tag())

#endif
