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

#define RBA_MEMLAY_IBCHK
#include "rba_MemLay.h"
#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
#include "BCtl_Crc.h"
#else
#include "Crc.h"
#endif
/*#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF*/
#endif
#include "rba_Reg.h"
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
#include "BCtl_Target.h"
#endif
#include RBA_REG_DMA_H

rba_MemLay_IbChk_ResultTable_tst  rba_MemLay_IbChk_ResultTable_st[RBA_MEMLAY_IBCHK_MAX_NUMMER];
static uint32 rba_MemLay_DummyBuffer_u32;

#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF

#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"

/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk -
 *
 * check the integrity of all infoblock
 * detailed results where stored into rba_MemLay_IbChk_ResultTable_st
 *
 * \param   rba_MemLay_IbChk_CS_Mask_u16: mask for timeslot where CheckSum where compared
 * \return             :
 *
 ***************************************************************************************************
*/
void rba_MemLay_IbChk(uint16 rba_MemLay_IbChk_CS_Mask_u16)
{
    uint32 adrLinkChainStart;
    uint8 cntrInfTab_u8=0;
    uint8 cnt_u8;
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;

#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
    adrLinkChainStart = ((uint32)RBA_MEMLAY_START_LINKCHAIN + Target_Boot_Offset_u32);
#else
    adrLinkChainStart = (uint32)RBA_MEMLAY_START_LINKCHAIN;
#endif
    /* MISRA RULE 11.3 VIOLATION: Cast of start address of structure to pointer of structure */
    adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) adrLinkChainStart;

    /* Loop all blocks */
    do
    {
        rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_ADR_NEXT_IB;
        /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
        if(rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst) == E_OK)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
            rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].adrTestBlkStart_u32=(uint32) adrInfoBlkPnt_pst;
            rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_ECC;
            if(rba_MemLay_IbChk_ChkEcc(adrInfoBlkPnt_pst, 0) == E_OK)
            {
                rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_ENDLESS_LOOP;
                /* Check for  a circular LinkChain, to avoid endless loop */
                for(cnt_u8=0;cnt_u8 < cntrInfTab_u8;cnt_u8++)
                {
                    if(rba_MemLay_IbChk_ResultTable_st[cnt_u8].adrTestBlkStart_u32 == (uint32) adrInfoBlkPnt_pst->adrNextInfoBlk_u32)
                    {
                        rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ENDLESS_LOOP;
                        return;
                    }
                }
                (void)rba_MemLay_IbChkBlk(&rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8],rba_MemLay_IbChk_CS_Mask_u16);
                /* load address of next infoblock into pointer and increase the number of blocks */
                /* MISRA RULE 11.3 VIOLATION: Cast of start address of structure to pointer of structure */
                adrInfoBlkPnt_pst=( rba_MemLay_IB_InfoBlk_tst*) adrInfoBlkPnt_pst->adrNextInfoBlk_u32;
                cntrInfTab_u8++;
            }
            else
            {
                rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ECC;
                adrInfoBlkPnt_pst = NULL_PTR;
            }

        }
        else
        {
            rba_MemLay_IbChk_ResultTable_st[cntrInfTab_u8].flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ADR_NEXT_IB;
            adrInfoBlkPnt_pst = NULL_PTR;
        }
    }
    /* until the last Infoblock  */
    while((adrInfoBlkPnt_pst != NULL_PTR) && (cntrInfTab_u8 < RBA_MEMLAY_IBCHK_MAX_NUMMER));
    return;
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkBlk -
 *
 * check the integrity of an infoblock (all possible test)
 * detailed results where stored into rba_MemLay_IbChk_TableEntry_pst
 *
 * \param   *rba_MemLay_IbChk_TableEntry_pst: pointer to result structure
 *          rba_MemLay_IbChk_CS_Mask_u16: mask for timeslot where CheckSum where compared
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkBlk(rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint16 rba_MemLay_IbChk_CS_Mask_u16)
{
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst=NULL_PTR;
    uint8 tmpVal_u8;
    uint8 RetVal_u8=E_OK;

    /* read start address of infoblock from table */
    /* MISRA RULE 11.3 VIOLATION: Cast of start address of structure to pointer of structure */
    adrInfoBlkPnt_pst= (rba_MemLay_IB_InfoBlk_tst*) rba_MemLay_IbChk_TableEntry_pst->adrTestBlkStart_u32;

    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst) == E_OK)
    {
        /* store Block Id into Table */
        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkID_u32 = adrInfoBlkPnt_pst->flgBlkID_u32;

        /* Check CRC32 over Prolog and ChecksumBlocks */
        tmpVal_u8 = rba_MemLay_IbChkCRCProLog(adrInfoBlkPnt_pst, rba_MemLay_IbChk_TableEntry_pst, 0);
        RetVal_u8 |= tmpVal_u8;

        /* Check Endpattern at configured address */
        tmpVal_u8 = rba_MemLay_IbChkValidPattern(adrInfoBlkPnt_pst, rba_MemLay_IbChk_TableEntry_pst);
        RetVal_u8 |= tmpVal_u8;

        /* Check Checksum from the ChecksumBlocks */
        tmpVal_u8 = rba_MemLay_IbChkCheckSumBlock(adrInfoBlkPnt_pst, rba_MemLay_IbChk_TableEntry_pst, rba_MemLay_IbChk_CS_Mask_u16);
        RetVal_u8 |= tmpVal_u8;

        /* Check Compatibilty */
        tmpVal_u8 = rba_MemLay_IbChkCompatibility(adrInfoBlkPnt_pst, rba_MemLay_IbChk_TableEntry_pst);
        RetVal_u8 |= tmpVal_u8;
    }
    else
    {
        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ADR_NEXT_IB;
        RetVal_u8 = E_NOT_OK;
    }

    return(RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkBlk_Small -
 *
 * check fast the integrity of an infoblock (not all possible test)
 *
 * \param  IbChkBlk_Addr_u32: address of infoblock
 *          PtrOffset_u32: offset if mirror block is used
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkBlk_Small(uint32 IbChkBlk_Addr_u32, uint32 PtrOffset_u32)
{
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
    uint8 tmpVal_u8;
    uint8 RetVal_u8=E_OK;
    rba_MemLay_IbChk_ResultTable_tst rba_MemLay_IbChk_TableEntrySmall_pst;

    /* read start address of infoblock from table */
    /* MISRA RULE 11.3 VIOLATION: Cast of start address of structure to pointer of structure */
    adrInfoBlkPnt_pst= (rba_MemLay_IB_InfoBlk_tst*) IbChkBlk_Addr_u32;

    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst) == E_OK)
    {

        /* Check CRC32 over Prolog and ChecksumBlocks */
        tmpVal_u8 = rba_MemLay_IbChkCRCProLog(adrInfoBlkPnt_pst, &rba_MemLay_IbChk_TableEntrySmall_pst, PtrOffset_u32);
        RetVal_u8 |= tmpVal_u8;

        /* Check Endpattern at configured address */
        tmpVal_u8 = rba_MemLay_IbChkValidPattern(adrInfoBlkPnt_pst, &rba_MemLay_IbChk_TableEntrySmall_pst);
        RetVal_u8 |= tmpVal_u8;

    }
    else
    {
        RetVal_u8 = E_NOT_OK;
    }
    return(RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkCRCProLog -
 *
 * Compare the checksum of the prolog which is given in the hex file with the result of an actual calculation
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 *          *rba_MemLay_IbChk_TableEntry_pst: pointer to result structure
 *          PtrOffset_u32: offset if mirror block is used
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkCRCProLog(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint32 PtrOffset_u32)
{
    uint8 RetVal_u8=E_OK;
    uint8 nrCheckSumBlk_u8;
    uint32 dataLocalCrc_u32;
    uint32 adrHexModCrc_u32;
    uint32 *dataHexModCrc_pu32;
    uint32 tmpSize_u32;

    rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_CRC_PROLOG;

    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdrRange((uint32)adrInfoBlkPntSub_pst,(((uint32)adrInfoBlkPntSub_pst)+ RBA_MEMLAY_IBCHK_SIZE_PROLOG) - 1u ) == E_OK)
    {
        /* calc CRC32 over Prolog and number of ChecksumBlocks*/
        nrCheckSumBlk_u8=adrInfoBlkPntSub_pst->nrCSEntries_u8;
        /* calc size of prolog */
        tmpSize_u32=(uint32)(RBA_MEMLAY_IBCHK_SIZE_PROLOG - RBA_MEMLAY_IBCHK_SIZE_INVALPAT) + (nrCheckSumBlk_u8*(uint32)RBA_MEMLAY_IBCHK_SIZE_CS_BLK);
        /* calc pointer on hexmod CRC32 result*/
        /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
        adrHexModCrc_u32=(uint32)adrInfoBlkPntSub_pst + tmpSize_u32 + RBA_MEMLAY_IBCHK_SIZE_INVALPAT;

        /* Check that end address for CRC calculation is smaller than Epilog start address (fault check) */
        if((uint32)adrHexModCrc_u32 < ((uint32)(adrInfoBlkPntSub_pst->adrPtEpilog_u32) + PtrOffset_u32))
        {
            /*calc CRC32 over prolog, excluding Validpattern */
            /* MISRA RULE 11.4 VIOLATION: Cast o different pointer is needed */
            dataLocalCrc_u32=Crc_CalculateCRC32((const uint8  *const)adrInfoBlkPntSub_pst+RBA_MEMLAY_IBCHK_SIZE_INVALPAT,tmpSize_u32,0xFFFFFFFFuL,TRUE);
            /*read HexMod CRC32 value from flash */
            /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on address is OK */
            dataHexModCrc_pu32=(uint32*)adrHexModCrc_u32;
            /* compate the CRC32 results and generate error info if needed */
            if(dataLocalCrc_u32 != *dataHexModCrc_pu32)
            {
                rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32|= RBA_MEMLAY_IBCHK_CRC_PROLOG;
                RetVal_u8=E_NOT_OK;
            }
        }
        else
        {
            rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32|= RBA_MEMLAY_IBCHK_RANGE_PROLOG;
            RetVal_u8=E_NOT_OK;
        }

    }
    else
    {
        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32|= RBA_MEMLAY_IBCHK_ADR_PROLOG;
        RetVal_u8=E_NOT_OK;
    }


    return (RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkValidPattern -
 *
 * Compare the valid pattern in the infoblock to have the correct value
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 *          *rba_MemLay_IbChk_TableEntry_pst: pointer to result structure
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkValidPattern(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst)
{
    uint8  RetVal_u8=E_OK;
    uint8  cntrCompElmt_u8;
    uint32 dataResult_u32;
    uint32 ValidPattern_u32[64] = RBA_MEMLAY_IB_VALID_VAL;

    rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_END_PATTERN;

    /* start of infoblock (valid pattern) is located in flash */
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    if(rba_MemLay_IbChk_ValidateAdrRange((uint32)adrInfoBlkPntSub_pst,((uint32)adrInfoBlkPntSub_pst)+ (RBA_MEMLAY_IBCHK_SIZE_PROLOG - 1u)) == E_OK)
    {
        /* check all 64 byte of valid pattern to be equal */
        for (cntrCompElmt_u8=0; cntrCompElmt_u8<=63; cntrCompElmt_u8++)
        {
            dataResult_u32=ValidPattern_u32[cntrCompElmt_u8];
            if(dataResult_u32 != adrInfoBlkPntSub_pst->xValidPattern_u32[cntrCompElmt_u8])
            {
                rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32|= RBA_MEMLAY_IBCHK_END_PATTERN;
                RetVal_u8 = E_NOT_OK;
            }
        }
    }
    else
    {
        RetVal_u8 = E_NOT_OK;
        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32|= RBA_MEMLAY_IBCHK_ADDR_VALID_PAT;
    }


    return(RetVal_u8);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkCheckSumBlock -
 *
 * Calculate the checksum over the ranges in the checksum blocks for the given section and compate it with the stored results.
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 *          *rba_MemLay_IbChk_TableEntry_pst: pointer to result structure
 *          rba_MemLay_IbChk_CS_Mask_u16: mask for timeslot where check to be executed
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkCheckSumBlock(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint16 rba_MemLay_IbChk_CS_Mask_u16)
{
    uint8 idxChSumAlgo_u8;
    uint8 RetVal_u8=E_OK;
    uint8 nrCheckSumBlk_u8;
    uint8 cnt_u8;
    uint8 tmpAdrChk_Result_u8;
    uint32 tmpData_u32;
    uint32 tmpSize_u32;
    uint32 *tmpHexM_u32;
    uint32 adrChkSumBlk_u32;
    uint16 flgChkSumMask_u16;
    uint32 cnt1_u32;
    uint32 *tmpAddr_u32;
    uint32 tmpAddrCrc_u32;
    uint32 tmpDmaResult_u32;
    boolean tmpState_b;
    rba_MemLay_IB_CSBlkTab_tst *adrCsBlkPntSub_pst;
    tmpState_b = TRUE;
    /* Check the Checksums of the Checksum Blocks */
    nrCheckSumBlk_u8 = adrInfoBlkPntSub_pst->nrCSEntries_u8;
    /* calc pointer on first checksum block */
    /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
    adrChkSumBlk_u32=(uint32)adrInfoBlkPntSub_pst+RBA_MEMLAY_IBCHK_SIZE_PROLOG;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on structure address is OK */
    adrCsBlkPntSub_pst=(rba_MemLay_IB_CSBlkTab_tst*) adrChkSumBlk_u32;

    if(nrCheckSumBlk_u8 == 0)
    {
        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_CHECKSUM_NUM_0;
        RetVal_u8=E_NOT_OK;
    }
    else
    {
        /* for each CS-Block */
        for(cnt_u8=0;cnt_u8<nrCheckSumBlk_u8;cnt_u8++)
        {
            tmpDmaResult_u32 = 0;
            /* validate address of start, end and result pointer */
            /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
            tmpAdrChk_Result_u8 = E_OK;
            tmpAdrChk_Result_u8 = rba_MemLay_IbChk_ValidateAdr((uint32) adrCsBlkPntSub_pst);
            if(tmpAdrChk_Result_u8 == E_OK)
            {
                tmpAdrChk_Result_u8 |= rba_MemLay_IbChk_ValidateAdrRange((uint32) adrCsBlkPntSub_pst->adrCSStart_pu32, (uint32)adrCsBlkPntSub_pst->adrCSEnd_u32);
                tmpAdrChk_Result_u8 |= rba_MemLay_IbChk_ValidateAdr(adrCsBlkPntSub_pst->adrCSVal_u32);
            }

            rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_ADR_CHECKBLOCK;

            /* checksum calculation */
            if(tmpAdrChk_Result_u8 == E_OK)
            {
                rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_CHECKSUM_BLK;
                idxChSumAlgo_u8=adrCsBlkPntSub_pst->idxCSAlgo_u8;
                flgChkSumMask_u16=adrCsBlkPntSub_pst->flgCSCalcTime_u16;
                /*calculate CRC32 and compare results*/
                /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on address is OK */
                tmpHexM_u32=(uint32*)adrCsBlkPntSub_pst->adrCSVal_u32;
                /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
                tmpSize_u32=((uint32)adrCsBlkPntSub_pst->adrCSEnd_u32 + (uint32) 1u) - (uint32)adrCsBlkPntSub_pst->adrCSStart_pu32;
                tmpAddr_u32= (uint32*) (adrCsBlkPntSub_pst->adrCSStart_pu32);
                tmpData_u32 = 0xFFFFFFFFuL;
                if((idxChSumAlgo_u8 & 0x80u)!=0u)
                {
                    tmpDmaResult_u32 = rba_MemLay_Dma((uint32)adrCsBlkPntSub_pst->adrCSStart_pu32,tmpSize_u32);
                }
                if((tmpDmaResult_u32 == 0u) && ((rba_MemLay_IbChk_CS_Mask_u16 & flgChkSumMask_u16) > 0u))
                {
                    if((idxChSumAlgo_u8 == RBA_MEMLAY_CRC32) || (idxChSumAlgo_u8 == RBA_MEMLAY_CRC32_ECC_SAFE))
                    {
                        if(tmpSize_u32 > RBA_MEMLAY_CRC_CALCSIZE)
                        {
                            tmpAddrCrc_u32 = (uint32) tmpAddr_u32;

                            while(tmpSize_u32 > RBA_MEMLAY_CRC_CALCSIZE)
                            {
                                /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
                                tmpData_u32 = Crc_CalculateCRC32((const uint8  *const)tmpAddrCrc_u32,RBA_MEMLAY_CRC_CALCSIZE,tmpData_u32,tmpState_b);
                                tmpState_b = FALSE;
                                tmpSize_u32 = tmpSize_u32 - RBA_MEMLAY_CRC_CALCSIZE;
                                tmpAddrCrc_u32 = tmpAddrCrc_u32 + RBA_MEMLAY_CRC_CALCSIZE;
                                RBA_MEMLAY_SERVE_WDT_NORMAL
                                RBA_MEMLAY_SERVE_WDT_SAFETY
                            };
                            /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
                            tmpData_u32 = Crc_CalculateCRC32((const uint8  *const)tmpAddrCrc_u32,tmpSize_u32,tmpData_u32,FALSE);
                            tmpState_b = TRUE;
                        }
                        else
                        {
                            /* MISRA RULE 11.4 VIOLATION: Cast o different pointer is needed */
                            tmpData_u32 = Crc_CalculateCRC32((const uint8  *const)tmpAddr_u32,tmpSize_u32,0xFFFFFFFFuL,TRUE);
                        }
                    }
                    else if(idxChSumAlgo_u8 == RBA_MEMLAY_ADD32)
                    {
                        uint32* tmpAddr_pu32 = (uint32*)tmpAddr_u32;
                        tmpSize_u32 /= 4u;
                        for(cnt1_u32 = 0u; cnt1_u32 < tmpSize_u32 ; cnt1_u32++)
                        {
                            tmpData_u32 += *tmpAddr_pu32;
                            tmpAddr_pu32++;
                        }
                    }
                    else if(idxChSumAlgo_u8 == RBA_MEMLAY_ADD16)
                    {
                        /* MISRA RULE 11.4 VIOLATION: Cast o different pointer is needed */
                        uint16* tmpAddr_pu16 = (uint16*)tmpAddr_u32;
                        tmpSize_u32 /= 2u;
                        for(cnt1_u32 = 0; cnt1_u32 < tmpSize_u32 ; cnt1_u32++)
                        {
                            tmpData_u32 += *tmpAddr_pu16;
                            tmpAddr_pu16++;
                        }
                    }
                    else if(idxChSumAlgo_u8 == RBA_MEMLAY_ADD8)
                    {
                        /* MISRA RULE 11.4 VIOLATION: Cast o different pointer is needed */
                        uint8* tmpAddr_pu8 = (uint8*)tmpAddr_u32;
                        for(cnt1_u32 = 0; cnt1_u32 < tmpSize_u32 ; cnt1_u32++)
                        {
                            tmpData_u32 += *tmpAddr_pu8;
                            tmpAddr_pu8++;
                        }
                    }
                    else
                    {
                        /* not supported algorythm ID */
                        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_CHECKSUM_ALGO;
                        RetVal_u8 = E_NOT_OK;
                    }

                    /* compare results */
                    if(tmpData_u32 != *tmpHexM_u32)
                    {
                        rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_CHECKSUM_BLK;
                        RetVal_u8 = E_NOT_OK;
                    }
                }
            }
            else
            {
                rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ADR_CHECKBLOCK;
                RetVal_u8 = E_NOT_OK;
            }
            adrCsBlkPntSub_pst++;
        }
    }
    return (RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChkCompatibility -
 *
 * Check if the Compatibility value of this section stored in infoblock is equal to the refence compatibility value in reference section.
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 *          *rba_MemLay_IbChk_TableEntry_pst: pointer to result structure
 * \return             : E_NOT_OK, E_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChkCompatibility(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst)
{
    uint8  RetVal_u8=E_OK;
    rba_MemLay_uint64_t ValueCompID_CurBlk_u64;
    rba_MemLay_uint64_t *ValueCompID_RefBlk_u64;
    uint32 adCompChkBlk_u32;

    /* load value of comp ID and address of reference comp ID */
    ValueCompID_CurBlk_u64=(rba_MemLay_uint64_t)adrInfoBlkPntSub_pst->CompRef_u64;
    adCompChkBlk_u32=(uint32)adrInfoBlkPntSub_pst->adrCompIDRef_u32;
    rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_ADR_COMP;

    /* validate address of reference comp id*/
    if(rba_MemLay_IbChk_ValidateAdr(adCompChkBlk_u32) == E_OK)
    {
        /* calculation only if not default pattern */
        if(ValueCompID_CurBlk_u64 != RBA_MEMLAY_IB_VALID_COMP)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on address is OK */
            ValueCompID_RefBlk_u64=(rba_MemLay_uint64_t*)adCompChkBlk_u32;
            rba_MemLay_IbChk_TableEntry_pst->flgTestBlkState_u32 |= RBA_MEMLAY_IBCHK_COMPATIBILITY;
            /*compare the values */
            if(*ValueCompID_RefBlk_u64 != ValueCompID_CurBlk_u64)
            {
                rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_COMPATIBILITY;
                RetVal_u8 = E_NOT_OK;
            }
        }
    }
    else
    {
        /* error only if not default pattern */
        if(adCompChkBlk_u32 != RBA_MEMLAY_IB_PATTERN)
        {
            rba_MemLay_IbChk_TableEntry_pst->flgTestBlkError_u32 |= RBA_MEMLAY_IBCHK_ADR_COMP;
            RetVal_u8 = E_NOT_OK;
        }
    }

    return (RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_GetIB_ID -
 *
 * Get BlockID from Infoblock by valid address
 *
 * \param   adrInfoBlock_u32: address of infoblock
 * \return             : ID of infoblock
 *
 ***************************************************************************************************
*/
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
uint32 rba_MemLay_IbChk_GetIB_ID(uint32 adrInfoBlock_u32)
{
    uint32 RetVal_u32=0;
    uint32 TestPattern_u32;
    if(rba_MemLay_IbChk_ValidateAdr(adrInfoBlock_u32)== E_OK)
    {
        rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
        /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on address is OK */
        adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) adrInfoBlock_u32;
        TestPattern_u32=adrInfoBlkPnt_pst->xValidPattern_u32[0];
        if(TestPattern_u32 == 0xDEADBEEFuL)
        {
            RetVal_u32=adrInfoBlkPnt_pst->flgBlkID_u32;
        }
    }

    return(RetVal_u32);
}
#endif

/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_Get_NextIB_Adr -
 *
 * Get address of next Infoblock from Infoblock by valid address
 *
 * \param   ID_InfoBlock_u8: ID of infoblock
 * \return             : start address of a next section
 *
 ***************************************************************************************************
*/
uint32 rba_MemLay_IbChk_Get_NextIB_Adr(uint32 adrInfoBlock_u32)
{
    uint32 RetVal_u32=0;
    uint32 TestPattern_u32;
    if(rba_MemLay_IbChk_ValidateAdr(adrInfoBlock_u32)== E_OK)
    {
        rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
        /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on address is OK */
        adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) adrInfoBlock_u32;
        TestPattern_u32=adrInfoBlkPnt_pst->xValidPattern_u32[0];
        if(TestPattern_u32 == 0xDEADBEEFuL)
        {
            RetVal_u32=adrInfoBlkPnt_pst->adrNextInfoBlk_u32;
        }
    }

    return(RetVal_u32);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_GetIB_Adr -
 *
 * Return the start address of a section, which is given with section identifier.
 *
 * \param   ID_InfoBlock_u8: ID of infoblock
 * \return             : start address of a section
 *
 ***************************************************************************************************
*/
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
uint32 rba_MemLay_IbChk_GetIB_Adr(uint8 ID_InfoBlock_u8)
{
    uint32 Ret_Val_u32=0;
    uint8 ID_CurInfoBlock_u8;
    uint8 cntrInfTab_u8=0;
    rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst;
    /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
    adrInfoBlkPnt_pst = (rba_MemLay_IB_InfoBlk_tst*) RBA_MEMLAY_START_LINKCHAIN;

    /* loop with pointer on infoblock*/
    do
    {
        /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
        if(rba_MemLay_IbChk_ValidateAdr((uint32)adrInfoBlkPnt_pst)== E_OK)
        {
            ID_CurInfoBlock_u8=(uint8)(adrInfoBlkPnt_pst->flgBlkID_u32&0xFFuL);
            if(ID_CurInfoBlock_u8 == ID_InfoBlock_u8)
            {
                /* load address of fitting infoblock */
                /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
                Ret_Val_u32=(uint32)adrInfoBlkPnt_pst;
            }
            // load address of next infoblock into pointer and increase the number of blocks
            /* MISRA RULE 11.3 VIOLATION: Cast of address to pointer on struct is OK */
            adrInfoBlkPnt_pst=( rba_MemLay_IB_InfoBlk_tst*) adrInfoBlkPnt_pst->adrNextInfoBlk_u32;
            cntrInfTab_u8++;
        }

    }
    while((adrInfoBlkPnt_pst != NULL_PTR) && (cntrInfTab_u8 < RBA_MEMLAY_IBCHK_MAX_NUMMER) && (Ret_Val_u32 == 0uL));
    return(Ret_Val_u32);
}
#endif
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_ValidateAdr -
 *
 * Check that the address  given by the input paramenter is in one physical flash section.
 *
 * \param   adrCheckVal_u32: address to check
 * \return             : E_OK, E_NOT_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChk_ValidateAdr(uint32 adrCheckVal_u32)
{
    uint8  RetVal_u8=E_NOT_OK;
    uint32 cntr_u32=0;
    const rba_MemLay_LayOutArr_tst* adrValidLayOutArr_pst;
    adrValidLayOutArr_pst = &rba_MemLay_LayOutArr_cas[0];

    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_LayOutArr_cas)/sizeof(rba_MemLay_LayOutArr_cas[0])) ; cntr_u32++)
    {
        if((adrValidLayOutArr_pst->adrSecStart_u32 <= adrCheckVal_u32 )&&(adrCheckVal_u32 <= adrValidLayOutArr_pst->adrSecEnd_u32))
        {
            RetVal_u8=E_OK;
        }
        adrValidLayOutArr_pst++;
    }
    return(RetVal_u8);
}
/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_ValidateAdrRange -
 *
 * Check that the address range given by the input paramenters is in one physical flash section.
 *
 * \param   adrCheckStartVal_u32: start address
 * \param   adrCheckEndVal_u32  : end address
 * \return             : E_OK ,E_NOT_OK
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChk_ValidateAdrRange(uint32 adrCheckStartVal_u32, uint32 adrCheckEndVal_u32)
{
    uint8  RetVal_u8=E_NOT_OK;
    uint32 cntr_u32=0;
    const rba_MemLay_LayOutArr_tst* adrValidLayOutArr_pst;
    adrValidLayOutArr_pst = &rba_MemLay_LayOutArr_cas[0];

    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_LayOutArr_cas)/sizeof(rba_MemLay_LayOutArr_cas[0])) ; cntr_u32++)
    {
        if((adrValidLayOutArr_pst->adrSecStart_u32 <= adrCheckStartVal_u32 )&&(adrCheckStartVal_u32 <= adrValidLayOutArr_pst->adrSecEnd_u32))
        {
            if((adrValidLayOutArr_pst->adrSecStart_u32 <= adrCheckEndVal_u32 )&&(adrCheckEndVal_u32 <= adrValidLayOutArr_pst->adrSecEnd_u32))
            {
                RetVal_u8=E_OK;
            }
        }
        adrValidLayOutArr_pst++;
    }
    return(RetVal_u8);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_ChkEcc - checks if epilog or prolog of a infoblock has ECC errors
 *
 * Check that the prolog and epilog from have a valid ECC. the value of adrCheckVal_u32 must be the start address of a prolog
 * Attention: this function is only functional for BootCtrl or CB
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 * \param   PtrOffset_u32: offset if mirror block is used
 * \return             : E_OK no ecc error
 *                       E_NOT_OK ecc error
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChk_ChkEcc(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, uint32 PtrOffset_u32)
{
    uint8  RetVal_u8=E_OK;
	#if((RBA_MEMLAY_MAKE_ENVIRONMENT == CB) || (RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL))
    RetVal_u8 = rba_MemLay_IbChk_ChkEccInt(adrInfoBlkPntSub_pst, PtrOffset_u32);
    #else
    RBA_BSWSRV_PARAM_UNUSED(adrInfoBlkPntSub_pst);
    RBA_BSWSRV_PARAM_UNUSED(PtrOffset_u32);
    #endif

    return(RetVal_u8);
}


