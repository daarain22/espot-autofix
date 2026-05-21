/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


#include "rba_MemLay.h"
#include "rba_MemLay_IbChk.h"
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
#include "BCtl_Target.h"
#endif

#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF
#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetInfTabEntry -
 *
 * search the address of an Infotable elememnt (by ID and ID of the  infoblock)
 *
 * \param   BlkId_u32: start of basis infoblock
 *          xInfTabID_u16: ID of Infotable elememnt
 *          **rba_MemLay_InfTab_EntryPtr: return pointer with address of Infotable elememnt
 *
 * \return             : E_OK, RBA_MEMLAY_FCT_NOT_FOUND, RBA_MEMLAY_BLK_NO_INFTAB
 *
 ***************************************************************************************************
*/
uint32 rba_MemLay_GetInfTabEntry(uint32 BlkId_u32, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr)
{
    uint32 RetVal_u32= RBA_MEMLAY_UNDEF_RESULT;
    uint32 loopend_u32=0;
    uint32 adrLinkChainStart;
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
    adrLinkChainStart = ((uint32)RBA_MEMLAY_START_LINKCHAIN + Target_Boot_Offset_u32);
#else
    adrLinkChainStart = (uint32)RBA_MEMLAY_START_LINKCHAIN;
#endif
    adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) adrLinkChainStart;

    /* Search Block with Id (BlkId_u32) */
    do
    {
        /* MR12 RULE 13.5, 11.6 VIOLATION: no sideeffect, Cast of address to uint32 is OK */
        if((rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst) == E_OK) && (rba_MemLay_IbChk_ChkEcc(adrInfoBlkPnt_pst,0uL) == E_OK))
        {
            /* Only lower byte of Block ID contains value */
            if((BlkId_u32 & 0xFFu) == ((adrInfoBlkPnt_pst->flgBlkID_u32)& 0xFFu))
            {
                RetVal_u32 = rba_MemLay_GetInfTabEntry_BaseFunc(adrInfoBlkPnt_pst, xInfTabID_u16, rba_MemLay_InfTab_EntryPtr, 0);
                loopend_u32=1;
            }
            else
            {
                /* if ID is not equal load address of next InfoBlock */
                /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
                adrInfoBlkPnt_pst=( rba_MemLay_IB_InfoBlk_tst*) adrInfoBlkPnt_pst->adrNextInfoBlk_u32;
            }
        }
        else
        {
            /* leave loop if poiter has no valid flash address */
            RetVal_u32 = RBA_MEMLAY_BLKADR_INVALID;
            loopend_u32=1;
        }
    }
    /* until the last Infoblock or the ID are equal */
    while((adrInfoBlkPnt_pst != NULL_PTR) && (loopend_u32==0u));

    /* Block not found */
    if(loopend_u32==0u)
    {
        /* return value says the block is not found */
        RetVal_u32 = RBA_MEMLAY_BLK_NOT_FOUND;
    }

    return(RetVal_u32);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetInfTabEntry_Address -
 *
 * search the address of an Infotable elememnt (by ID)  in a given infoblock (by address)
 *
 * \param   BlkAddress_u32: start of basis infoblock
 *          xInfTabID_u16: ID of Infotable elememnt
 *          **rba_MemLay_InfTab_EntryPtr: return pointer with address of Infotable elememnt
 *          PtrOffset_u32:  offset if mirror block is used
 *
 * \return             : E_OK, RBA_MEMLAY_FCT_NOT_FOUND, RBA_MEMLAY_BLK_NO_INFTAB
 *
 ***************************************************************************************************
*/
uint32 rba_MemLay_GetInfTabEntry_Address(uint32 BlkAddress_u32, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr, uint32 PtrOffset_u32)
{
    uint32 RetVal_u32= RBA_MEMLAY_BLKADR_INVALID;
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
    adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) BlkAddress_u32;

    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst) == E_OK)
    {
        if(rba_MemLay_IbChk_ChkEcc(adrInfoBlkPnt_pst, PtrOffset_u32) == E_OK)
        {
            if(rba_MemLay_IbChkBlk_Small(BlkAddress_u32, PtrOffset_u32) == E_OK)
            {
                RetVal_u32 = rba_MemLay_GetInfTabEntry_BaseFunc(adrInfoBlkPnt_pst, xInfTabID_u16, rba_MemLay_InfTab_EntryPtr, PtrOffset_u32);
            }
            else
            {
                /* return value says the block is not found */
                RetVal_u32 = RBA_MEMLAY_BLK_NOT_FOUND;
            }
        }
    }

    return(RetVal_u32);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetInfTabEntry_BaseFunc -
 *
 * search the address of an Infotable elememnt (by ID)  in a given infoblock
 *
 * \param   *adrInfoBlkPnt_pst: pointer to start of basis infoblock
 *          xInfTabID_u16: ID of Infotable elememnt
 *          **rba_MemLay_InfTab_EntryPtr: return pointer with address of Infotable elememnt
 *          PtrOffset_u32:  offset if mirror block is used
 *
 * \return             : E_OK, RBA_MEMLAY_FCT_NOT_FOUND, RBA_MEMLAY_BLK_NO_INFTAB
 *
 ***************************************************************************************************
