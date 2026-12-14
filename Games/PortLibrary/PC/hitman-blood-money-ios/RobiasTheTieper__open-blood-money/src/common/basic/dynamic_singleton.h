#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_DYNAMIC_SINGLETON_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_DYNAMIC_SINGLETON_H

template <class T> class IDynamicSingleton {
public:
    static T &Instance() { return *m_Instance; }

protected:
    IDynamicSingleton() : m_PrevInstance(m_Instance) {
        m_Instance = static_cast<T *>(this);
    }
    ~IDynamicSingleton() { m_Instance = m_PrevInstance; }
    T *m_PrevInstance;

private:
    static T *m_Instance;
};

#endif