/**
 ***************************************************************************************************
 * \brief rba_MemLay_IbChk_ChkEccInt - checks if epilog or prolog of a infoblock has ECC errors
 *
 * Check that the prolog and epilog from have a valid ECC. the value of adrCheckVal_u32 must be the start address of a prolog
 * Attention: this function is only functional for EcuSecu (HSM ReProg)
 *
 * \param   *adrInfoBlkPntSub_pst: pointer basis infoblock
 * \param   PtrOffset_u32: offset if mirror block is used
 * \return             : E_OK no ecc error
 *                       E_NOT_OK ecc error
 *
 ***************************************************************************************************
*/
uint8 rba_MemLay_IbChk_ChkEccInt(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, uint32 PtrOffset_u32)
{
    uint8  RetVal_u8=E_OK;
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != ASW)
    uint8  nrCheckSumBlk_u8;
    uint32 adrStartChk_u32;
    uint32 SizeChk_u32;
    uint32 ResChk_u32;

    /* MISRA RULE 11.3 VIOLATION: Cast of pointer from start address of structure to uint32 is needed */
    adrStartChk_u32=((uint32)adrInfoBlkPntSub_pst);
    SizeChk_u32=RBA_MEMLAY_IBCHK_SIZE_PROLOG;

    /* Check basisblock of prolog */
    ResChk_u32 = rba_MemLay_Dma(adrStartChk_u32, SizeChk_u32);

    /*basisblock of prolog has no ecc error*/
    if(ResChk_u32 == 0)
    {
        /* Check the Checksums of the Checksum Blocks */
        nrCheckSumBlk_u8 = adrInfoBlkPntSub_pst->nrCSEntries_u8;
        adrStartChk_u32 += RBA_MEMLAY_IBCHK_SIZE_PROLOG;
        SizeChk_u32 = (nrCheckSumBlk_u8*(uint32)RBA_MEMLAY_IBCHK_SIZE_CS_BLK) + 8;
        if((nrCheckSumBlk_u8 != 0) && (nrCheckSumBlk_u8 != 0xFF))
        {
             ResChk_u32 |= rba_MemLay_Dma(adrStartChk_u32, SizeChk_u32);
        }
        else
        {
            ResChk_u32 |= E_NOT_OK;
        }

        /* Check the epilog */
        adrStartChk_u32 = ((adrInfoBlkPntSub_pst->adrPtEpilog_u32)+ PtrOffset_u32);
        SizeChk_u32 = sizeof(rba_MemLay_IB_Epilog_tst);
        if(E_OK == rba_MemLay_IbChk_ValidateAdrRange(adrStartChk_u32,((adrStartChk_u32 + SizeChk_u32) - 1)))
        {
             ResChk_u32 |= rba_MemLay_Dma(adrStartChk_u32, SizeChk_u32 );
        }
        else
        {
            ResChk_u32 |= E_NOT_OK;
        }

    }
    /* if an error occurs ste the ret val on E_NOT_OK */
    if(ResChk_u32 != 0)
    {
        RetVal_u8 = E_NOT_OK;
    }
