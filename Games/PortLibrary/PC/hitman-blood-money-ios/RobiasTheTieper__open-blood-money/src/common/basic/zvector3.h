#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZVECTOR3_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZVECTOR3_H

template <typename T>
class ZVector3 {
public:
    union {
        struct {
            T x;
            T y;
            T z;
        };
        T v[3];
    };

    ZVector3() {}
    ZVector3(T fX, T fY, T fZ) : x(fX), y(fY), z(fZ) {}
    ZVector3(const T* pV) : x(pV[0]), y(pV[1]), z(pV[2]) {}
    ZVector3(const ZVector3& v2) : x(v2.x), y(v2.y), z(v2.z) {}

    T operator[](unsigned int i) const { return v[i]; }
    T& operator[](unsigned int i) { return v[i]; }

    bool operator==(const ZVector3& v2) const;
    bool operator!=(const ZVector3& v2) const;
    ZVector3 operator+(const ZVector3& v2) const;
    ZVector3 operator-(const ZVector3& v2) const;
    T operator*(const ZVector3& v2) const;
    ZVector3 operator*(T fS) const;
    ZVector3& operator*=(T fS);
    T LengthSquared() const;
    T Length() const;
    ZVector3 Normalize() const;
};

typedef ZVector3<float> ZVector3f;

typedef char check_zvector3f_size[(sizeof(ZVector3f) == 0xc) ? 1 : -1];
typedef char check_zvector3f_align[(__alignof__(ZVector3f) == 4) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zvector3f_x_offset[((unsigned int)&(((ZVector3f*)0)->x) == 0x0) ? 1 : -1];
typedef char check_zvector3f_y_offset[((unsigned int)&(((ZVector3f*)0)->y) == 0x4) ? 1 : -1];
typedef char check_zvector3f_z_offset[((unsigned int)&(((ZVector3f*)0)->z) == 0x8) ? 1 : -1];
#endif

#endif
