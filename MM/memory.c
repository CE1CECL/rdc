#include "../rdcfb.h"
#include "memory.h"
#include "../Dsp/DspCtrl.h"
volatile void *dwDspBufVirtual = NULL;
volatile void *CurrentVirtual = NULL;
u32 MemBoundary;
MemBlock *FirstBlock;
MemBlock *LastBlock;
MemBlock *LatestMod;
u32 iBlockSize;
u32 iPageSize;
volatile u32 *pFBBase = (u32 *)(0xFFFFFFFF);
u32 iDspBufSize;
u32 iMapSize;
int iScrnWidth;
int iScrnHeight;
u32 iLstCnt;
u32 iMaxLstCnt;
u32 DspMapMem(struct fb_info *info) {
  struct rdcfb_info *par = (struct rdcfb_info *)info->par;
  pFBBase = (u32 *)info->fix.smem_start;
  dwDspBufVirtual = (void *)(DSP_SKIP_ONSCREEN);
  MemBoundary = (u32)info->fix.smem_len;
  DETAILPRINT(MM_INFO "DspMapMem() : FB mapping base (Physical addr) : 0x%x\n",
              (u32)pFBBase);
  DETAILPRINT(MM_INFO "DspMapMem() : MM start : 0x%x\n", (u32)dwDspBufVirtual);
  DETAILPRINT(MM_INFO "DspMapMem() : MM end : 0x%x\n", MemBoundary);
  CurrentVirtual = (u32 *)(((unsigned long)dwDspBufVirtual + 31) & ~31);
  iBlockSize = sizeof(MemBlock);
  iPageSize = PAGE_SIZE;
  iBlockSize = (iBlockSize + 31) & ~31;
  FirstBlock = NULL;
  LastBlock = NULL;
  LatestMod = NULL;
  iLstCnt = 0;
  DETAILPRINT(MM_INFO "DspMapMem() : CurrentVirtual : 0x%x\n",
              (u32)CurrentVirtual);
  DETAILPRINT(MM_INFO "DspMapMem() : Size of MemBlock after alignment : %u\n",
              iBlockSize);
  par->bMMInit = true;
  return iBlockSize;
};
u32 DspUnmapMem(struct fb_info *info) {
  struct rdcfb_info *par;
  par = (struct rdcfb_info *)info->par;
  par->bMMInit = false;
  return true;
};
void *Find1stSuitBlock(size_t size, u32 mode) {
  MemBlock *NewLst;
  u32 HiMem, LoMem;
  int Diff;
  void *mem = NULL;
  MemBlock *CurLst = LatestMod;
  MemBlock *StartLst = CurLst;
  MemBlock *PreLst = (MemBlock *)(CurLst->preBlock);
  MemBlock *NxtLst = (MemBlock *)(CurLst->nextBlock);
  int iSearchCount = 0;
  if ((u32)(FirstBlock->MBKernOffset) > (u32)dwDspBufVirtual) {
    Diff = (u32)(FirstBlock->MBKernOffset) - (u32)dwDspBufVirtual;
    if (Diff >= size) {
      switch (mode) {
      case MM_FBPHY_MODE:
        NewLst = ioremap((u32)dwDspBufVirtual + (u32)pFBBase, iBlockSize);
        break;
      case MM_FBKVIRT_MODE:
        NewLst = ioremap((u32)dwDspBufVirtual + (u32)pFBBase, size);
        break;
      }
      NewLst->MBKernVirtAddr = (u32 *)NewLst;
      NewLst->MBKernOffset = (u32 *)dwDspBufVirtual;
      NewLst->ActMem.head = (u32 *)((u32)dwDspBufVirtual + iBlockSize);
      NewLst->ActMem.size = size - iBlockSize;
      NewLst->ActMem.offset = (u32)NewLst->ActMem.head;
      NewLst->ActMem.boundary = (u32 *)((u32)dwDspBufVirtual + size);
      NewLst->ActMem.ID = RDC_MEM_ID;
      switch (mode) {
      case MM_FBPHY_MODE:
        mem = (void *)((u32)(NewLst->MBKernOffset) + (u32)pFBBase);
        break;
      case MM_FBKVIRT_MODE:
        mem = (void *)((u32)(NewLst->MBKernVirtAddr) + iBlockSize);
        break;
      }
      PreLst = (MemBlock *)(FirstBlock->preBlock);
      NewLst->preBlock = (u32 *)PreLst;
      NewLst->nextBlock = (u32 *)FirstBlock;
      FirstBlock->preBlock = (u32 *)NewLst;
      PreLst->nextBlock = (u32 *)NewLst;
      FirstBlock = NewLst;
      MMPRINT(
          MM_INFO
          "Find1stSuitBlock() : 1st Block start from dwDspBufVirtual again.\n");
      MMPRINT(MM_INFO "Find1stSuitBlock() : List Count : %d\n", ++iLstCnt);
      return mem;
    };
  };
  while (1) {
    if (iSearchCount)
      break;
    HiMem = (u32)(NxtLst->MBKernOffset);
    LoMem = (u32)(CurLst->ActMem.boundary);
    Diff = HiMem - LoMem;
    MMPRINT(MM_INFO "Find1stSuitBlock() : Current block : %X\n", CurLst);
    MMPRINT(MM_INFO "Find1stSuitBlock() : Next block : %X\n", NxtLst);
    MMPRINT(MM_INFO "Find1stSuitBlock() : HiMem : %X\n", HiMem);
    MMPRINT(MM_INFO "Find1stSuitBlock() : LoMem : %X\n", LoMem);
    MMPRINT(MM_INFO "Find1stSuitBlock() : Size wanted : %d\n", size);
    MMPRINT(MM_INFO "Find1stSuitBlock() : Size got : %d\n", Diff);
    if (Diff >= size && Diff > 0) {
      switch (mode) {
      case MM_FBPHY_MODE:
        NewLst = ioremap(LoMem + (u32)pFBBase, iBlockSize);
        break;
      case MM_FBKVIRT_MODE:
        NewLst = ioremap(LoMem + (u32)pFBBase, size);
        break;
      }
      NewLst->MBKernVirtAddr = (u32 *)NewLst;
      NewLst->MBKernOffset = (u32 *)LoMem;
      NewLst->ActMem.head = (u32 *)(LoMem + iBlockSize);
      NewLst->ActMem.size = size - iBlockSize;
      NewLst->ActMem.offset = (u32)NewLst->ActMem.head;
      NewLst->ActMem.boundary = (u32 *)(LoMem + size);
      NewLst->ActMem.ID = RDC_MEM_ID;
      switch (mode) {
      case MM_FBPHY_MODE:
        mem = (void *)((u32)(NewLst->MBKernOffset) + (u32)pFBBase);
        break;
      case MM_FBKVIRT_MODE:
        mem = (void *)((u32)(NewLst->MBKernVirtAddr) + iBlockSize);
        break;
      }
      NxtLst = (MemBlock *)(CurLst->nextBlock);
      NewLst->nextBlock = (u32 *)NxtLst;
      NewLst->preBlock = (u32 *)CurLst;
      CurLst->nextBlock = (u32 *)NewLst;
      NxtLst->preBlock = (u32 *)NewLst;
      MMPRINT(MM_INFO "Find1stSuitBlock() : 0.CurLst (Physical addr) : %X\n",
              (u32)pFBBase + (u32)NewLst->ActMem.offset - iBlockSize);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 0.CurLst : %X\n", NewLst);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 1.preBlock : %X\n",
              NewLst->preBlock);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 2.nextBlock : %X\n",
              NewLst->nextBlock);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 3.head : %X\n",
              NewLst->ActMem.head);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 4.size : %X\n",
              NewLst->ActMem.size);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 5.offset : %X\n",
              NewLst->ActMem.offset);
      MMPRINT(MM_INFO "Find1stSuitBlock() : 6.boundary : %X\n",
              NewLst->ActMem.boundary);
      MMPRINT(MM_INFO "Find1stSuitBlock() : List Count : %d\n", ++iLstCnt);
      break;
    } else {
      CurLst = (MemBlock *)CurLst->nextBlock;
      NxtLst = (MemBlock *)CurLst->nextBlock;
      if (CurLst == StartLst)
        iSearchCount++;
    };
  };
  MMPRINT(MM_INFO "Find1stSuitBlock() : Address allocated : %X\n", mem);
  return mem;
};
void *xmalloc(size_t size, u32 mode) {
  MemBlock *CurLst;
  u32 CurMemeBoundary;
  void *mem = NULL;
  MemBlock *LastLst = LastBlock;
  size += iBlockSize;
  size = (size + (iPageSize - 1)) & ~(iPageSize - 1);
  CurMemeBoundary = (u32)CurrentVirtual + (u32)size;
  if (CurMemeBoundary < MemBoundary) {
    switch (mode) {
    case MM_FBPHY_MODE:
      CurLst = ioremap((u32)CurrentVirtual + (u32)pFBBase, iBlockSize);
      break;
    case MM_FBKVIRT_MODE:
      CurLst = ioremap((u32)CurrentVirtual + (u32)pFBBase, size);
      break;
    }
    if (!FirstBlock && !LastBlock) {
      CurLst->preBlock = (u32 *)CurLst;
      CurLst->nextBlock = (u32 *)CurLst;
      FirstBlock = CurLst;
      LastBlock = CurLst;
      LatestMod = CurLst;
    } else {
      MemBlock *NxtLst = (MemBlock *)LastLst->nextBlock;
      CurLst->nextBlock = (u32 *)NxtLst;
      CurLst->preBlock = (u32 *)LastLst;
      LastLst->nextBlock = (u32 *)CurLst;
      NxtLst->preBlock = (u32 *)CurLst;
    };
    CurLst->MBKernVirtAddr = (u32 *)CurLst;
    CurLst->MBKernOffset = (u32 *)CurrentVirtual;
    CurLst->ActMem.head = (u32 *)((u32)CurrentVirtual + iBlockSize);
    CurLst->ActMem.size = size - iBlockSize;
    CurLst->ActMem.offset = (u32)CurLst->ActMem.head;
    CurLst->ActMem.boundary = (u32 *)CurMemeBoundary;
    CurLst->ActMem.ID = RDC_MEM_ID;
    switch (mode) {
    case MM_FBPHY_MODE:
      mem = (void *)((u32)(CurLst->MBKernOffset) + (u32)pFBBase);
      break;
    case MM_FBKVIRT_MODE:
      mem = (void *)((u32)(CurLst->MBKernVirtAddr) + iBlockSize);
      break;
    }
    CurrentVirtual = (void *)CurMemeBoundary;
    LastBlock = CurLst;
    MMPRINT(MM_INFO "xmalloc() : 0.CurLst (Physical addr) : %X\n",
            (u32)pFBBase + (u32)CurLst->ActMem.offset - iBlockSize);
    MMPRINT(MM_INFO "xmalloc() : 0.CurLst : %X\n", CurLst);
    MMPRINT(MM_INFO "xmalloc() : 1.preBlock : %X\n", CurLst->preBlock);
    MMPRINT(MM_INFO "xmalloc() : 2.nextBlock : %X\n", CurLst->nextBlock);
    MMPRINT(MM_INFO "xmalloc() : 3.head : %X\n", CurLst->ActMem.head);
    MMPRINT(MM_INFO "xmalloc() : 4.size : %X\n", CurLst->ActMem.size);
    MMPRINT(MM_INFO "xmalloc() : 5.offset : %X\n", CurLst->ActMem.offset);
    MMPRINT(MM_INFO "xmalloc() : 6.boundary : %X\n", CurLst->ActMem.boundary);
    MMPRINT(MM_INFO "xmalloc() : FB Virtuall Address : %X\n", dwDspBufVirtual);
    MMPRINT(MM_INFO "xmalloc() : Current Virtuall Address : %X\n",
            CurrentVirtual);
    MMPRINT(MM_INFO "xmalloc() : FB Virtuall Address End : %X\n", MemBoundary);
    MMPRINT(MM_INFO "xmalloc() : Address allocated : %X\n", mem);
    MMPRINT(MM_INFO "xmalloc() : List Count : %d\n", ++iLstCnt);
  } else {
    mem = Find1stSuitBlock(size, mode);
    if (!mem)
      DETAILPRINT(
          MM_INFO
          "xmalloc() : Out of memory, can't allocate memory anymore.\n");
  };
  return mem;
}
void *xzalloc(size_t size) {
  void *mem = NULL;
  mem = xmalloc(size, MM_FBPHY_MODE);
  memset(mem, 0, size);
  if (mem == NULL)
    DETAILPRINT(MM_INFO "xzalloc() : xzalloc fail.");
  return mem;
}
void *xrealloc(void *ptr, size_t size) {
  void *mem = NULL;
  MemBlock *CurLst;
  if (size == 0) {
    if (ptr)
      xfree(ptr);
    else
      DETAILPRINT(MM_INFO "xrealloc() : Null pointer, call RFX xrealloc()\n");
  } else {
    if (ptr == NULL) {
      mem = xmalloc(size, MM_FBPHY_MODE);
    } else {
      CurLst = (MemBlock *)((int)ptr - iBlockSize);
      if (size > CurLst->ActMem.size) {
        mem = xmalloc(size, MM_FBPHY_MODE);
        memcpy(mem, (void *)CurLst->ActMem.head, CurLst->ActMem.size);
        xfree((void *)CurLst->ActMem.head);
      } else
        mem = (void *)CurLst->ActMem.head;
    };
  };
  return mem;
}
void xfree(void *ptr) {
  MMPRINT(MM_INFO "xfree() : Looking for frame buffer memory : %X\n", ptr);
  if (ptr) {
    MemBlock *CurLst = ptr;
    if ((CurLst->MBKernOffset) >= (u32 *)dwDspBufVirtual &&
        (u32)(CurLst->MBKernOffset) < MemBoundary) {
      if (CurLst->ActMem.ID != RDC_MEM_ID)
        return;
      if (CurLst == FirstBlock) {
        FirstBlock = (MemBlock *)CurLst->nextBlock;
        MMPRINT(MM_INFO "xfree() : First block changed.\n");
      };
      if (CurLst == LastBlock) {
        LastBlock = (MemBlock *)CurLst->preBlock;
        CurrentVirtual = (void *)CurLst->MBKernOffset;
        MMPRINT(MM_INFO "xfree() : CurrentVirtual updated : %X\n",
                CurrentVirtual);
      };
      LatestMod = (MemBlock *)CurLst->preBlock;
      ((MemBlock *)(CurLst->preBlock))->nextBlock = CurLst->nextBlock;
      ((MemBlock *)(CurLst->nextBlock))->preBlock = CurLst->preBlock;
      iounmap(CurLst);
      iLstCnt--;
    };
  };
};
void *xmallocfb(size_t size) { return xmalloc(size, MM_FBKVIRT_MODE); };
void xfreefb(void *ptr) {
  ptr = ((MemBlock *)((u32)ptr - iBlockSize));
  xfree(ptr);
};
