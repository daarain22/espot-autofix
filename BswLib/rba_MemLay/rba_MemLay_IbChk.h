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

#ifndef rba_MemLay_IbChk_H_
#define rba_MemLay_IbChk_H_

/* defines */
#define RBA_MEMLAY_IBCHK_MAX_NUMMER      13u
#define RBA_MEMLAY_IBCHK_ENDLESS_LOOP    0x0001uL
#define RBA_MEMLAY_IBCHK_CRC_PROLOG      0x0002uL
#define RBA_MEMLAY_IBCHK_END_PATTERN     0x0004uL
#define RBA_MEMLAY_IBCHK_CHECKSUM_BLK    0x0008uL
#define RBA_MEMLAY_IBCHK_COMPATIBILITY   0x0010uL
#define RBA_MEMLAY_IBCHK_ADR_COMP        0x0020uL
#define RBA_MEMLAY_IBCHK_ADR_CHECKBLOCK  0x0040uL
#define RBA_MEMLAY_IBCHK_ADR_NEXT_IB     0x0080uL
#define RBA_MEMLAY_IBCHK_CHECKSUM_NUM_0  0x0100uL
#define RBA_MEMLAY_IBCHK_CHECKSUM_ALGO   0x0200uL
#define RBA_MEMLAY_IBCHK_ADDR_VALID_PAT  0x0400uL
#define RBA_MEMLAY_IBCHK_ADR_PROLOG      0x0800uL
#define RBA_MEMLAY_IBCHK_RANGE_PROLOG    0x1000uL
#define RBA_MEMLAY_IBCHK_ECC             0x2000uL

#define RBA_MEMLAY_IBCHK_Prog_TIME       0x01uL
#define RBA_MEMLAY_IBCHK_INI_TIME        0x02uL
#define RBA_MEMLAY_IBCHK_CYC_DRV_TIME    0x04uL
#define RBA_MEMLAY_IBCHK_POST_DRV_TIME   0x08uL
#define RBA_MEMLAY_IBCHK_BOOT_TIME       0x10uL
#define RBA_MEMLAY_IBCHK_SEC_BOOT_TIME   0x20uL
#define RBA_MEMLAY_IBCHK_SEC_PROG_SB     0x40uL
#define RBA_MEMLAY_IBCHK_SEC_PROG_CB     0x80uL

#define RBA_MEMLAY_IBCHK_SIZE_PROLOG    0x150uL
#define RBA_MEMLAY_IBCHK_SIZE_CS_BLK    0x10uL
#define RBA_MEMLAY_IBCHK_SIZE_INVALPAT  0x100uL

/* typedefs */
/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */
typedef struct
{
    uint32 flgTestBlkID_u32;
    uint32 adrTestBlkStart_u32;
    uint32 flgTestBlkState_u32;
    uint32 flgTestBlkError_u32;
/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */
}rba_MemLay_IbChk_ResultTable_tst;

/* variables */

#define RBA_MEMLAY_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_MemLay_MemMap.h"
extern rba_MemLay_IbChk_ResultTable_tst  rba_MemLay_IbChk_ResultTable_st[RBA_MEMLAY_IBCHK_MAX_NUMMER];
#define RBA_MEMLAY_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_MemLay_MemMap.h"

/* functions */
#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF

#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"
extern void rba_MemLay_IbChk(uint16 rba_MemLay_IbChk_CS_Mask_u16);
extern uint8 rba_MemLay_IbChkBlk(rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint16 rba_MemLay_IbChk_CS_Mask_u16);
uint8 rba_MemLay_IbChkCheckSumBlock(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint16 rba_MemLay_IbChk_CS_Mask_u16);
uint8 rba_MemLay_IbChkCompatibility(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst);
extern uint32 rba_MemLay_IbChk_Get_NextIB_Adr(uint32 adrInfoBlock_u32);
extern uint8 rba_MemLay_IbChk_ChkEcc(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, uint32 PtrOffset_u32);
extern uint32 rba_MemLay_Dma(uint32 StartDma_u32, uint32 SizeDma_u32);
extern uint8 rba_MemLay_IbChkBlk_Small(uint32 IbChkBlk_Addr_u32, uint32 PtrOffset_u32);
uint8 rba_MemLay_IbChkCRCProLog(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst, uint32 PtrOffset_u32);
uint8 rba_MemLay_IbChkValidPattern(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, rba_MemLay_IbChk_ResultTable_tst *rba_MemLay_IbChk_TableEntry_pst);
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
extern uint32 rba_MemLay_IbChk_GetIB_ID(uint32 adrInfoBlock_u32);
extern uint32 rba_MemLay_IbChk_GetIB_Adr(uint8 ID_InfoBlock_u8);
#endif
extern uint8 rba_MemLay_IbChk_ValidateAdr(uint32 adrCheckVal_u32);
extern uint8 rba_MemLay_IbChk_ValidateAdrRange(uint32 adrCheckStartVal_u32, uint32 adrCheckEndVal_u32);

#if (defined(RBA_ECUSECU_REPROG) || defined(RBA_MEMLAY_IBCHK))
extern uint8 rba_MemLay_IbChk_ChkEccInt(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPntSub_pst, uint32 PtrOffset_u32);
#endif

#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"

/*#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF*/
#endif

/* rba_MemLay_IbChk_H_ */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
