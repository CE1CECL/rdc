#include "../rdcfb.h"
#include "memory.h"

#include "../Dsp/DspCtrl.h"

volatile void* dwDspBufVirtual = NULL; // Virtual address of the beginning of framebuffer
volatile void* CurrentVirtual = NULL;
u32 MemBoundary;

MemBlock *FirstBlock;
MemBlock *LastBlock;
MemBlock *LatestMod;
u32 iBlockSize;
u32 iPageSize;

volatile u32 *pFBBase = (u32*)(0xFFFFFFFF);

u32 iDspBufSize;
u32 iMapSize;

// Screen info.
int iScrnWidth;
int iScrnHeight;

// for debug
u32 iLstCnt;
u32 iMaxLstCnt;

//
// InsertFront()
//
/*
inline void InsertFront(MemBlock *current, MemBlock *new)
{
    MemBlock* PreLst = (MemBlock*)current->preBlock;
    
    new->preBlock  = PreLst;
    new->nextBlock = current;

    current->preBlock = new;
    PreLst->nextBlock = new;
};
*/
//
// InsertBack()
//
/*
inline void InsertBack(MemBlock *current, MemBlock *new)
{
    MemBlock* NxtLst = (MemBlock*)current->nextBlock;
    
    new->nextBlock = NxtLst;
    new->preBlock  = current;

    current->nextBlock = new;
    NxtLst->preBlock   = new;
};
*/

//
// RemoveNode()
//
/*
inline void RemoveNode(MemBlock *current)
{
    ((MemBlock *)(current->preBlock))->nextBlock = current->nextBlock;
    ((MemBlock *)(current->nextBlock))->preBlock = current->preBlock;
};
*/

//
// DspMapMem
// 
u32 DspMapMem(struct fb_info *info)
{
    struct rdcfb_info *par = (struct rdcfb_info *)info->par;

    pFBBase         = (u32*)info->fix.smem_start;
    dwDspBufVirtual = (void *)(DSP_SKIP_ONSCREEN);
    MemBoundary     = (u32) info->fix.smem_len;

    DETAILPRINT(MM_INFO "DspMapMem() : FB mapping base (Physical addr) : 0x%x\n", (u32)pFBBase);
    DETAILPRINT(MM_INFO "DspMapMem() : MM start : 0x%x\n", (u32)dwDspBufVirtual);
    DETAILPRINT(MM_INFO "DspMapMem() : MM end   : 0x%x\n", MemBoundary);

    // Make Alignment
    CurrentVirtual = (u32*)(((unsigned long)dwDspBufVirtual + 31) & ~31);

    // Initialize memory list.
    iBlockSize = sizeof(MemBlock);
    iPageSize  = PAGE_SIZE;
    iBlockSize = (iBlockSize + 31) & ~31;
    FirstBlock = NULL;
    LastBlock  = NULL;
    LatestMod  = NULL;

    iLstCnt = 0;

    // Debug message.
    DETAILPRINT(MM_INFO "DspMapMem() : CurrentVirtual : 0x%x\n", (u32)CurrentVirtual);
    DETAILPRINT(MM_INFO "DspMapMem() : Size of MemBlock after alignment : %u\n", iBlockSize);

    // Set MM flag
    par->bMMInit = true;

    return iBlockSize;
};

//
// DspUnmapMem
//
u32 DspUnmapMem(struct fb_info *info)
{
    struct rdcfb_info *par;
    
    par = (struct rdcfb_info *)info->par;

    par->bMMInit = false;

    return true;
};

