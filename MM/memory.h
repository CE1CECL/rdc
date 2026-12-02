#ifndef __MEMORY_UTILS_H
#define __MEMORY_UTILS_H

//#include <stddef.h>
#include <linux/types.h>

#define BIT32       0x100000000
#define BIT31       0x80000000
#define BIT30       0x40000000
#define BIT29       0x20000000
#define BIT28       0x10000000
#define BIT27       0x08000000
#define BIT26       0x04000000
#define BIT25       0x02000000
#define BIT24       0x01000000
#define BIT23       0x00800000
#define BIT22       0x00400000
#define BIT21       0x00200000
#define BIT20       0x00100000
#define BIT19       0x00080000
#define BIT18       0x00040000
#define BIT17       0x00020000
#define BIT16       0x00010000
#define BIT15       0x00008000
#define BIT14       0x00004000
#define BIT13       0x00002000
#define BIT12       0x00001000
#define BIT11       0x00000800
#define BIT10       0x00000400
#define BIT9        0x00000200
#define BIT8        0x00000100
#define BIT7        0x00000080
#define BIT6        0x00000040
#define BIT5        0x00000020
#define BIT4        0x00000010
#define BIT3        0x00000008
#define BIT2        0x00000004
#define BIT1        0x00000002
#define BIT0        0x00000001

extern volatile u32 *pFBBase;

extern u32 iBlockSize;

#define RDC_MEM_ID 0xABCDDCBA

// The actually address structure.
typedef struct MemInfo
{
    volatile u32 *head;
    u32 offset;
    u32 size;
    volatile u32 *boundary; // Do we need this?
    u32 ID;
    
#ifdef DEBUG
    u32 resize; // the size after xrealloc().
#endif
} MemInfo;

typedef struct MemBlock
{
    // Logic memory block list.(System Memory)
    volatile u32 *preBlock;  // if null, it's the first block
    volatile u32 *nextBlock; // if null, it's the last block

    u32 *MBKernVirtAddr;
    u32 *MBKernOffset;

    // Actually memory information.(Frame Buffer)
    MemInfo ActMem;

    // User space info.
    unsigned int usersize;
} MemBlock;

// Macros
#define GET_OFFSET(p)    ((MemBlock *)((u32)p - iBlockSize))->ActMem.offset

// MM API operation mode.
#define MM_FBPHY_MODE       BIT0
#define MM_FBKVIRT_MODE     BIT1

// OS MM.
void* xmalloc(size_t size, u32 mode);
void* xzalloc(size_t size);
void* xrealloc(void* ptr, size_t size);
void xfree(void* ptr);

void* xmallocfb(size_t size);
void xfreefb(void* ptr);


u32 DspMapMem(struct fb_info *);
u32 DspUnmapMem(struct fb_info *);

#endif /* __MEMORY_UTILS_H */
