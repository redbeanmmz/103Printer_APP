/**
 *****************************************************************************
 * @file     bt_types.h
 * @brief    -
 * @author   yupingtan
 * @version  V1.0
 * @date     2019-7-1
*****************************************************************************
 * @attention
 *
 *         Copyright (C) Cmsemicon 2019-2023, all rights reserved
****************************************************************************/

#ifndef _BT_TYPES_H_
#define _BT_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif


#ifndef NULL
#define NULL            0
#endif

#ifndef FALSE
#define FALSE           0
#endif


#ifndef BIT0
#define BIT0            (1UL<<0)
#define BIT1            (1UL<<1)
#define BIT2            (1UL<<2)
#define BIT3            (1UL<<3)
#define BIT4            (1UL<<4)
#define BIT5            (1UL<<5)
#define BIT6            (1UL<<6)
#define BIT7            (1UL<<7)
#define BIT8            (1UL<<8)
#define BIT9            (1UL<<9)
#define BIT10           (1UL<<10)
#define BIT11           (1UL<<11)
#define BIT12           (1UL<<12)
#define BIT13           (1UL<<13)
#define BIT14           (1UL<<14)
#define BIT15           (1UL<<15)
#define BIT16           (1UL<<16)
#define BIT17           (1UL<<17)
#define BIT18           (1UL<<18)
#define BIT19           (1UL<<19)
#define BIT20           (1UL<<20)
#define BIT21           (1UL<<21)
#define BIT22           (1UL<<22)
#define BIT23           (1UL<<23)
#define BIT24           (1UL<<24)
#define BIT25           (1UL<<25)
#define BIT26           (1UL<<26)
#define BIT27           (1UL<<27)
#define BIT28           (1UL<<28)
#define BIT29           (1UL<<29)
#define BIT30           (1UL<<30)
#define BIT31           (1UL<<31)
#endif


#define INVALID_LINK_HANDLE         0xFFFF

#define BT_ADDR_LEN                 6

#define BT_WRITE_LE_UINT16(ptr,val)	(((*((u_int8 *)(ptr)))=((u_int8)(val))),((*((u_int8 *)((ptr)+1)))=((u_int8)((val)>>8))))
#define BT_WRITE_LE_UINT24(ptr,val)	(((*((u_int8 *)(ptr)))=((u_int8)(val))),((*((u_int8 *)((ptr)+1)))=((u_int8)((val)>>8))),((*((u_int8 *)((ptr)+2)))=((u_int8)((val)>>16))))
#define BT_WRITE_LE_UINT32(ptr,val)	(((*((u_int8 *)(ptr)))=((u_int8)(val))),((*((u_int8 *)((ptr)+1)))=((u_int8)((val)>>8))),((*((u_int8 *)((ptr)+2)))=((u_int8)((val)>>16))),((*((u_int8 *)((ptr)+3)))=((u_int8)((val)>>24))))

#define BT_READ_LE_UINT16(ptr)		((u_int16)(((u_int16)(*((u_int8 *)(ptr))))|((*((u_int8 *)((ptr)+1)))<<8)))
#define BT_READ_LE_UINT24(ptr)		((u_int32)(((u_int32)(*((u_int8 *)(ptr))))|((*((u_int8 *)((ptr)+1)))<<8)|((*((u_int8 *)((ptr)+2)))<<16)))
#define BT_READ_LE_UINT32(ptr)		((u_int32)(((u_int32)(*((u_int8 *)(ptr))))|((*((u_int8 *)((ptr)+1)))<<8)|((*((u_int8 *)((ptr)+2)))<<16)|((*((u_int8 *)((ptr)+3)))<<24)))


typedef unsigned char   u_int8;
typedef unsigned short	u_int16;
typedef unsigned int    u_int32;
typedef unsigned long long u_int64;

typedef signed char     s_int8;
typedef signed short    s_int16;
typedef signed int      s_int32;


typedef struct
{
    u_int8 bytes[BT_ADDR_LEN];
}bt_addr_t;


#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#if defined(__CC_ARM)
#include <stdarg.h>
#endif

#ifdef __cplusplus
} /* extern "C" { */
#endif

#endif
