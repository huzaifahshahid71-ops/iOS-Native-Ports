#include "engine/zstdlib/zrtstring.h"
#include <cassert>
#include <new>
#include <cstring>

static int destroyed;
static int released;
static void *releasedObject;

static const char *lookupInput;
static const char *lookupText;
static ZRTStringObject *lookupResult;
static int lookupDestroyed;
static int lookupReleased;
static int lookups;

ZStringMemoryManager::ZStringMemoryManager(unsigned int) {}
ZStringMemoryManager::~ZStringMemoryManager() {}

ZRTStringObject *ZStringMemoryManager::GetStringObject(const char *string) {
    assert(string == lookupInput);
    assert(destroyed == lookupDestroyed && released == lookupReleased);
    if (string)
        assert(std::strcmp(string, lookupText) == 0);
    ++lookups;
    return lookupResult;
}

ZRTStringObject::ZRTStringObject(uint32 size) {
    m_RefOrSize.m_Data = size & ZRefAndSize::AllocSizeMask;
}

ZRTStringObject::~ZRTStringObject() {
    ++destroyed;
}

void ZRTStringObject::operator delete(void *address) {
    ++released;
    releasedObject = address;
}

int main() {
    ZRTStringObject first(32);
    ZRTStringObject second(64);
    first.m_RefOrSize.m_Data = 0x80020020;
    second.m_RefOrSize.m_Data = 0x00010040;
    {
        ZRTString empty;
        ZRTString nullCopy(empty);
        assert(empty.m_StringObject == 0 && nullCopy.m_StringObject == 0);
        ZRTString &emptyAlias = empty;
        empty = emptyAlias;
        assert(empty.m_StringObject == 0);
        ZRTString source;
        source.m_StringObject = &first;
        source.AddRef();
        assert(first.m_RefOrSize.m_Data == 0x80030020);
        {
            ZRTString copy(source);
            assert(copy.m_StringObject == &first);
            assert(first.m_RefOrSize.m_Data == 0x80040020);
            ZRTString &sourceAlias = source;
            source = sourceAlias;
            copy = source;
            assert(first.m_RefOrSize.m_Data == 0x80040020);
            empty = source;
            assert(first.m_RefOrSize.m_Data == 0x80050020);
            copy = ZRTString();
            assert(copy.m_StringObject == 0);
            assert(first.m_RefOrSize.m_Data == 0x80040020);
            copy.m_StringObject = &second;
            copy.AddRef();
            copy = source;
            assert(second.m_RefOrSize.m_Data == 0x00010040);
            assert(first.m_RefOrSize.m_Data == 0x80050020);
        }
        assert(first.m_RefOrSize.m_Data == 0x80040020);
    }
    assert(first.m_RefOrSize.m_Data == 0x80020020);
    assert(destroyed == 0 && released == 0);
    {
        ZListNodeBase head;
        head.m_Next = &head;
        head.m_Prev = &head;
        ZRTString owner;
        owner.m_StringObject = ::new ZRTStringObject(24);
        owner.AddRef();
        void *object = owner.m_StringObject;
        head.AddNext(owner.m_StringObject);
        assert(head.m_Next != &head && head.m_Prev != &head);
        ZRTString &ownerAlias = owner;
        owner = ownerAlias;
        assert(owner.m_StringObject == object);
        assert(owner.m_StringObject->m_RefOrSize.GetRefCounter() == 1);
        assert(destroyed == 0 && released == 0);
        {
            ZRTString replacement;
            replacement.m_StringObject = &second;
            replacement.AddRef();
            owner = replacement;
            assert(owner.m_StringObject == &second);
            assert(second.m_RefOrSize.GetRefCounter() == 3);
            assert(destroyed == 1 && released == 1);
            assert(releasedObject == object);
            assert(head.m_Next == &head && head.m_Prev == &head);
            owner = ZRTString();
            assert(owner.m_StringObject == 0);
            assert(second.m_RefOrSize.GetRefCounter() == 2);
        }
        assert(second.m_RefOrSize.GetRefCounter() == 1);
        ::operator delete(object);
    }
    const char alpha[] = "alpha";
    const char alphaCopy[] = "alpha";
    const char beta[] = "beta";
    const char emptyText[] = "";
    void *alphaMemory = ::operator new(sizeof(ZRTStringObject) + sizeof(alpha));
    void *betaMemory = ::operator new(sizeof(ZRTStringObject) + sizeof(beta));
    void *betaAgainMemory = ::operator new(sizeof(ZRTStringObject) + sizeof(beta));
    void *emptyMemory = ::operator new(sizeof(ZRTStringObject) + sizeof(emptyText));
    ZRTStringObject *alphaObject = ::new (alphaMemory) ZRTStringObject(32);
    ZRTStringObject *betaObject = ::new (betaMemory) ZRTStringObject(32);
    ZRTStringObject *betaAgainObject = ::new (betaAgainMemory) ZRTStringObject(32);
    ZRTStringObject *emptyObject = ::new (emptyMemory) ZRTStringObject(32);
    std::memcpy(reinterpret_cast<char *>(alphaObject + 1), alpha, sizeof(alpha));
    std::memcpy(reinterpret_cast<char *>(betaObject + 1), beta, sizeof(beta));
    std::memcpy(reinterpret_cast<char *>(betaAgainObject + 1), beta, sizeof(beta));
    std::memcpy(reinterpret_cast<char *>(emptyObject + 1), emptyText, sizeof(emptyText));
    int charDestroyed = destroyed;
    int charReleased = released;
    lookupInput = 0;
    lookupText = 0;
    lookupResult = 0;
    lookupDestroyed = charDestroyed;
    lookupReleased = charReleased;
    {
        ZRTString nullText(static_cast<const char *>(0));
        assert(nullText.m_StringObject == 0 && nullText.GetString() == 0);
    }
    assert(lookups == 1 && destroyed == charDestroyed && released == charReleased);
    lookupInput = alpha;
    lookupText = alpha;
    lookupResult = alphaObject;
    {
        ZRTString owner(alpha);
        assert(owner.m_StringObject == alphaObject);
        assert(alphaObject->m_RefOrSize.GetRefCounter() == 1);
        assert(std::strcmp(owner.GetString(), alpha) == 0);
        lookupInput = alphaCopy;
        {
            ZRTString shared(alphaCopy);
            assert(shared.m_StringObject == owner.m_StringObject);
            assert(alphaObject->m_RefOrSize.GetRefCounter() == 2);
            assert(&(owner = alphaCopy) == &owner);
            assert(owner.m_StringObject == alphaObject);
            assert(alphaObject->m_RefOrSize.GetRefCounter() == 2);
            lookupInput = shared.GetString();
            assert(&(owner = shared.GetString()) == &owner);
            assert(owner.m_StringObject == alphaObject);
            assert(alphaObject->m_RefOrSize.GetRefCounter() == 2);
        }
        assert(alphaObject->m_RefOrSize.GetRefCounter() == 1);
        assert(destroyed == charDestroyed && released == charReleased);
        lookupInput = beta;
        lookupText = beta;
        lookupResult = betaObject;
        lookupDestroyed = charDestroyed + 1;
        lookupReleased = charReleased + 1;
        assert(&(owner = beta) == &owner);
        assert(releasedObject == alphaObject);
        assert(owner.m_StringObject == betaObject);
        assert(betaObject->m_RefOrSize.GetRefCounter() == 1);
        assert(std::strcmp(owner.GetString(), beta) == 0);
        lookupResult = betaAgainObject;
        lookupDestroyed = charDestroyed + 2;
        lookupReleased = charReleased + 2;
        assert(&(owner = beta) == &owner);
        assert(releasedObject == betaObject);
        assert(owner.m_StringObject == betaAgainObject);
        assert(betaAgainObject->m_RefOrSize.GetRefCounter() == 1);
        assert(std::strcmp(owner.GetString(), beta) == 0);
        lookupInput = 0;
        lookupText = 0;
        lookupResult = 0;
        lookupDestroyed = charDestroyed + 3;
        lookupReleased = charReleased + 3;
        assert(&(owner = static_cast<const char *>(0)) == &owner);
        assert(owner.m_StringObject == 0 && owner.GetString() == 0);
        assert(releasedObject == betaAgainObject);
    }
    assert(lookups == 8);
    assert(destroyed == charDestroyed + 3 && released == charReleased + 3);
    lookupInput = emptyText;
    lookupText = emptyText;
    lookupResult = emptyObject;
    {
        ZRTString emptyInterned(emptyText);
        assert(emptyInterned.m_StringObject == emptyObject);
        assert(emptyInterned.GetString() != 0 && emptyInterned.GetString()[0] == 0);
        assert(emptyObject->m_RefOrSize.GetRefCounter() == 1);
    }
    assert(lookups == 9);
    assert(destroyed == charDestroyed + 4 && released == charReleased + 4);
    assert(releasedObject == emptyObject);
    ::operator delete(alphaMemory);
    ::operator delete(betaMemory);
    ::operator delete(betaAgainMemory);
    ::operator delete(emptyMemory);
    ZRefAndSize counter;
    counter.m_Data = 0xffffffff;
    counter.SetRefCounter(0x8000);
    assert(counter.m_Data == 0x8000ffff);
    return 0;
}