//
// Find the 1st suitable space method.
//
void* Find1stSuitBlock(size_t size, u32 mode)
{
    MemBlock* NewLst;
    u32 HiMem, LoMem;
    int Diff;    
    void* mem = NULL;
    MemBlock* CurLst   = LatestMod;
    MemBlock* StartLst = CurLst;
    MemBlock* PreLst   = (MemBlock*)(CurLst->preBlock);
    MemBlock* NxtLst   = (MemBlock*)(CurLst->nextBlock);

    int iSearchCount = 0;

    // If the address of the 1st block isn't equal fb base.
    if ((u32)(FirstBlock->MBKernOffset) > (u32)dwDspBufVirtual)
    {
        Diff = (u32)(FirstBlock->MBKernOffset) - (u32)dwDspBufVirtual;
        if (Diff >= size)
        {
            switch (mode)
            {
                case MM_FBPHY_MODE:
                NewLst = ioremap((u32)dwDspBufVirtual + (u32)pFBBase, iBlockSize);
                break;

                case MM_FBKVIRT_MODE:
                NewLst = ioremap((u32)dwDspBufVirtual + (u32)pFBBase, size);
                break;
            }

            NewLst->MBKernVirtAddr  = (u32*)NewLst;
            NewLst->MBKernOffset    = (u32*)dwDspBufVirtual;
            NewLst->ActMem.head     = (u32*)((u32)dwDspBufVirtual + iBlockSize);
    	    NewLst->ActMem.size     = size - iBlockSize;
    	    NewLst->ActMem.offset   = (u32)NewLst->ActMem.head;
    	    NewLst->ActMem.boundary = (u32*)((u32)dwDspBufVirtual + size);
    	    NewLst->ActMem.ID       = RDC_MEM_ID;
    	    
    	    // Return pointer according to operation mode.
        	switch (mode)
            {
                case MM_FBPHY_MODE:
                mem = (void*)((u32)(NewLst->MBKernOffset) + (u32)pFBBase);
                break;

                case MM_FBKVIRT_MODE:
                mem = (void*)((u32)(NewLst->MBKernVirtAddr) + iBlockSize);
                break;
            }

            //InsertFront(FirstBlock, NewLst);
            PreLst = (MemBlock*)(FirstBlock->preBlock);
    
            NewLst->preBlock  = (u32*)PreLst;
            NewLst->nextBlock = (u32*)FirstBlock;

            FirstBlock->preBlock = (u32*)NewLst;
            PreLst->nextBlock = (u32*)NewLst;
            
            FirstBlock = NewLst;

            MMPRINT(MM_INFO "Find1stSuitBlock() : 1st Block start from dwDspBufVirtual again.\n");
            MMPRINT(MM_INFO "Find1stSuitBlock() : List Count : %d\n", ++iLstCnt);

            return mem;
        };
    };    

    // Searching free space.
    while (1)
    {
        // Check how many times we search the whole list.
        if (iSearchCount)
            break;
    
        HiMem = (u32)(NxtLst->MBKernOffset);
        LoMem = (u32)(CurLst->ActMem.boundary);
        Diff  = HiMem - LoMem;

        MMPRINT(MM_INFO "Find1stSuitBlock() : Current block : %X\n", CurLst);
        MMPRINT(MM_INFO "Find1stSuitBlock() : Next block : %X\n", NxtLst);
        MMPRINT(MM_INFO "Find1stSuitBlock() : HiMem : %X\n", HiMem);
        MMPRINT(MM_INFO "Find1stSuitBlock() : LoMem : %X\n", LoMem);
        MMPRINT(MM_INFO "Find1stSuitBlock() : Size wanted : %d\n", size);
        MMPRINT(MM_INFO "Find1stSuitBlock() : Size got : %d\n", Diff);

        if (Diff >= size && Diff > 0)
        {
            switch (mode)
            {
                case MM_FBPHY_MODE:
                NewLst = ioremap(LoMem + (u32)pFBBase, iBlockSize);
                break;

                case MM_FBKVIRT_MODE:
                NewLst = ioremap(LoMem + (u32)pFBBase, size);
                break;
            }

            NewLst->MBKernVirtAddr  = (u32*)NewLst;
            NewLst->MBKernOffset    = (u32*)LoMem;
            NewLst->ActMem.head     = (u32*)(LoMem + iBlockSize);
    	    NewLst->ActMem.size     = size - iBlockSize;
    	    NewLst->ActMem.offset   = (u32)NewLst->ActMem.head;
    	    NewLst->ActMem.boundary = (u32*)(LoMem + size);
    	    NewLst->ActMem.ID       = RDC_MEM_ID;
    	    
    	    // Return pointer according to operation mode.
        	switch (mode)
            {
                case MM_FBPHY_MODE:
                mem = (void*)((u32)(NewLst->MBKernOffset) + (u32)pFBBase);
                break;

                case MM_FBKVIRT_MODE:
                mem = (void*)((u32)(NewLst->MBKernVirtAddr) + iBlockSize);
                break;
            }

            //InsertBack(CurLst, NewLst);
            NxtLst = (MemBlock*)(CurLst->nextBlock);
    
            NewLst->nextBlock = (u32*)NxtLst;
            NewLst->preBlock  = (u32*)CurLst;

            CurLst->nextBlock = (u32*)NewLst;
            NxtLst->preBlock  = (u32*)NewLst;
            
            MMPRINT(MM_INFO "Find1stSuitBlock() : 0.CurLst (Physical addr) : %X\n", (u32)pFBBase + (u32)NewLst->ActMem.offset - iBlockSize);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 0.CurLst : %X\n", NewLst);
    	    MMPRINT(MM_INFO "Find1stSuitBlock() : 1.preBlock : %X\n", NewLst->preBlock);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 2.nextBlock : %X\n", NewLst->nextBlock);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 3.head : %X\n", NewLst->ActMem.head);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 4.size : %X\n", NewLst->ActMem.size);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 5.offset : %X\n", NewLst->ActMem.offset);
            MMPRINT(MM_INFO "Find1stSuitBlock() : 6.boundary : %X\n", NewLst->ActMem.boundary);
            
            MMPRINT(MM_INFO "Find1stSuitBlock() : List Count : %d\n", ++iLstCnt);
            break;
        }
        else
        {
            CurLst = (MemBlock*)CurLst->nextBlock;
            NxtLst = (MemBlock*)CurLst->nextBlock;
            if (CurLst == StartLst)
                iSearchCount++;
        };
        
    };

    MMPRINT(MM_INFO "Find1stSuitBlock() : Address allocated : %X\n", mem);

    return mem;
};