*/
uint32 rba_MemLay_GetInfTabEntry_BaseFunc(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr, uint32 PtrOffset_u32)
{
    uint32 RetVal_u32= RBA_MEMLAY_UNDEF_RESULT;
    uint8 cntrInfTab_u8=0;
    rba_MemLay_InfoTable_tst *adrIBInfoTable_pst;

    /* if the Block is found, set pointer with start address of InfoTable */
    /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
    adrIBInfoTable_pst=(rba_MemLay_InfoTable_tst*)(((uint32)adrInfoBlkPnt_pst->adrInfoTab_u32)+ PtrOffset_u32);
    /* Read out umber of entries in infotable */
    cntrInfTab_u8=adrInfoBlkPnt_pst->nrInfoTab_u8;

    /* Table found? */
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)adrIBInfoTable_pst) == E_OK)
    {
        uint32 cntr_u32;
        /* search for function for all the number of configured entries */
        for(cntr_u32=0; cntr_u32 < cntrInfTab_u8; cntr_u32++)
        {
            /* function found */
            if(xInfTabID_u16==(uint16)adrIBInfoTable_pst->xInfTabID_u16)
            {
                /* copy pointer of entry of Infotable to pointer from function call */
               *rba_MemLay_InfTab_EntryPtr = adrIBInfoTable_pst;
               RetVal_u32=E_OK;

            }
            adrIBInfoTable_pst++;
        }

        /* function not found */
        if(RetVal_u32 == RBA_MEMLAY_UNDEF_RESULT)
        {
            /* return value says the block is found but the fct not*/
            RetVal_u32 = RBA_MEMLAY_FCT_NOT_FOUND;
        }
    }
    else
    {
         RetVal_u32 = RBA_MEMLAY_BLK_NO_INFTAB;
    }

    return(RetVal_u32);
}


#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetLengthFromInfotableEntry -
 *
 * returns the ID content from Infotable elememnt
 *
 * \param   rba_MemLay_InfTab_EntryPtr: pointer to Infotable elememnt
 * \return             : ID
 *
 ***************************************************************************************************
*/
uint16 rba_MemLay_GetContentIdFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr)
{
    uint16 RetVal_u16 = 0;
    rba_MemLay_InfoTable_tst *Ptr;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)rba_MemLay_InfTab_EntryPtr) == E_OK)
    {
        Ptr = rba_MemLay_InfTab_EntryPtr;
        RetVal_u16 = Ptr->xInfTabID_u16;
    }

    return(RetVal_u16);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetLengthFromInfotableEntry -
 *
 * returns the lenght content from Infotable elememnt
 *
 * \param   rba_MemLay_InfTab_EntryPtr: pointer to Infotable elememnt
 * \return             : length in byte
 *
 ***************************************************************************************************
*/
uint16 rba_MemLay_GetLengthFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr)
{
    uint16 RetVal_u16 = 0;
    rba_MemLay_InfoTable_tst *Ptr;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)rba_MemLay_InfTab_EntryPtr) == E_OK)
    {
        Ptr = rba_MemLay_InfTab_EntryPtr;
        RetVal_u16 = Ptr->xInfTabLenght_u16;
    }
    return(RetVal_u16);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetFormatIDFromInfotableEntry -
 *
 * returns the format content from Infotable elememnt
 *
 * \param   rba_MemLay_InfTab_EntryPtr: pointer to Infotable elememnt
 * \return             : format
 *
 ***************************************************************************************************
*/
uint16 rba_MemLay_GetFormatIDFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr)
{
    uint16 RetVal_u16 = 0;
    rba_MemLay_InfoTable_tst *Ptr;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)rba_MemLay_InfTab_EntryPtr) == E_OK)
    {
        Ptr = rba_MemLay_InfTab_EntryPtr;
        RetVal_u16 = Ptr->xInfTabFormat_u16;
    }
    return(RetVal_u16);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_GetAddresPtrFromInfotableEntry -
 *
 * returns the address content from Infotable elememnt
 *
 * \param   rba_MemLay_InfTab_EntryPtr: pointer to Infotable elememnt
 * \return             : address
 *
 ***************************************************************************************************
*/
void* rba_MemLay_GetAddresPtrFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr)
{
    void* RetVal_pv = NULL_PTR;
    rba_MemLay_InfoTable_tst *Ptr;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)rba_MemLay_InfTab_EntryPtr) == E_OK)
    {
        Ptr = rba_MemLay_InfTab_EntryPtr;
        RetVal_pv = Ptr->adrInfTabCont_pv;
    }
    return(RetVal_pv);
}
#endif
#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"

/*#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF*/
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