#else
    RBA_BSWSRV_PARAM_UNUSED(adrInfoBlkPntSub_pst);
    RBA_BSWSRV_PARAM_UNUSED(PtrOffset_u32);
#endif
    return(RetVal_u8);
}

/**
 ***************************************************************************************************
 * \brief rba_MemLay_Dma - checks if area has ECC errors
 *
 * check an area by coping with DMA into a variable and check after if an ECC error is occured
 * Attention: this function is only functional for BootCtrl or CB
 *
 * \param   StartDma_u32: Start address of check
 * \param   SizeDma_u32: End address of check
 * \return             : 0 no ecc error else error
 *
 ***************************************************************************************************
*/
uint32 rba_MemLay_Dma(uint32 StartDma_u32, uint32 SizeDma_u32)
{
    uint32 Result_u32 = 0;
    uint32 ct_u32;

    StartDma_u32 = StartDma_u32 & 0xFFFFFFFCuL;
    SizeDma_u32 = SizeDma_u32 & 0xFFFFFFFCuL;

    if(SizeDma_u32 > 0uL)
    {
#   if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        // set pointer to TCD of RX channel
        rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst = &eDMA_0.TCD[2];

        /* MR12 RULE 10.7 VIOLATION: no cast needed */
        xTcd_pst->SADDR = (uint32)StartDma_u32;
        xTcd_pst->ATTR  =
            ((0u << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)      // source: no circular buffer
           | (2u << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)     // source: 2 = 32Bit, 3 = 64Bit, 5 = 32-Byte burst
           | (0u << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)      // destination: no circular buffer
           | (2u << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));   // destination: 2 = 32Bit, 3 = 64Bit, 5 = 32-Byte burst
        xTcd_pst->SOFF  = 4;            // change source address in minor loop
        xTcd_pst->NBYTES_MLX    = SizeDma_u32; //
        xTcd_pst->SLAST         = 0;    // do not change source address after completion of the major loop
        /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
        xTcd_pst->DADDR         = (uint32)&rba_MemLay_DummyBuffer_u32;   // Destination
        xTcd_pst->CITER_ELINKX  = 1;    // 1*Minor in major loop, no channel linking
        xTcd_pst->DOFF          = 0;    // no destination offset
        xTcd_pst->DLASTSGA      = 0;    // do not change destination address after completion of the major loop
        xTcd_pst->BITER_ELINKX  = 1;    // 1*Minor in major loop, no channel linking

        /* Start copy process */
        /* MR12 RULE 10.3, 10.1 VIOLATION: shift is working without cast */
        xTcd_pst->CSR = (1 << RBA_REG_DMA_TCDx_CSR_DREQ_POS)    // disable requests after major loop
                      | (1 << RBA_REG_DMA_TCDx_CSR_START_POS);  // channel start

        /* Check that copy of prolog without ECC error */
        do
        {
            /* reduce bus load while waiting */
            for (ct_u32 = 0u;ct_u32 < 32u ; ct_u32++)
            {
                RBA_BSWSRV_NOP();
            }
        } while ( (xTcd_pst->CSR & (1uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)) != 0u);

        /* If an uncorrectable ECC error occurs during a peripheral bus access, the access is terminated with a bus
        error. The occurrence of an uncorrectable ECC error during an eDMA engine read causes the eDMA
        engine to stop the active channel immediately. The ECC error and channel number are recorded in the
        eDMA's Error Status register. */
        Result_u32 = eDMA_0.ERRL & (1uL << 2u); /* mask error of used DMA channel 2 */

        eDMA_0.CERR = 2;                     /* clear error of used DMA channel 2 */

        /* All copy done without ECC error -> RetVal_u8 =E_OK */
        /* MISRA RULE 11.4 VIOLATION: Cast o different pointer is needed */
        rba_BswSrv_MemSet32((uint32*)xTcd_pst, 0uL, sizeof(*xTcd_pst)); /* restore reset values of channel */
#    else
        uint32 regChcfgr_u32 =0;
        uint32 RegisterValue_u32;

        SizeDma_u32= SizeDma_u32/4uL;

        // set source address
        DMA.CH[2].SADR = (uint32)StartDma_u32;
        // set destination address
        /* MISRA RULE 11.3 VIOLATION: Cast of address to uint32 is OK */
        DMA.CH[2].DADR = (uint32)&rba_MemLay_DummyBuffer_u32;
        // increment source address
        DMA.CH[2].ADICR  |= (1uL << RBA_REG_DMA_ADICRx_INCS_POS);
        // increment destination address
        DMA.CH[2].ADICR  |= (1uL << RBA_REG_DMA_ADICRx_INCD_POS);
        // Destination Circular Buffer Enable
        DMA.CH[2].ADICR  |= (1uL << RBA_REG_DMA_ADICRx_DCBE_POS);
        // set outer loop counter
        regChcfgr_u32 |= (SizeDma_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);
        // set inner loop counter (0 == one move per transfer)
        regChcfgr_u32 |= 0uL << RBA_REG_DMA_CHCFGRx_BLKM_POS ;
        // set data width (32 bit = 2
        regChcfgr_u32 |= 2uL  << RBA_REG_DMA_CHCFGRx_CHDW_POS ;
        // set RROAT bit for continous transaction (one trigger to complete the whole transaction)
        regChcfgr_u32 |= 1uL << RBA_REG_DMA_CHCFGRx_RROAT_POS;
        // write value to CHCFGR
        DMA.CH[2].CHCFGR = regChcfgr_u32;
        //start DMA action
        DMA.CH[2].CHCSR  = (1uL << RBA_REG_DMA_CHCSRx_SCH_POS);

        /* Check that copy of prolog without ECC error */
        /* MR12 RULE 20.7 VIOLATION: linker command no () needed */
        do
        {
            /* MR12 RULE 10.1, 10.4 VIOLATION: shift is working without cast */
            for (ct_u32 = 0uL;ct_u32 < 32uL ; ct_u32++)
            {
                RBA_BSWSRV_NOP();
            }
        } while (( DMA.TSR[2] && (1uL<<RBA_REG_DMA_TSRx_CH_POS)) != 0uL);

        /* Check if error is occured on used DMA channel */
        RegisterValue_u32 = ((DMA.ERRSR0 & 0x0733007FuL));
        if( ((RegisterValue_u32 & 0x7FuL) == 0x02uL) && ((RegisterValue_u32 & 0x07330000uL) != 0x00uL))
        {
            /* load error bits*/
            RegisterValue_u32= (RegisterValue_u32 & 0x07330000uL);
            Result_u32=(uint32)1;
            /* clear error bits*/
            DMA.CLRE0 = RegisterValue_u32;
        }

        RegisterValue_u32 = ((DMA.ERRSR1 & 0x0733007FuL));
        if(((RegisterValue_u32 & 0x7FuL) == 0x02uL) && ((RegisterValue_u32 & 0x07330000uL) != 0x00uL))
        {
            /* load error bits*/
            RegisterValue_u32= (RegisterValue_u32 & 0x07330000uL);
            Result_u32=(uint32)1;
            /* clear error bits*/
            DMA.CLRE1 = RegisterValue_u32;
        }
    /*#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)*/
#   endif
    }

    return (Result_u32);
}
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