void* xmalloc(size_t size, u32 mode)
{           
    MemBlock* CurLst;
    u32 CurMemeBoundary;
    void* mem = NULL;
    MemBlock* LastLst = LastBlock;

	// Make alignment.
	size += iBlockSize;
    // Page size alignment.
    size = (size + (iPageSize - 1)) & ~(iPageSize - 1);
    CurMemeBoundary = (u32)CurrentVirtual + (u32)size;

    // Check if the memory boundary is reached.
    // If reached, find free space.
    if (CurMemeBoundary < MemBoundary)
    {
        // kernel doesn't need to access content.
        switch (mode)
        {
            case MM_FBPHY_MODE:
            CurLst = ioremap((u32)CurrentVirtual + (u32)pFBBase, iBlockSize);
            break;

            case MM_FBKVIRT_MODE:
            CurLst = ioremap((u32)CurrentVirtual + (u32)pFBBase, size);
            break;
        }

        // This is the 1st node.
        if (!FirstBlock && !LastBlock)
        {
        	CurLst->preBlock  = (u32*)CurLst;
        	CurLst->nextBlock = (u32*)CurLst;

        	FirstBlock = CurLst;
        	LastBlock  = CurLst;
        	LatestMod  = CurLst;
        }
        else
        {
            //InsertBack(LastLst, CurLst);
            MemBlock* NxtLst = (MemBlock*)LastLst->nextBlock;
    
            CurLst->nextBlock = (u32*)NxtLst;
            CurLst->preBlock  = (u32*)LastLst;

            LastLst->nextBlock = (u32*)CurLst;
            NxtLst->preBlock   = (u32*)CurLst;
        };

        CurLst->MBKernVirtAddr  = (u32*)CurLst;
        CurLst->MBKernOffset    = (u32*)CurrentVirtual;
    	CurLst->ActMem.head     = (u32*)((u32)CurrentVirtual + iBlockSize);
    	CurLst->ActMem.size     = size - iBlockSize;
    	CurLst->ActMem.offset   = (u32)CurLst->ActMem.head;
    	CurLst->ActMem.boundary = (u32*)CurMemeBoundary;
    	CurLst->ActMem.ID       = RDC_MEM_ID;

        // Return pointer according to operation mode.
    	switch (mode)
        {
            case MM_FBPHY_MODE:
            mem = (void*)((u32)(CurLst->MBKernOffset) + (u32)pFBBase);
            break;

            case MM_FBKVIRT_MODE:
            mem = (void*)((u32)(CurLst->MBKernVirtAddr) + iBlockSize);
            break;
        }

    	// Update status.
        CurrentVirtual = (void*)CurMemeBoundary;
        LastBlock      = CurLst;

        MMPRINT(MM_INFO "xmalloc() : 0.CurLst (Physical addr) : %X\n", (u32)pFBBase + (u32)CurLst->ActMem.offset - iBlockSize);
	    MMPRINT(MM_INFO "xmalloc() : 0.CurLst : %X\n", CurLst);
	    MMPRINT(MM_INFO "xmalloc() : 1.preBlock : %X\n", CurLst->preBlock);
        MMPRINT(MM_INFO "xmalloc() : 2.nextBlock : %X\n", CurLst->nextBlock);
        MMPRINT(MM_INFO "xmalloc() : 3.head : %X\n", CurLst->ActMem.head);
        MMPRINT(MM_INFO "xmalloc() : 4.size : %X\n", CurLst->ActMem.size);
        MMPRINT(MM_INFO "xmalloc() : 5.offset : %X\n", CurLst->ActMem.offset);
        MMPRINT(MM_INFO "xmalloc() : 6.boundary : %X\n", CurLst->ActMem.boundary);

        MMPRINT(MM_INFO "xmalloc() : FB Virtuall Address : %X\n",      dwDspBufVirtual);
        MMPRINT(MM_INFO "xmalloc() : Current Virtuall Address : %X\n", CurrentVirtual);
        MMPRINT(MM_INFO "xmalloc() : FB Virtuall Address End : %X\n",  MemBoundary);
        MMPRINT(MM_INFO "xmalloc() : Address allocated : %X\n",        mem);
        MMPRINT(MM_INFO "xmalloc() : List Count : %d\n",               ++iLstCnt);
	}
	else
	{
	    // Currently we use the first suitable block method to find free memory.
	    // New method could be implemented and used by replaceing this.
        mem = Find1stSuitBlock(size, mode);

        if (!mem)
            DETAILPRINT(MM_INFO "xmalloc() : Out of memory, can't allocate memory anymore.\n");
	};

	return mem;
}

