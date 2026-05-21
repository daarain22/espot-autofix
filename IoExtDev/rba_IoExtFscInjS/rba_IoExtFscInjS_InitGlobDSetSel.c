/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoExtFscInjS_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Init the Dataset selectors for all injectors and banks
 *
 * Overwrites the first initialisation value for the provided dataset selection.
 * After rba_IoExtFscInjS_ProcIniEnd has been completed, this interface becomes useless.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          xDSetSelWord_cs32 32 bit value, bits 0..3 dset for first cyl., bits 4..7 dset for second cyl., etc
 *
 * \retval E_OK         Init value was written
 * \retval E_NOT_OK     Init value was not written
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_InitGlobDSetSel ( const sint32 xDSetSelWord_cs32 )
{
    Std_ReturnType  retValue_u8;
    uint16          stDsSelBank_u16;
    uint16          stDsSelInj_u16;
    uint16          xAddr_u16;
    uint16          xDSetSelBank_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
    uint8           i;
    uint8           idxBank_u8;
    uint8           idxRelNum_u8;
    uint8           xDRamInst_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscInjS_IsStateInitDone();

    if ( E_OK == retValue_u8 )
    {
        /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
        /* Step 1: Clear the buffer for the bank specific dataset selector                           */
        for ( i = 0; i < ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS) ; i++ )
        {
            xDSetSelBank_au16[i] = 0x0000;
        }
        /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
        /* Step 2: Encode the injector specific parts into bank specific stDsSel words               */
        for ( i = 0; i < ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS) ; i++ )
        {
            /* Get the relative number of the injector in the bank                                   */
            idxRelNum_u8 = rba_IoExtFscInjS_xInjectorInfo_cast[i].idxRelNum_u8;
            /* Get the bank number of this injector                                                  */
            idxBank_u8   = rba_IoExtFscInjS_xInjectorInfo_cast[i].idxBank_u8;
            /* Get the injectors dataset selector bits from the code word: 4bits per injector        */
            stDsSelInj_u16  = (uint16)(((uint32) xDSetSelWord_cs32) >> (i*4));
            /* The dataset selector must not be greater than 3 (=2bits)                              */
            stDsSelInj_u16 &= 0x0003u;
            /* Encode the new dataset selector bits in the Microcode compatible format               */
            stDsSelInj_u16  = stDsSelInj_u16 << (idxRelNum_u8*2);
            /* Now insert the computed bitfield into the bank specific stDsSel buffer                */
            /* MISRA RULE 9.1 VIOLATION: xDSetSelBank_au16 is initialised in the first for-loop     */
            stDsSelBank_u16    = xDSetSelBank_au16[idxBank_u8];
            stDsSelBank_u16   &= (uint16)~( 0x0003uL << (idxRelNum_u8*2) );
            stDsSelBank_u16   |= stDsSelInj_u16;
            xDSetSelBank_au16[idxBank_u8] = stDsSelBank_u16;
        }
        SchM_Enter_rba_IoExtFscInjS_InitDram();
        /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
        /* Step 3: Copy the bank specific dataset selectors into the DRAM init buffers               */
        for ( i = 0; i < ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS) ; i++ )
        {
            /* Get the DRAM Instance for this bank                                                   */
            xDRamInst_u8  = rba_IoExtFscInjS_xBankInfo_cast[i].idxDRamInstInfo_u8;
            /* Get the relative DRAM address of the banks dataset selector                           */
            xAddr_u16 = rba_IoExtFscInjS_xBankInfo_cast[i].xRelAdrDSetSel_u16;
            /* Get the start address in init buffer for this DRAM instance */
            xAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDRamInst_u8].idxDRamInstInitBufStart_u16;
            /* Copy the bank specific dataset selector codeword to the bank Init buffer              */
            /* MISRA RULE 9.1 VIOLATION: xDSetSelBank_au16 is initialised in the first for-loop     */
            rba_IoExtFscInjS_xComBufDRamInit_au16[xAddr_u16] = xDSetSelBank_au16[i];
        }
        SchM_Exit_rba_IoExtFscInjS_InitDram();
    }
    return retValue_u8;
}
/*************************************************************************************************/

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
