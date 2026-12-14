#include <m_eng.h>
S32 LONGMULDIV(S32 a, S32 b, S32 c, S32& d)
{
    S64 p64 = static_cast<S64>(a) * b;
    d = p64 / c;
    return a;
}

void STOSD(void* destptr,U32 dvalue,U32 dcount)
{
    U32* dp = static_cast<U32*>(destptr);
    while(dcount--) {
        *dp++ = dvalue;
    }
}

void WRITECW(U32 cw)
{
}

void READCW(U32& cw)
{
}

void F2INT(float f, S32& s)
{

}

void F2INT(float f, U32& u)
{

}