void* xzalloc(size_t size)
{
	void* mem = NULL;

	mem = xmalloc(size, MM_FBPHY_MODE);
	memset(mem, 0, size);

	if (mem == NULL)
		DETAILPRINT(MM_INFO "xzalloc() : xzalloc fail.");
		
	return mem;
}

void* xrealloc(void* ptr, size_t size)
{
	void* mem = NULL;
	MemBlock* CurLst;

    // The behavior of realloc()
	if (size == 0)
	{
	    // Not NULL pointer
	    if (ptr)
    	   xfree(ptr);
	    else
           DETAILPRINT(MM_INFO "xrealloc() : Null pointer, call RFX xrealloc()\n");
	}
	else
	{
	   if(ptr == NULL)
	   {
	       mem = xmalloc(size, MM_FBPHY_MODE);
	   }
	   else
	   {
           CurLst = (MemBlock *)((int)ptr - iBlockSize);
           
           // Copy the original content.
           if (size > CurLst->ActMem.size)
           {
               mem = xmalloc(size, MM_FBPHY_MODE);
               memcpy(mem, (void*)CurLst->ActMem.head, CurLst->ActMem.size);
               xfree((void*)CurLst->ActMem.head);
           }
           else
               mem = (void*)CurLst->ActMem.head;
        };
	};

	return mem;
}

void xfree(void* ptr)
{
    MMPRINT(MM_INFO "xfree() : Looking for frame buffer memory : %X\n", ptr);

    // Check if it is frame buffer memory.
    if (ptr)
    {
        MemBlock *CurLst = ptr;
        
    	if ((CurLst->MBKernOffset) >= (u32*)dwDspBufVirtual &&
    	    (u32)(CurLst->MBKernOffset) < MemBoundary)
        {
            // Check if it is our memory
            if (CurLst->ActMem.ID != RDC_MEM_ID)
                return;

            // First block changed.
            if (CurLst == FirstBlock)
            {
                FirstBlock = (MemBlock*)CurLst->nextBlock;
                MMPRINT(MM_INFO "xfree() : First block changed.\n");
            };

            // If the last block will been free. Update LastBlock.
            if (CurLst == LastBlock)
            {
                LastBlock = (MemBlock*)CurLst->preBlock;
                CurrentVirtual = (void*)CurLst->MBKernOffset;
                MMPRINT(MM_INFO "xfree() : CurrentVirtual updated : %X\n", CurrentVirtual);
            };

            LatestMod = (MemBlock*)CurLst->preBlock;
            //RemoveNode(CurLst);
            ((MemBlock *)(CurLst->preBlock))->nextBlock = CurLst->nextBlock;
            ((MemBlock *)(CurLst->nextBlock))->preBlock = CurLst->preBlock;
            iounmap(CurLst);
            iLstCnt--;
        };
    };
};

//
// Kernel Space API for allocating and freeing framebuffer.
//
void* xmallocfb(size_t size)
{
    return xmalloc(size, MM_FBKVIRT_MODE);
};

void xfreefb(void* ptr)
{
    ptr = ((MemBlock *)((u32)ptr - iBlockSize));

    xfree(ptr);
};
