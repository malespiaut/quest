#ifndef FE__TYPES_H
#define FE__TYPES_H

#if i386
typedef signed int s_s32;
typedef unsigned int s_u32;
typedef signed short s_s16;
typedef unsigned short s_u16;
typedef signed char s_s8;
typedef unsigned char s_u8;

#define S_BigEndian(x)    Sys_Flip32(&x)
#define S_LittleEndian(x)
#endif


void Sys_Flip32(s_u32 *i);
void Sys_Flip16(s_u16 *i);

#endif

