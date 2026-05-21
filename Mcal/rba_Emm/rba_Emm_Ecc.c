/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_Emm_Ecc
 *  @{
 */

/*
 * rba_Emm_Ecc.c
 *
 *  Created on: 14.08.2013
 *      Author: sba1fe
 */

#include "rba_Emm.h"
#include "rba_Emm_Prv.h"
#include "rba_Emm_Prv_Ecc.h"
#include "rba_Emm_Prv_Ecc_Inl.h"
#include "rba_Reg.h"
#include "rba_MemLay.h"


#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_BswSrv.h"

#include RBA_REG_MEMU_H     // MEMU hardware specific addressing inclusion
#include RBA_REG_FLASH_H

/* ECC implementation */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief MeMu reset function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function will clear status flags and overflow register of the MeMu.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccMemuReset();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccMemuReset(void)
{
    MEMU.CTRL = 0x00008000;
}

/**
 ***************************************************************************************************
 * \brief ECC RAM error clear function
 *
 * \param[in]   uint32 value_u32
 *
 * \return void
 *
 * With this function it is possible to clear error flags in the MeMu.
 * This also resets the corresponding error indication to FCCU.
 *
 * RBA_EMM_MEMU_ERR_FLAG_SR_EBO_POS     // System RAM ECC and MBIST Error buffer Overflow
 * RBA_EMM_MEMU_ERR_FLAG_SR_UCO_POS     // System RAM ECC and MBIST Uncorrectable error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_SR_CEO_POS     // System RAM ECC and MBIST Correctable error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_SR_UCE_POS     // System RAM ECC and MBIST Uncorrectable Error Detect flag
 * RBA_EMM_MEMU_ERR_FLAG_SR_CE_POS      // System RAM ECC and MBIST Correctable Error detect flag

 * RBA_EMM_MEMU_ERR_FLAG_F_EBO_POS      // Flash ECC Error buffer Overflow
 * RBA_EMM_MEMU_ERR_FLAG_F_UCO_POS      // Flash ECC Uncorrectable Error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_F_CEO_POS      // Flash ECC Correctable Error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_F_UCE_POS      // Flash ECC Uncorrectable Error Detect flag
 * RBA_EMM_MEMU_ERR_FLAG_F_CE_POS       // Flash ECC Correctable Error Detect flag

 * RBA_EMM_MEMU_ERR_FLAG_PR_EBO_POS     // Peripheral RAM ECC Error buffer Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_PR_UCO_POS     // Peripheral RAM ECC Uncorrectable error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_PR_CEO_POS     // Peripheral RAM ECC Correctable error Overflow flag
 * RBA_EMM_MEMU_ERR_FLAG_PR_UCE_POS     // Peripheral RAM ECC Uncorrectable Error Detect flag
 * RBA_EMM_MEMU_ERR_FLAG_PR_CE_POS      // Peripheral RAM ECC Correctable Error detect flag
 *
 * \rb_example Example:
 * \code
 * #include RBA_REG_MEMU_H      // for the reg header position defines
 * void main(void)
 * {
 *      rba_Emm_EccErrorFlagClear(RBA_EMM_MEMU_ERR_FLAG_SR_EBO_POS);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccErrorFlagClear(uint32 value_u32)
{
    /*
     * from reg.h
     * RBA_REG_MEMU_ERR_FLAG_SR_EBO_POS     // System RAM ECC and MBIST Error buffer Overflow
     * RBA_REG_MEMU_ERR_FLAG_SR_UCO_POS     // System RAM ECC and MBIST Uncorrectable error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_SR_CEO_POS     // System RAM ECC and MBIST Correctable error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_SR_UCE_POS     // System RAM ECC and MBIST Uncorrectable Error Detect flag
     * RBA_REG_MEMU_ERR_FLAG_SR_CE_POS      // System RAM ECC and MBIST Correctable Error detect flag
     *
     * RBA_REG_MEMU_ERR_FLAG_F_EBO_POS      // Flash ECC Error buffer Overflow
     * RBA_REG_MEMU_ERR_FLAG_F_UCO_POS      // Flash ECC Uncorrectable Error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_F_CEO_POS      // Flash ECC Correctable Error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_F_UCE_POS      // Flash ECC Uncorrectable Error Detect flag
     * RBA_REG_MEMU_ERR_FLAG_F_CE_POS       // Flash ECC Correctable Error Detect flag
     *
     * RBA_REG_MEMU_ERR_FLAG_PR_EBO_POS     // Peripheral RAM ECC Error buffer Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_PR_UCO_POS     // Peripheral RAM ECC Uncorrectable error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_PR_CEO_POS     // Peripheral RAM ECC Correctable error Overflow flag
     * RBA_REG_MEMU_ERR_FLAG_PR_UCE_POS     // Peripheral RAM ECC Uncorrectable Error Detect flag
     * RBA_REG_MEMU_ERR_FLAG_PR_CE_POS      // Peripheral RAM ECC Correctable Error detect flag
     */

    MEMU.ERR_FLAG = 1UL << value_u32;
}

/**
 ***************************************************************************************************
 * \brief ECC RAM error creation function
 *
 * \param[in]   uint32 address_u32
 * \param[in]   uint16 failureMode_u16
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * With this function it is possible to create a correctable or uncorrectable ECC error in a RAM area.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_BswSrv_uint64 tmp_u64;
 *
 *      rba_Emm_EccCreateRamFailure(&tmp_u64, RBA_EMM_ECC_CORR_ERR);  // correctable ECC
 *      // or
 *      rba_Emm_EccCreateRamFailure(&tmp_u64, RBA_EMM_ECC_UNCORR_ERR);// uncorrectable ECC
 * }
 * \endcode
 *
 * \attention The addresses need to be 64 bit aligned.
 *            The ECC manipulation is over 64 bit memory block.
 *            Interrupts must be disabled when calling this function.
 *            This function needs an external bus operation
 *            (for example: function call from CPU2 to manipulate 0x52000000 is not possible).
 *
 * \note This function needs stack. Can be call only after stack and csa init.
 *       Make sure that the memory area is not used during manipulation.
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccCreateRamFailure(uint32 address_u32, uint16 failureMode_u16)
{
    Std_ReturnType xRet;

    rba_BswSrv_uint64* addressPointer_pu64;

    rba_BswSrv_uint64 tmp_u64;

    /* check for 64bit alignment */
    if((address_u32 & 0x00000007uL) == 0x00000000uL)
    {
        if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
        {
            RBA_BSWSRV_JDP_MTDCR(511, (RBA_EMM_MEMU_INVERT_CONTROL + RBA_EMM_ECC_CORR_ERR));    // move the value in to the E2EECSR0 register
            xRet = E_OK;
        }
        else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
        {
            RBA_BSWSRV_JDP_MTDCR(511, (RBA_EMM_MEMU_INVERT_CONTROL + RBA_EMM_ECC_UNCORR_ERR));  // move the value in to the E2EECSR0 register
            xRet = E_OK;
        }
        else
        {
            // unknown error
            xRet = E_NOT_OK;
        }

        if(xRet == E_OK)
        {
            /* MR12 RULE 11.4, 11.6 VIOLATION: cast is required for this function */
            addressPointer_pu64 = (rba_BswSrv_uint64*)address_u32;
            tmp_u64 = *addressPointer_pu64;
            rba_BswSrv_MemSet64(addressPointer_pu64, tmp_u64, 8);

            RBA_BSWSRV_JDP_MTDCR(511, 0x00000000);                  // clear the manipulation value
        }
    }
    else
    {
        // address is not 64bit aligned
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief read correctable core ECC error addresses and syndroms
 *
 * \param[in,out]   rba_Emm_EccCorrCoreAddr_tst* rba_Emm_EccCorrCoreAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the correctable core error addresses and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccCorrCoreAddr_tst returnValue_pst;
 *      rba_Emm_EccReadCorrCoreAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 addresses are not valid addresses!
 ***************************************************************************************************
 */
void rba_Emm_EccReadCorrCoreAddresses(rba_Emm_EccCorrCoreAddr_tst* rba_Emm_EccCorrCoreAddr_st)
{
    uint32 i_u32;
    uint32 arrayIndex_u32 = 0;

    /* newest failure address has ever the index 0 */
    for(i_u32 = 0x0uL; i_u32 < (uint32)(RBA_EMM_ECC_CORE_ADDR_BUFFER_SIZE); i_u32++)
    {
        /* check for valid entry and save it to the struct array */
        if(((MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_STS & (1uL << RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_POS)) == (1uL << RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_POS)))
        {
            /* syndrom maybe not used because no counter part in IFX */
            rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[arrayIndex_u32].syndrom_u32 = (MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_STS & 0x000000FFuL);
            rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[arrayIndex_u32].address_u32 = MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_ADDR;
            arrayIndex_u32++;
        }
    }

    /* cleaning unused array elements with 0 */
    for(i_u32 = arrayIndex_u32; i_u32 < RBA_EMM_ECC_CORE_ADDR_BUFFER_SIZE; i_u32++)
    {
        rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[i_u32].syndrom_u32 = 0x0u;
        rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[i_u32].address_u32 = 0x0u;
    }
}

/**
 ***************************************************************************************************
 * \brief correctable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return Std_ReturnType   E_OK or E_NOT_OK
 *
 * This function clears the correctable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_EccClearCorrCoreAddresses();
 * }
 * \endcode
 *
 * \attention If this function is called for example on safety core any other correctable error raised on any other core
 *            might be cleared!
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccClearCorrCoreAddresses(void)
{
    Std_ReturnType xRet = E_OK;
    uint32 i_u32;

    for(i_u32 = 0u; i_u32 < RBA_EMM_ECC_CORE_ADDR_BUFFER_SIZE; i_u32++)
    {
        /* check for valid entry */
        if((MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_STS & (1uL << RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_POS)) == (1uL << RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_POS))
        {
            MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_ADDR = 0x0u;       // clear the address
            MEMU.CHANNEL0[i_u32].SYS_RAM_CERR_STS = 0x0u;        // clear the valid bit
        }
    }

    MEMU.ERR_FLAG |= 0x00000014uL;     // clear the entry in the error flag register

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief read uncorrectable core ECC error addresses and syndroms
 *
 * \param[in,out]   rba_Emm_EccUnCorrCoreAddr_tst* rba_Emm_EccUnCorrCoreAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the uncorrectable core error address and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccUnCorrCoreAddr_tst returnValue_pst;
 *      rba_Emm_EccReadUnCorrCoreAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 address is not a valid address!
 ***************************************************************************************************
 */
void rba_Emm_EccReadUnCorrCoreAddresses(rba_Emm_EccUnCorrCoreAddr_tst* rba_Emm_EccUnCorrCoreAddr_st)
{
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        if((rba_Emm_Data_pst->eccUnCorrCoreStatusValue_u32 & (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS)) == (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS))
        {
            /* syndrom maybe not used because no counter part in IFX */
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = (rba_Emm_Data_pst->eccUnCorrCoreStatusValue_u32 & 0x000000FFuL);
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = rba_Emm_Data_pst->unCorrCoreAddressValue_u32;
        }
        else
        {
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0uL;
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = 0x0uL;
        }
    }
    else
    {
        /* check for valid entry and save it to the struct array */
        if((MEMU.SYS_RAM_UNCERR_STS & (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS)) == (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS))
        {
            /* syndrom maybe not used because no counter part in IFX */
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = (MEMU.SYS_RAM_UNCERR_STS & 0x000000FFuL);
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = MEMU.SYS_RAM_UNCERR_ADDR;
        }
        else
        {
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0uL;
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = 0x0uL;
        }
    }
}

/**
 ***************************************************************************************************
 * \brief uncorrectable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the uncorrectable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearUnCorrCoreAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearUnCorrCoreAddresses(void)
{
    /* points to the current rba_Emm_Data environment structure */
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    uint32 addrInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    /* check for valid entry */
    if((MEMU.SYS_RAM_UNCERR_STS & (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS)) == (1uL << RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS))
    {
        MEMU.SYS_RAM_UNCERR_ADDR = 0x0uL;     // clear the address
        MEMU.SYS_RAM_UNCERR_STS = 0x0uL;      // clear the valid bit
    }

    MEMU.ERR_FLAG |= 0x0000000AuL;     // clear the entry in the error flag register

    /* clear also the entry in the fix-ram area */
    addrInfBlk_u32 = 0x0uL;
    /* get the address of the global SWReset environment variable */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x0087u, &InfTab_EntryPtr_pst))
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        addrInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;

        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        rba_Emm_Data_pst = (rba_Emm_Data_tst *)addrInfBlk_u32;

        rba_Emm_Data_pst->unCorrCoreAddressValue_u32 = 0x0u;
        rba_Emm_Data_pst->eccUnCorrCoreStatusValue_u32 = 0x0u;
    }
}

/**
 ***************************************************************************************************
 * \brief read correctable flash ECC error addresses and syndromes
 *
 * \param[in,out]   rba_Emm_EccCorrFlashAddr_tst* rba_Emm_EccCorrFlashAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the correctable flash error addresses and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccCorrFlashAddr_tst returnValue_pst;
 *      rba_Emm_EccReadCorrFlashAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 addresses are not valid addresses!
 ***************************************************************************************************
 */
void rba_Emm_EccReadCorrFlashAddresses(rba_Emm_EccCorrFlashAddr_tst* rba_Emm_EccCorrFlashAddr_st)
{
    uint32 i_u32;
    uint32 arrayIndex_u32 = 0;

    /* newest failure address has ever the index 0 */
    for(i_u32 = 0u; i_u32 < RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE; i_u32++)
    {
        /* check for valid entry and save it to the struct array */
        if(((MEMU.CHANNEL2[i_u32].FLASH_CERR_STS & (1uL << RBA_REG_MEMU_FLASH_CERR_STSx_VLD_POS)) == (1uL << RBA_REG_MEMU_FLASH_CERR_STSx_VLD_POS)))
        {
            /* syndrom maybe not used beacause no counter part in IFX */
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u32].syndrom_u32 = (MEMU.CHANNEL2[i_u32].FLASH_CERR_STS & 0x000000FFuL);
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u32].address_u32 = MEMU.CHANNEL2[i_u32].FLASH_CERR_ADDR;
            arrayIndex_u32++;
        }
    }

    /* cleaning unused array elements with 0 */
    for(i_u32 = arrayIndex_u32; i_u32 < RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE; i_u32++)
    {
        rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[i_u32].syndrom_u32 = 0x0u;
        rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[i_u32].address_u32 = 0x0u;
    }
}

/**
 ***************************************************************************************************
 * \brief flash correctable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the flash correctable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearCorrFlashAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearCorrFlashAddresses(void)
{
    uint32 i_u32;

    /* clear all correctable ECC flash errors from the address tracking registers */
    for(i_u32 = 0x0u; i_u32 < RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE; i_u32++)
    {
        MEMU.CHANNEL2[i_u32].FLASH_CERR_STS = 0x0u;
    }

    /* clear the entry in the error flag register */
    MEMU.ERR_FLAG = (uint32)((1uL << RBA_REG_MEMU_ERR_FLAG_F_CE_POS)
                           | (1uL << RBA_REG_MEMU_ERR_FLAG_F_CEO_POS));
}

/**
 ***************************************************************************************************
 * \brief read uncorrectable flash ECC error addresses and syndroms
 *
 * \param[in,out]   rba_Emm_EccUnCorrFlashAddr_tst* rba_Emm_EccUnCorrFlashAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the uncorrectable flash error address and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccUnCorrFlashAddr_tst returnValue_pst;
 *      rba_Emm_EccReadUnCorrFlashAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 address is not a valid address!
 ***************************************************************************************************
 */
void rba_Emm_EccReadUnCorrFlashAddresses(rba_Emm_EccUnCorrFlashAddr_tst* rba_Emm_EccUnCorrFlashAddr_st)
{
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        if((rba_Emm_Data_pst->eccUnCorrFlashStatusValue_u32 & (1uL << RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_POS)) == (1uL << RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_POS))
        {
            /* syndrom maybe not used because no counter part in IFX */
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = (rba_Emm_Data_pst->eccUnCorrFlashStatusValue_u32 & 0x000000FFuL);
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = rba_Emm_Data_pst->unCorrFlashAddressValue_u32;
        }
        else
        {
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0x0u;
        }
    }
    else
    {
        /* check for valid entry and save it to the struct array */
        if((MEMU.FLASH_UNCERR_STS & (1uL << RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_POS)) == (1uL << RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_POS))
        {
            /* syndrom maybe not used because no counter part in IFX */
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = (MEMU.FLASH_UNCERR_STS & 0x000000FFuL);
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = MEMU.FLASH_UNCERR_ADDR;
        }
        else
        {
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
            rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0x0u;
        }
    }
}

/**
 ***************************************************************************************************
 * \brief flash uncorrectable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the flash uncorrectable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearUnCorrFlashAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearUnCorrFlashAddresses(void)
{
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    /* if a fix-ram variable exists clear the flash uncorrectable ECC value */
    rba_Emm_Data_pst = rba_Emm_GetFixRamDataPointer();
    if(NULL_PTR != rba_Emm_Data_pst)
    {
        rba_Emm_Data_pst->eccUnCorrFlashStatusValue_u32 = 0x0u;
        rba_Emm_Data_pst->unCorrFlashAddressValue_u32   = 0x0u;
    }

    /* clear the address entry in the flash uncorrectable ECC address buffer */
    MEMU.FLASH_UNCERR_STS = 0x0u;

    /* clear the entry in the error flag register */
    MEMU.ERR_FLAG = (uint32)((1uL << RBA_REG_MEMU_ERR_FLAG_F_UCE_POS)
                           | (1uL << RBA_REG_MEMU_ERR_FLAG_F_UCO_POS));
}

/**
 ***************************************************************************************************
 * \brief ECC configuration check
 *
 * \param[in,out]   void
 *
 * \return Std_ReturnType   E_OK or E_NOT_OK
 *
 * The MEMU is always enabled. This functions always return E_OK
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_EccCheckConfiguration();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccCheckConfiguration(void)
{
    /* MEMU is always enabled */
    Std_ReturnType xRet = E_OK;

    uint32 imemctl0_u32;
    uint32 dmemctl0_u32;
    uint32 imemcfg0_u32;
    uint32 dmemcfg0_u32;
    uint32 e2ectl0_u32;

    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with orignal address */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    imemctl0_u32 = RBA_BSWSRV_JDP_MFDCR(497u);   /* IMEM Control Register 0 (IMEMCTL0)
                                                 * IMEM Disable Address Use in Error Check (IDAUEC) shall be 0x0
                                                 * IMEM CPU Port ECC Enable (ICPECE) shall be 0x1
                                                 * IMEM Slave port Error Checking Enable (ISECE) shall be 0x1
                                                 * IMEM Slave port Write Check/Correct Enable (ISWCE) is equal 0x3
                                                 * */
    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with orignal address */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    dmemctl0_u32 = RBA_BSWSRV_JDP_MFDCR(496u);   /* DMEM Control Register 0 (DMEMCTL0)
                                                 * DMEM Disable Address Use in Error Check (DDAUEC) shall be 0x0
                                                 * DMEM CPU Port ECC Enable (DCPECE) shall be 0x1
                                                 * DMEM Slave port Error Checking Enable (DSECE) shall be 0x1
                                                 * DMEM Slave port Write Check/Correct Enable (DSWCE) is equal 0x3
                                                 * */
    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with orignal address */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    imemcfg0_u32 = RBA_BSWSRV_JDP_MFSPR(695u);   /* IMEM Configuration Register 0 (IMEMCFG0)
                                                 * IMEM Error Correction Available (IECA) shall be 0x1
                                                 * */
    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with orignal address */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    dmemcfg0_u32 = RBA_BSWSRV_JDP_MFSPR(694u);   /* DMEM Control Register 0 (DMEMCFG0)
                                                 * DMEM Error Correction Available (DECA) shall be 0x1
                                                 * */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    e2ectl0_u32 = RBA_BSWSRV_JDP_MFDCR(510u);    /* End-to-End ECC Control Register 0 (E2ECTL0)
                                                 * Instruction Disable Address Checking (IDAC) shall be 0
                                                 * Instruction ECC Enable Field (IECCEN) shall be 1
                                                 * Data Disable Address Checking (DDAC) shall be 0
                                                 * Data ECC Enable Field (DECCEN) shall be 1
                                                 * */


    if(((imemctl0_u32 & 0x0000001FuL) != 0x0000001BuL) ||
       ((dmemctl0_u32 & 0x0000001FuL) != 0x0000001BuL) ||
       ((imemcfg0_u32 & 0x00000200uL) != 0x00000200uL) ||
       ((dmemcfg0_u32 & 0x00000200uL) != 0x00000200uL) ||
       ((e2ectl0_u32 & 0x0000000FuL) != 0x00000005uL)
      )
    {
        xRet = E_NOT_OK;
    }

    /* check flash ECC address tracking configuration */
    if((FLASH.UT0 & 0x40000000uL) != 0x40000000uL)
    {
        xRet = E_NOT_OK;
    }

    return xRet;
}

/* Start MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */


//ToDo: support for dev2 needed
#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))

#include RBA_REG_MTU_H      // MTU hardware specific addressing inclution
#include RBA_REG_FLASH_H    // FLASH hardware specific addressing inclution

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CONST
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* variant for dev2 comes here */
#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
/* RBA_EMM_ECC_MBIST_COUNT have to be set if the size is changed */
static const rba_Emm_EccMbistInfo_tst eccMbistInfos_acst[RBA_EMM_ECC_MBIST_COUNT] = {
//        {0x50000000u, 0x5001FFFFu, 0u},   // CPU2 DSPR MBIST
//        {0x500C0000u, 0x500C0BFFu, 2u},   // CPU2 DTAG MBIST
//        {0x50100000u, 0x5010BFFFu, 3u},   // CPU2 PSPR MBIST
//        {0x501C0000u, 0x501C17FFu, 5u},   // CPU2 PTAG MBIST
        {0x60000000u, 0x6001FFFFu, 6u},   // CPU1 DSPR MBIST
        {0x600C0000u, 0x600C0BFFu, 8u},   // CPU1 DTAG MBIST
        {0x60100000u, 0x6010BFFFu, 9u},   // CPU1 PSPR MBIST
        {0x601C0000u, 0x601C17FFu, 11u},  // CPU1 PTAG MBIST
        {0x70000000u, 0x70011FFFu, 14u},  // CPU0 DSPR MBIST
        {0x70100000u, 0x70105FFFu, 16u},  // CPU0 PSPR MBIST
        {0x701C0000u, 0x701C0BFFu, 17u},  // CPU0 PTAG MBIST
//        {0x0, 0x0, 22},        // ETHERMAC MBIST --> open
//        {0x0, 0x0, 26},        // FSI0 MBIST   --> open (do not use at the moment)
        {0xF0119000u, 0xF0119FFFu, 28u},        // GTM FIFO0 MBIST      0xF0100000  (dev3 page 366)

        {0xF0138000u, 0xF0138FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0140000u, 0xF0140FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0148000u, 0xF0148FFFu, 29u},        // GTM MCS0 MBIST   RAM0

        {0xF0139000u, 0xF01397FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0141000u, 0xF01417FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0149000u, 0xF01497FFu, 30u},        // GTM RAM1 MBIST   RAM1

        {0xF0128200u, 0xF01283FFu, 31u},        // GTM RAM1A MBIST
        {0xF0128400u, 0xF01289FFu, 32u},        // GTM RAM1B MBIST
        {0xF012C000u, 0xF012DFFFu, 33u},        // GTM RAM2 MBIST
//        {0x0, 0x0, 34},        // PSI5 MBIST (do not use at the moment)
        {0xF0019000u, 0xF001AFFFu, 36u},        // MCAN0 MBIST      --> 0xF0018000 - 0xF001BFFF ???
        {0xF001C600u, 0xF001C6FFu, 38u},        // ERAY0 OBF MBIST
        {0xF001C400u, 0xF001C4FFu, 39u},        // ERAY0 IBF_TBF
//        {0x0, 0x0, 40},        // ERAY0 MBF    ???
//        {0x90000000u, 0x90007FFFu, 79u},        // DAM MBIST LMU
        {0xF0012000u, 0xF00125FFu, 83u}         // DMA MBIST
};

#endif

/* variant for dev3 comes here */
#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
/* RBA_EMM_ECC_MBIST_COUNT have to be set if the size is changed */
static const rba_Emm_EccMbistInfo_tst eccMbistInfos_acst[RBA_EMM_ECC_MBIST_COUNT] = {
        {0x50000000u, 0x5001FFFFu, 0u},   // CPU2 DSPR MBIST
        {0x500C0000u, 0x500C0BFFu, 2u},   // CPU2 DTAG MBIST
        {0x50100000u, 0x5010BFFFu, 3u},   // CPU2 PSPR MBIST
        {0x501C0000u, 0x501C17FFu, 5u},   // CPU2 PTAG MBIST
        {0x60000000u, 0x6001FFFFu, 6u},   // CPU1 DSPR MBIST
        {0x600C0000u, 0x600C0BFFu, 8u},   // CPU1 DTAG MBIST
        {0x60100000u, 0x6010BFFFu, 9u},   // CPU1 PSPR MBIST
        {0x601C0000u, 0x601C17FFu, 11u},  // CPU1 PTAG MBIST
        {0x70000000u, 0x7001BFFFu, 14u},  // CPU0 DSPR MBIST
        {0x70100000u, 0x70107FFFu, 16u},  // CPU0 PSPR MBIST
        {0x701C0000u, 0x701C0BFFu, 17u},  // CPU0 PTAG MBIST
//        {0x0, 0x0, 22},        // ETHERMAC MBIST --> open
//        {0x0, 0x0, 26},        // FSI0 MBIST   --> open (do not use at the moment)
        {0xF0119000u, 0xF0119FFFu, 28u},        // GTM FIFO0 MBIST      0xF0100000  (dev3 seite 366)

        {0xF0138000u, 0xF0138FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0140000u, 0xF0140FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0148000u, 0xF0148FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0150000u, 0xF0150FFFu, 29u},        // GTM MCS0 MBIST   RAM0

        {0xF0139000u, 0xF01397FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0141000u, 0xF01417FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0149000u, 0xF01497FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0151000u, 0xF01517FFu, 30u},        // GTM RAM1 MBIST   RAM1

        {0xF0128200u, 0xF01283FFu, 31u},        // GTM RAM1A MBIST
        {0xF0128400u, 0xF01289FFu, 32u},        // GTM RAM1B MBIST
        {0xF012C000u, 0xF012DFFFu, 33u},        // GTM RAM2 MBIST
//        {0x0, 0x0, 34},        // PSI5 MBIST (do not use at the moment)
        {0xF0019000u, 0xF001AFFFu, 36u},        // MCAN0 MBIST      --> 0xF0018000 - 0xF001BFFF ???
        {0xF001C600u, 0xF001C6FFu, 38u},        // ERAY0 OBF MBIST
        {0xF001C400u, 0xF001C4FFu, 39u},        // ERAY0 IBF_TBF
//        {0x0, 0x0, 40},        // ERAY0 MBF    ???
        {0x90000000u, 0x90007FFFu, 79u},        // DAM MBIST LMU
        {0xF0012000u, 0xF00127FFu, 83u}         // DMA MBIST
};
#endif

/* for dev4... must be checked for dev3 for differences */
#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
/* RBA_EMM_ECC_MBIST_COUNT have to be set if the size is changed */
static const rba_Emm_EccMbistInfo_tst eccMbistInfos_acst[RBA_EMM_ECC_MBIST_COUNT] = {
        {0x50000000u, 0x5003DFFFu, 0u},   // CPU2 DSPR MBIST
        {0x500C0000u, 0x500C0BFFu, 2u},   // CPU2 DTAG MBIST
        {0x50100000u, 0x5010FFFFu, 3u},   // CPU2 PSPR MBIST
        {0x501C0000u, 0x501C2FFFu, 5u},   // CPU2 PTAG MBIST
        {0x60000000u, 0x6003DFFFu, 6u},   // CPU1 DSPR MBIST
        {0x600C0000u, 0x600C0BFFu, 8u},   // CPU1 DTAG MBIST
        {0x60100000u, 0x6010FFFFu, 9u},   // CPU1 PSPR MBIST
        {0x601C0000u, 0x601C2FFFu, 11u},  // CPU1 PTAG MBIST
        {0x90100000u, 0x90101FFFu, 13u},  // MINI MCDS TRAM MBIST     new for DEV4
        {0x70000000u, 0x7001FFFFu, 14u},  // CPU0 DSPR MBIST
        {0x70100000u, 0x70109FFFu, 16u},  // CPU0 PSPR MBIST
        {0x701C0000u, 0x701C17FFu, 17u},  // CPU0 PTAG MBIST
        {0x700C0000u, 0x700C0BFFu, 19u},  // CPU0 DTAG MBIST          new for DEV4
        {0x60000000u, 0x6003DFFFu, 20u},  // CPU1 DSPR2 MBIST         new for DEV4
        {0x50000000u, 0x5003DFFFu, 21u},  // CPU2 DSPR2 MBIST         new for DEV4
//        {0x0, 0x0, 22},        // ETHERMAC MBIST --> open
//        {0x0, 0x0, 26},        // FSI0 MBIST   --> open (do not use at the moment)
        {0xF0119000u, 0xF0119FFFu, 28u},        // GTM FIFO0 MBIST      0xF0100000  (dev3 seite 366)

        {0xF0138000u, 0xF0138FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0140000u, 0xF0140FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0148000u, 0xF0148FFFu, 29u},        // GTM MCS0 MBIST   RAM0
        {0xF0150000u, 0xF0150FFFu, 29u},        // GTM MCS0 MBIST   RAM0

        {0xF0139000u, 0xF01397FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0141000u, 0xF01417FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0149000u, 0xF01497FFu, 30u},        // GTM RAM1 MBIST   RAM1
        {0xF0151000u, 0xF01517FFu, 30u},        // GTM RAM1 MBIST   RAM1

        {0xF0128200u, 0xF01283FFu, 31u},        // GTM RAM1A MBIST
        {0xF0128400u, 0xF01289FFu, 32u},        // GTM RAM1B MBIST
        {0xF012C000u, 0xF012DFFFu, 33u},        // GTM RAM2 MBIST
//        {0x0, 0x0, 34},        // PSI5 MBIST (do not use at the moment)
        {0xF0019000u, 0xF001AFFFu, 36u},        // MCAN0 MBIST      --> 0xF0018000 - 0xF001BFFF ???
        {0xF001C600u, 0xF001C6FFu, 38u},        // ERAY0 OBF MBIST
        {0xF001C400u, 0xF001C4FFu, 39u},        // ERAY0 IBF_TBF
//        {0x0, 0x0, 40},        // ERAY0 MBF    ???
        {0x90000000u, 0x90007FFFu, 79u},        // DAM MBIST LMU
        {0xF0012000u, 0xF00127FFu, 83u}         // DMA MBIST
};
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
/* RBA_EMM_ECC_MBIST_COUNT_CONFIG have to be set if the size is changed */
static const rba_Emm_EccConfigInfo_tst eccConfigInfo_acst[(RBA_EMM_ECC_MBIST_COUNT_CONFIG)] = {
//        {0, 0x7800},    // CPU2 DSPR MBIST
//        {2, 0x7800},    // CPU2 DTAG MBIST
//        {3, 0x7800},    // CPU2 PSPR MBIST
//        {5, 0x3800},    // CPU2 PTAG MBIST
        {6, 0x7800},    // CPU1 DSPR MBIST
        {8, 0x7800},    // CPU1 DTAG MBIST
        {9, 0x7800},    // CPU1 PSPR MBIST
        {11, 0x3800},   // CPU1 PTAG MBIST
        {14, 0x7800},   // CPU0 DSPR MBIST
        {16, 0x7800},   // CPU0 PSPR MBIST
        {17, 0x3800},   // CPU0 PTAG MBIST

        {28, 0x7800},   // GTM FIFO0 MBIST
        {29, 0x7800},   // GTM MCS0 MBIST
        {30, 0x7800},   // GTM RAM1 MBIST
        {31, 0x7800},   // GTM RAM1A MBIST
        {32, 0x7800},   // GTM RAM1B MBIST
        {33, 0x7800},   // GTM RAM2 MBIST
//        {79, 0x7800},   // DAM MBIST LMU
        {83, 0x7800}    // DMA MBIST
};
#endif

#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
/* RBA_EMM_ECC_MBIST_COUNT_CONFIG have to be set if the size is changed */
static const rba_Emm_EccConfigInfo_tst eccConfigInfo_acst[(RBA_EMM_ECC_MBIST_COUNT_CONFIG)] = {
        {0, 0x7800},    // CPU2 DSPR MBIST
        {2, 0x7800},    // CPU2 DTAG MBIST
        {3, 0x7800},    // CPU2 PSPR MBIST
        {5, 0x3800},    // CPU2 PTAG MBIST
        {6, 0x7800},    // CPU1 DSPR MBIST
        {8, 0x7800},    // CPU1 DTAG MBIST
        {9, 0x7800},    // CPU1 PSPR MBIST
        {11, 0x3800},   // CPU1 PTAG MBIST
        {14, 0x7800},   // CPU0 DSPR MBIST
        {16, 0x7800},   // CPU0 PSPR MBIST
        {17, 0x3800},   // CPU0 PTAG MBIST

        {28, 0x7800},   // GTM FIFO0 MBIST
        {29, 0x7800},   // GTM MCS0 MBIST
        {30, 0x7800},   // GTM RAM1 MBIST
        {31, 0x7800},   // GTM RAM1A MBIST
        {32, 0x7800},   // GTM RAM1B MBIST
        {33, 0x7800},   // GTM RAM2 MBIST
        {79, 0x7800},   // DAM MBIST LMU
        {83, 0x7800}    // DMA MBIST
};
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
/* RBA_EMM_ECC_MBIST_COUNT_CONFIG have to be set if the size is changed */
static const rba_Emm_EccConfigInfo_tst eccConfigInfo_acst[RBA_EMM_ECC_MBIST_COUNT_CONFIG] = {
        {0u, 0x7800u},    // CPU2 DSPR MBIST
        {2u, 0x7800u},    // CPU2 DTAG MBIST
        {3u, 0x7800u},    // CPU2 PSPR MBIST
        {5u, 0x3800u},    // CPU2 PTAG MBIST
        {6u, 0x7800u},    // CPU1 DSPR MBIST
        {8u, 0x7800u},    // CPU1 DTAG MBIST
        {9u, 0x7800u},    // CPU1 PSPR MBIST
        {11u, 0x3800u},   // CPU1 PTAG MBIST
        {13u, 0x7800u},   // MINI MCDS TRAM MBIST     new for DEV4
        {14u, 0x7800u},   // CPU0 DSPR MBIST
        {16u, 0x7800u},   // CPU0 PSPR MBIST
        {17u, 0x3800u},   // CPU0 PTAG MBIST
        {19u, 0x7800u},   // CPU0 DTAG MBIST          new for DEV4

        {20u, 0x7800u},   // CPU1 DSPR2 MBIST         new for DEV4
        {21u, 0x7800u},   // CPU2 DSPR2 MBIST         new for DEV4

        {28u, 0x7800u},   // GTM FIFO0 MBIST
        {29u, 0x7800u},   // GTM MCS0 MBIST
        {30u, 0x7800u},   // GTM RAM1 MBIST
        {31u, 0x7800u},   // GTM RAM1A MBIST
        {32u, 0x7800u},   // GTM RAM1B MBIST
        {33u, 0x7800u},   // GTM RAM2 MBIST
        {79u, 0x7800u},   // DAM MBIST LMU
        {83u, 0x7800u}    // DMA MBIST
};
#endif


/* system/core ram MBIST controller ID list */

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
static const uint16 rba_Emm_SysCoreMbistIds_ac[RBA_EMM_ECC_CORE_MBIST_COUNT] =
    {
//        0u,       /* CPU2 DSPR MBIST */
//        2u,       /* CPU2 DTAG MBIST */
//        3u,       /* CPU2 PSPR MBIST */
//        5u,       /* CPU2 PTAG MBIST */
        6u,       /* CPU1 DSPR MBIST */
        8u,       /* CPU1 DTAG MBIST */
        9u,       /* CPU1 PSPR MBIST */
        11u,      /* CPU1 PTAG MBIST */
        14u,      /* CPU0 DSPR MBIST */
        16u,      /* CPU0 PSPR MBIST */
        17u       /* CPU0 PTAG MBIST */
    };
#endif

#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
static const uint16 rba_Emm_SysCoreMbistIds_ac[RBA_EMM_ECC_CORE_MBIST_COUNT] =
    {
        0u,       /* CPU2 DSPR MBIST */
        2u,       /* CPU2 DTAG MBIST */
        3u,       /* CPU2 PSPR MBIST */
        5u,       /* CPU2 PTAG MBIST */
        6u,       /* CPU1 DSPR MBIST */
        8u,       /* CPU1 DTAG MBIST */
        9u,       /* CPU1 PSPR MBIST */
        11u,      /* CPU1 PTAG MBIST */
        14u,      /* CPU0 DSPR MBIST */
        16u,      /* CPU0 PSPR MBIST */
        17u       /* CPU0 PTAG MBIST */
    };
#endif

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
static const uint16 rba_Emm_SysCoreMbistIds_ac[RBA_EMM_ECC_CORE_MBIST_COUNT] =
    {
        0u,       /* CPU2 DSPR MBIST */
        2u,       /* CPU2 DTAG MBIST */
        3u,       /* CPU2 PSPR MBIST */
        5u,       /* CPU2 PTAG MBIST */
        6u,       /* CPU1 DSPR MBIST */
        8u,       /* CPU1 DTAG MBIST */
        9u,       /* CPU1 PSPR MBIST */
        11u,      /* CPU1 PTAG MBIST */
        14u,      /* CPU0 DSPR MBIST */
        16u,      /* CPU0 PSPR MBIST */
        17u,      /* CPU0 PTAG MBIST */
        19u,      /* CPU0 DTAG MBIST */
        20u,      /* CPU1 DSPR2 MBIST */
        21u       /* CPU2 DSPR2 MBIST */
    };
#endif



/* Start MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CONST
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ */


/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/**
 ***************************************************************************************************
 * \brief ECC RAM error creation function
 *
 * \param[in]   uint32 address_u32
 * \param[in]   uint16 failureMode_u16
 *
 * \retval  E_OK        OK
 * \retval  E_NOT_OK    not OK
 *
 * With this function it is possible to create a correctable or uncorrectable ECC error in a RAM area.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_BswSrv_uint64 tmp_u64;
 *
 *      rba_Emm_EccCreateRamFailure(&tmp_u64, RBA_EMM_ECC_CORR_ERR);  // correctable ECC
 *      // or
 *      rba_Emm_EccCreateRamFailure(&tmp_u64, RBA_EMM_ECC_UNCORR_ERR);// uncorrectable ECC
 * }
 * \endcode
 *
 * \attention The addresses need to be 64 bit aligned.
 *            The ECC manipulation is over 64 bit memory block.
 *            Interrupts must be disabled when calling this function.
 *            The RAM must be initialize.
 *            This function should only be called from boot core during start up.
 *            Make sure that the memory area is not used during manipulation.
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccCreateRamFailure(uint32 address_u32, uint16 failureMode_u16)
{
    Std_ReturnType xRet = E_NOT_OK;

    uint16 mbistIndex_u16;
    uint32* addressPointer_pu32;

    /* MR12 RULE 11.4, 11.6 VIOLATION: Macro usage needed */
    addressPointer_pu32 = (uint32*)address_u32;

    mbistIndex_u16 = rba_Emm_EccGetMbistId(address_u32);

    /* check for unknown mbist and 64bit address alignment */
    if((mbistIndex_u16 != (uint16)RBA_EMM_ECC_UNKNOWN_MBIST) && ((address_u32 & 0x00000007u) == 0x00000000u))
    {

#if ((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3))
        (void)failureMode_u16;
        (void)addressPointer_pu32;
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)

        if((mbistIndex_u16 == 0u) || (mbistIndex_u16 == 2u) || (mbistIndex_u16 == 21u))        // CPU2
        {

            rba_Emm_EnableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL) + (1uL << 21uL)), 0u);    // CPU2 DSPR MBIST, CPU2 DTAG MBIST, CPU2 DSPR2 MBIST

            /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
            if((rba_Emm_CheckForEnabledController(0u) == E_OK) && (rba_Emm_CheckForEnabledController(2u) == E_OK) && (rba_Emm_CheckForEnabledController(21u) == E_OK))
            {
                xRet = E_OK;
                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[0].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[2].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[21].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL) + (1uL << 21uL)), 0u);   // CPU2 DSPR MBIST, CPU2 DTAG MBIST, CPU2 DSPR2 MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL) + (1uL << 21uL)), 0u);    // CPU2 DSPR MBIST, CPU2 DTAG MBIST, CPU2 DSPR2 MBIST

                /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
                if((rba_Emm_CheckForEnabledController(0u) == E_OK) && (rba_Emm_CheckForEnabledController(2u) == E_OK) && (rba_Emm_CheckForEnabledController(21u) == E_OK))
                {

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[0].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[2].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[21].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL) + (1uL << 21uL)), 0u);   // CPU2 DSPR MBIST, CPU2 DTAG MBIST, CPU2 DSPR2 MBIST

        }
        else if((mbistIndex_u16 == 6u) || (mbistIndex_u16 == 8u) || (mbistIndex_u16 == 20u))       // CPU1
        {

            rba_Emm_EnableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL) + (1uL << 20uL)), 0u);    // CPU1 DSPR MBIST, CPU1 DTAG MBIST, CPU1 DSPR2 MBIST

            /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
            if((rba_Emm_CheckForEnabledController(6u) == E_OK) && (rba_Emm_CheckForEnabledController(8u) == E_OK) && (rba_Emm_CheckForEnabledController(20u) == E_OK))
            {
                xRet = E_OK;

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[6].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[8].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                        | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[20].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL) + (1uL << 20uL)), 0u);   // CPU1 DSPR MBIST, CPU1 DTAG MBIST, CPU1 DSPR2 MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL) + (1uL << 20uL)), 0u);    // CPU1 DSPR MBIST, CPU1 DTAG MBIST, CPU1 DSPR2 MBIST

                /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
                if((rba_Emm_CheckForEnabledController(6u) == E_OK) && (rba_Emm_CheckForEnabledController(8u) == E_OK) && (rba_Emm_CheckForEnabledController(20u) == E_OK))
                {
                    xRet = E_OK;

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[6].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[8].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                            | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[20].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL) + (1uL << 20uL)), 0u);   // CPU1 DSPR MBIST, CPU1 DTAG MBIST, CPU1 DSPR2 MBIST
        }
        else if((mbistIndex_u16 == 14u) || (mbistIndex_u16 == 19u))       // CPU0
        {
            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_DMI_CON0_MXCR_OFFSET, 2u);       // disable data cache
            RBA_BSWSRV_IFX_DSYNC();
            rba_Emm_SetEndInit();

            rba_Emm_EnableMbistControllerInl(((1uL << 14uL) + (1uL << 19uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
            if((rba_Emm_CheckForEnabledController(14u) == E_OK) && (rba_Emm_CheckForEnabledController(19u) == E_OK))
            {
                xRet = E_OK;

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[14].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[19].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl(((1uL << 14uL) + (1uL << 19uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl(((1uL << 14uL) + (1uL << 19uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
                if((rba_Emm_CheckForEnabledController(14u) == E_OK) && (rba_Emm_CheckForEnabledController(19u) == E_OK))
                {
                    xRet = E_OK;

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[14].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[19].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl(((1uL << 14uL) + (1uL << 19uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_DMI_CON0_MXCR_OFFSET, 0u);       // enable data cache
            RBA_BSWSRV_IFX_DSYNC();
            rba_Emm_SetEndInit();
        }

        else if((mbistIndex_u16 == 16u) || (mbistIndex_u16 == 17u))       // CPU0
        {
            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 2u);       // disable instruction cache
            RBA_BSWSRV_IFX_ISYNC();
            rba_Emm_SetEndInit();

            rba_Emm_EnableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
            if((rba_Emm_CheckForEnabledController(16u) == E_OK) && (rba_Emm_CheckForEnabledController(17u) == E_OK))
            {
                xRet = E_OK;

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[17].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
                if((rba_Emm_CheckForEnabledController(16u) == E_OK) && (rba_Emm_CheckForEnabledController(17u) == E_OK))
                {
                    xRet = E_OK;

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[17].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 0u);       // enable instruction cache
            RBA_BSWSRV_IFX_ISYNC();
            rba_Emm_SetEndInit();
        }

        else        // for the other MBIST controller
        {
            if(mbistIndex_u16 < 32u)
            {
                if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                }
                else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                }
                else
                {
                    rba_Emm_EnableMbistControllerInl((1uL<<mbistIndex_u16), 0u);
                }
            }
            else if (mbistIndex_u16 < 64u)
            {
                rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16-32)), 1u);
            }
            else if (mbistIndex_u16 < 96u)
            {
                rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 64)), 2u);
            }
            else
            {
                // unknown mbist controller
                // ...this point should never passed
            }

            xRet = rba_Emm_CheckForEnabledController(mbistIndex_u16);

            if(xRet == E_OK)
            {

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[mbistIndex_u16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                if(mbistIndex_u16 < 32u)
                {
                    if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                    }
                    else
                    {
                        rba_Emm_DisableMbistControllerInl((1uL<<mbistIndex_u16), 0u);
                    }
                }
                else if (mbistIndex_u16 < 64u)
                {
                    rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 32)), 1u);
                }
                else if (mbistIndex_u16 < 96u)
                {
                    rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 64)), 2u);
                }
                else
                {
                    // unknown mbist controller
                    // ...this point should never passed
                }


                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                if(mbistIndex_u16 < 32u)
                {
                    if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                    }
                    else
                    {
                        rba_Emm_EnableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                    }
                }
                else if (mbistIndex_u16 < 64u)
                {
                    rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 32)), 1u);
                }
                else if (mbistIndex_u16 < 96u)
                {
                    rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 64)), 2u);
                }
                else
                {
                    // unknown mbist controller
                    // ...this point should never passed
                }

                xRet = rba_Emm_CheckForEnabledController(mbistIndex_u16);

                if(xRet == E_OK)
                {

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[mbistIndex_u16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
            }

            if(mbistIndex_u16 < 32u)
            {
                if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                }
                else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                }
                else
                {
                    rba_Emm_DisableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                }
            }
            else if (mbistIndex_u16 < 64u)
            {
                rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 32u)), 1u);
            }
            else if (mbistIndex_u16 < 96u)
            {
                rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 64u)), 2u);
            }
            else
            {
                // unknown mbist controller
                // ...this point should never passed
                xRet = E_NOT_OK;
            }
        }

/* (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) */
#endif
/* ******************************************** */

#if ((MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV4_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))

        if(mbistIndex_u16 == 14u)       // CPU0
        {
            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_DMI_CON0_MXCR_OFFSET, 2u);       // disable data cache
            RBA_BSWSRV_IFX_DSYNC();
            rba_Emm_SetEndInit();

            rba_Emm_EnableMbistControllerInl((1uL << 14uL), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            if(rba_Emm_CheckForEnabledController(14u) == E_OK)
            {
                xRet = E_OK;

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[14].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl((1uL << 14uL), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl((1uL << 14uL), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                if(rba_Emm_CheckForEnabledController(14u) == E_OK)
                {
                    xRet = E_OK;

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[14].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl((1uL << 14uL), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_DMI_CON0_MXCR_OFFSET, 0u);       // enable data cache
            RBA_BSWSRV_IFX_DSYNC();
            rba_Emm_SetEndInit();
        }

        else if((mbistIndex_u16 == 16u) || (mbistIndex_u16 == 17u))       // CPU0
        {
            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 2u);       // disable instruction cache
            RBA_BSWSRV_IFX_ISYNC();
            rba_Emm_SetEndInit();

            rba_Emm_EnableMbistControllerInl(((1uL << 16u) + (1uL << 17uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
            if((rba_Emm_CheckForEnabledController(16u) == E_OK) && (rba_Emm_CheckForEnabledController(17u) == E_OK))
            {
                xRet = E_OK;

                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                MTU.MC[17].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                         | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                rba_Emm_DisableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                rba_Emm_EnableMbistControllerInl(((1uL << 16uL) + (1uL << 17uL)), 0u);    // CPU0 DSPR MBIST, CPU0 DTAG MBIST

                /* MR12 RULE 13.5 VIOLATION: called functions has no side effects */
                if((rba_Emm_CheckForEnabledController(16u) == E_OK) && (rba_Emm_CheckForEnabledController(17u) == E_OK))
                {
                    xRet = E_OK;

                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable
                    MTU.MC[17].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                             | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
                else
                {
                    xRet = E_NOT_OK;
                }
            }
            else
            {
                xRet = E_NOT_OK;
            }

            rba_Emm_DisableMbistControllerInl(((1uL << 16u) + (1uL << 17uL)), 0u);   // CPU0 DSPR MBIST, CPU0 DTAG MBIST

            rba_Emm_ResetEndInit();
            RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 0u);       // enable instruction cache
            RBA_BSWSRV_IFX_ISYNC();
            rba_Emm_SetEndInit();
        }
        else        // for the other MBIST controller
        {
            if(mbistIndex_u16 < 32u)
            {
                if((mbistIndex_u16 == 0u) || (mbistIndex_u16 == 2u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL)), 0u);
                }
                else if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                }
                else if((mbistIndex_u16 == 6u) || (mbistIndex_u16 == 8u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL)), 0u);
                }
                else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                {
                    rba_Emm_EnableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                }
                else
                {
                    rba_Emm_EnableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                }
            }
            else if (mbistIndex_u16 < 64u)
            {
                rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 32u)), 1u);
            }
            else if (mbistIndex_u16 < 96u)
            {
                rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 64u)), 2u);
            }
            else
            {
                // unknown mbist controller
                // ...this point should never passed
            }

            xRet = rba_Emm_CheckForEnabledController(mbistIndex_u16);

            if(xRet == E_OK)
            {
                /* Reset Safety ENDINIT */
                rba_Emm_ResetEndInitSfty();

                MTU.MC[mbistIndex_u16].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_ECCMAP_POS)     // ECC Bit Mapping Mode Test mode. Only data bits mapped. All ECC functionality disabled.
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                                     | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                /* Set Safety ENDINIT */
                rba_Emm_SetEndInitSfty();

                if(mbistIndex_u16 < 32u)
                {
                    if((mbistIndex_u16 == 0u) || (mbistIndex_u16 == 2u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 6u) || (mbistIndex_u16 == 8u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                    {
                        rba_Emm_DisableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                    }
                    else
                    {
                        rba_Emm_DisableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                    }
                }
                else if (mbistIndex_u16 < 64u)
                {
                    rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 32u)), 1u);
                }
                else if (mbistIndex_u16 < 96u)
                {
                    rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 64u)), 2u);
                }
                else
                {
                    // unknown mbist controller
                    // ...this point should never passed
                    xRet = E_NOT_OK;
                }

                if(failureMode_u16 == RBA_EMM_ECC_CORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_CORR_ERR;      // RAM manipulation
                }
                else if(failureMode_u16 == RBA_EMM_ECC_UNCORR_ERR)
                {
                    *addressPointer_pu32 ^= RBA_EMM_ECC_UNCORR_ERR;     // RAM manipulation
                }
                else
                {
                    // unknown error
                }

                if(mbistIndex_u16 < 32u)
                {
                    if((mbistIndex_u16 == 0u) || (mbistIndex_u16 == 2u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 6u) || (mbistIndex_u16 == 8u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL)), 0u);
                    }
                    else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                    {
                        rba_Emm_EnableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                    }
                    else
                    {
                        rba_Emm_EnableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                    }
                }
                else if (mbistIndex_u16 < 64u)
                {
                    rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 32u)), 1u);
                }
                else if (mbistIndex_u16 < 96u)
                {
                    rba_Emm_EnableMbistControllerInl((1uL << (mbistIndex_u16 - 64u)), 2u);
                }
                else
                {
                    // unknown mbist controller
                    // ...this point should never passed
                }

                xRet = rba_Emm_CheckForEnabledController(mbistIndex_u16);

                if(xRet == E_OK)
                {
                    /* Reset Safety ENDINIT */
                    rba_Emm_ResetEndInitSfty();

                    MTU.MC[mbistIndex_u16].ECCS = (uint16)((1UL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                                         | (1UL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                                         | (1UL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                                         | (1UL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                                         | (1UL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

                    /* Set Safety ENDINIT */
                    rba_Emm_SetEndInitSfty();
                }
            }

            if(mbistIndex_u16 < 32u)
            {
                if((mbistIndex_u16 == 0u) || (mbistIndex_u16 == 2u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 0uL) + (1uL << 2uL)), 0u);
                }
                else if((mbistIndex_u16 == 3u) || (mbistIndex_u16 == 5u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 3uL) + (1uL << 5uL)), 0u);
                }
                else if((mbistIndex_u16 == 6u) || (mbistIndex_u16 == 8u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 6uL) + (1uL << 8uL)), 0u);
                }
                else if((mbistIndex_u16 == 9u) || (mbistIndex_u16 == 11u))
                {
                    rba_Emm_DisableMbistControllerInl(((1uL << 9uL) + (1uL << 11uL)), 0u);
                }
                else
                {
                    rba_Emm_DisableMbistControllerInl((1uL << mbistIndex_u16), 0u);
                }
            }
            else if (mbistIndex_u16 < 64u)
            {
                rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 32u)), 1u);
            }
            else if (mbistIndex_u16 < 96u)
            {
                rba_Emm_DisableMbistControllerInl((1uL << (mbistIndex_u16 - 64u)), 2u);
            }
            else
            {
                // unknown mbist controller
                // ...this point should never passed
                xRet = E_NOT_OK;
            }
        }

#endif

    }   // ((mbistIndex_u16 != RBA_EMM_ECC_UNKNOWN_MBIST) && ((address_u32 & 0x00000007) == 0x00000000))
    else
    {
        /* unknown mbist or address not 64bit aligned */
        xRet = E_NOT_OK;
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief get MBist function through base address
 *
 * \param[in]   uint32 memAddress_u32
 *
 * \return uint16   mbist ID
 *                  or if the devices is not supported or mbist not valid --> RBA_EMM_ECC_UNKNOWN_MBIST
 *
 * This function checks for the given address which mbist controller it is.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 retValue_u32;
 *      retValue_u32 = rba_Emm_EccGetMbistId(0x5003DFFF);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint16 rba_Emm_EccGetMbistId(uint32 memAddress_u32)
{
    uint16 retValue_u16 = RBA_EMM_ECC_UNKNOWN_MBIST;
#if(MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
    uint16 i_u16;

    for(i_u16 = 0u; i_u16 < RBA_EMM_ECC_MBIST_COUNT; i_u16++)
    {
        if((memAddress_u32 >= eccMbistInfos_acst[i_u16].startAddress_u32) && (memAddress_u32 <= eccMbistInfos_acst[i_u16].endAddress_u32))
        {
            retValue_u16 = eccMbistInfos_acst[i_u16].mbistId_u16;
        }
    }
#endif

    (void)memAddress_u32;
    return retValue_u16;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief get base address through MBist ID
 *
 * \param[in]   uint16 mbistId_u16
 *
 * \return uint32   base address from the bist controller
 *                  or if the devices is not supported or mbist not valid --> RBA_EMM_ECC_UNKNOWN_MBIST
 *
 * This function checks for the given mbist controller which address it is.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 retValue_u32;
 *      retValue_u32 = rba_Emm_EccGetBaseAddress(0);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
uint32 rba_Emm_EccGetBaseAddress(uint16 mbistId_u16)
{
    uint32 retValue_u32 = RBA_EMM_ECC_UNKNOWN_MBIST;
#if(MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
    uint16 i_u16;
    for(i_u16 = 0u; i_u16 < RBA_EMM_ECC_MBIST_COUNT; i_u16++)
    {
        if(eccMbistInfos_acst[i_u16].mbistId_u16 == mbistId_u16)
        {
            retValue_u32 = eccMbistInfos_acst[i_u16].startAddress_u32;
        }
    }
#endif

    (void)mbistId_u16;
    return retValue_u32;
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief ECC error address calculation function for the last error address
 *
 * \param[in]   uint32 mbistIndex_u16           MBist controller index
 * \param[in]   uint32 etrrValue_u32            which address from the buffer
 *
 * \return uint32   ECC error system address
 *
 * This function is for the ECC error address calculation with the base address and
 * the corresponding mbist ID.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      uint32 retValue_u32;
 *      retValue_u32 = rba_Emm_EccAddressCalculation(0, 0);
 * }
 * \endcode
 *
 * \note First version only for cpu0, cpu1 and cpu2
 ***************************************************************************************************
 */
uint32 rba_Emm_EccAddressCalculation(uint16 mbistIndex_u16, uint32 etrrValue_u32)
{
    uint32 result_u32 = 0u;
    volatile uint32 addr_u32;
    volatile uint32 mbi_u32;

    uint32 systemAddressBase_u32;

    addr_u32 = (etrrValue_u32 & rba_Reg_MSK(MTU_MCx_ETRRy, ADDR));

    mbi_u32 = (etrrValue_u32 & rba_Reg_MSK(MTU_MCx_ETRRy, MBI)) >> RBA_REG_MTU_MCx_ETRRy_MBI_POS;  // 13

    systemAddressBase_u32 = rba_Emm_EccGetBaseAddress(mbistIndex_u16);

    switch(systemAddressBase_u32)
    {
        case 0x50000000u:    // CPU2 DSPR 0x50000000
        case 0x60000000u:    // CPU1 DSPR 0x60000000
        {
#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            result_u32 = systemAddressBase_u32 + (addr_u32 << 5u) + (mbi_u32 << 2u);

            if((mbistIndex_u16 == 20u) || (mbistIndex_u16 == 21u))
            {
                result_u32 += 0x10u;
            }
#else   // all other devices (Dev3, Dev2)
            result_u32 = systemAddressBase_u32 + (addr_u32 << 4u) + (mbi_u32 << 2u);
#endif

            break;

        }
        case 0x70000000u:    // CPU0 DSPR 0x70000000
        {
            result_u32 = systemAddressBase_u32 + (addr_u32 << 4u) + (mbi_u32 << 2u);
            break;

        }
 #if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
        case 0x70100000u:    // CPU0 PSPR 0x70100000
#endif
        case 0x50100000u:    // CPU2 PSPR 0x50100000
        case 0x60100000u:    // CPU1 PSPR 0x60100000
        {
            result_u32 = systemAddressBase_u32 + (addr_u32 << 4u) + (mbi_u32 << 3u);
            break;
        }
#if((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) || (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL))
        case 0x70100000u:    // CPU0 PSPR 0x70100000
        {
            result_u32 = systemAddressBase_u32 + (addr_u32 << 3u) + (mbi_u32 << 2u);
            break;
        }
#endif
        case 0x500C0000u:    // CPU2 DTAG 0x500C0000
        case 0x501C0000u:    // CPU2 PTAG 0x501C0000
        case 0x600C0000u:    // CPU1 DTAG 0x600C0000
        case 0x601C0000u:    // CPU1 PTAG 0x601C0000
        case 0x701C0000u:    // CPU0 PTAG 0x701C0000
        {
            result_u32 = systemAddressBase_u32 + (addr_u32 << 3u);
            break;
        }
        default:
        {
            break;
        }
    }

    return result_u32;
}


/**
 ***************************************************************************************************
 * \brief ECC configuration check
 *
 * \param[in,out]   void
 *
 * \return Std_ReturnType   E_OK or E_NOT_OK
 *
 * This function checks the configuration of the ECC.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_EccCheckConfiguration();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccCheckConfiguration(void)
{
    /* for IFX dev3 A-Step this function always return E_OK */
    Std_ReturnType xRet = E_OK;

#if(MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
    uint16 i_u16;

//    if((MTU.MC[0].ECCD == 0x7800) &&
//       (MTU.MC[2].ECCD == 0x7800) &&
//       (MTU.MC[3].ECCD == 0x7800) &&
//       (MTU.MC[5].ECCD == 0x3800) &&
//       (MTU.MC[6].ECCD == 0x7800) &&
//       (MTU.MC[8].ECCD == 0x7800) &&
//       (MTU.MC[9].ECCD == 0x7800) &&
//       (MTU.MC[11].ECCD == 0x3800) &&
//       (MTU.MC[13].ECCD == 0x7800) &&   // for dev4
//       (MTU.MC[14].ECCD == 0x7800) &&
//       (MTU.MC[16].ECCD == 0x7800) &&
//       (MTU.MC[17].ECCD == 0x3800) &&
//       (MTU.MC[19].ECCD == 0x7800) &&   // for dev4
//       (MTU.MC[20].ECCD == 0x7800) &&   // for dev4
//       (MTU.MC[21].ECCD == 0x7800) &&   // for dev4
//       (MTU.MC[28].ECCD == 0x7800) &&
//       (MTU.MC[29].ECCD == 0x7800) &&
//       (MTU.MC[30].ECCD == 0x7800) &&
//       (MTU.MC[31].ECCD == 0x7800) &&
//       (MTU.MC[32].ECCD == 0x7800) &&
//       (MTU.MC[33].ECCD == 0x7800) &&
//       (MTU.MC[79].ECCD == 0x7800) &&
//       (MTU.MC[83].ECCD == 0x7800))
//    {
//        xRet = E_OK;
//    }
//    else
//    {
//        xRet = E_NOT_OK;
//    }


    if(MTU.CLC == 0x00000000u)
    {
        for(i_u16 = 0u; i_u16 < RBA_EMM_ECC_MBIST_COUNT_CONFIG; i_u16++)
        {
            /* common lock needed to ensure that the dummy write workaround isn't interrupted */
            rba_BswSrv_GetLockCommon();

            /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
             * The common lock is used here to ensure that no other source opens EndInitSfty in the background
             * (other cores).
             */
            MTU.MC[eccConfigInfo_acst[i_u16].mbistId_u16].ECCD = 0x780Fu;        // Errata MTU_TC.005

            if((MTU.MC[eccConfigInfo_acst[i_u16].mbistId_u16].ECCD & 0x7800u) != eccConfigInfo_acst[i_u16].configValue_u16)
            {
                xRet = E_NOT_OK;
            }

            rba_BswSrv_ReleaseLockCommon();
        }
    }
    else
    {
        xRet = E_NOT_OK;
    }
#endif

    /* check flash ECC address tracking configuration */
    if(((FLASH0.CBABCFG0 & 0x00000203u) != 0x00000003u) ||    // Corrected single-bit and double-bit errors enter the CBAB.
       ((FLASH0.CBABCFG1 & 0x00000203u) != 0x00000003u) ||    // Corrected single-bit and double-bit errors enter the CBAB.
       ((FLASH0.UBABCFG0 & 0x00000204u) != 0x00000004u) ||    // Detected uncorrectable bit-errors enter the UBAB.
       ((FLASH0.UBABCFG1 & 0x00000204u) != 0x00000004u)       // Detected uncorrectable bit-errors enter the UBAB.
      )
    {
        xRet = E_NOT_OK;
    }
#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    if(((FLASH0.CBABCFG2 & 0x00000203u) != 0x00000003u) ||    // Corrected single-bit and double-bit errors enter the CBAB.
       ((FLASH0.CBABCFG3 & 0x00000203u) != 0x00000003u) ||    // Corrected single-bit and double-bit errors enter the CBAB.
       ((FLASH0.UBABCFG2 & 0x00000204u) != 0x00000004u) ||    // Detected uncorrectable bit-errors enter the UBAB.
       ((FLASH0.UBABCFG3 & 0x00000204u) != 0x00000004u)       // Detected uncorrectable bit-errors enter the UBAB.
      )
    {
        xRet = E_NOT_OK;
    }
#endif

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief read correctable ECC error addresses and syndroms
 *
 * \param[in,out]   rba_Emm_EccCorrCoreAddr_tst* rba_Emm_EccCorrCoreAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the correctable error addresses and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccCorrCoreAddr_tst returnValue_pst;
 *      rba_Emm_EccReadCorrCoreAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 addresses are not valid addresses!
 ***************************************************************************************************
 */
void rba_Emm_EccReadCorrCoreAddresses(rba_Emm_EccCorrCoreAddr_tst* rba_Emm_EccCorrCoreAddr_st)
{
    uint16 index_u16 = 0u;
    uint16 subIndex_u16 = 0u;
    uint16 arrayIndex_u16 = 0u;
    uint16 eccdValue_u16 = 0u;

    /* read all valid ECC correctable addresses */
    for(index_u16 = 0u; index_u16 < RBA_EMM_ECC_CORE_MBIST_COUNT; index_u16++)
    {
        for(subIndex_u16 = 0u; subIndex_u16 < RBA_EMM_ECC_ADDR_BUFFER_SIZE; subIndex_u16++)
        {
            /* common lock needed to ensure that the dummy write workaround isn't interrupted */
            rba_BswSrv_GetLockCommon();

            /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
             * The common lock is used here to ensure that no other source opens EndInitSfty in the background
             * (other cores).
             */
            MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
            eccdValue_u16 = MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD;

            /* check for a valid address */
            if(((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_VAL_POS + subIndex_u16))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_VAL_POS + subIndex_u16))) &&
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_CERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_CERR_POS)))                             &&
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) != (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS)))                             &&
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS))) != (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS)))
              )
            {
                rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[arrayIndex_u16].syndrom_u32 = 0x0u;       // no syndrom available for IFX
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[arrayIndex_u16].address_u32 = rba_Emm_EccAddressCalculation(rba_Emm_SysCoreMbistIds_ac[index_u16], MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ETRR[subIndex_u16]);
                arrayIndex_u16++;
            }

            rba_BswSrv_ReleaseLockCommon();
        }
    }

    /* cleaning unused array elements with 0 */
    for(index_u16 = arrayIndex_u16; index_u16 < (RBA_EMM_ECC_CORE_MBIST_COUNT * RBA_EMM_ECC_ADDR_BUFFER_SIZE); index_u16++)
    {
        rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[index_u16].syndrom_u32 = 0x0u;
        rba_Emm_EccCorrCoreAddr_st->corrCoreAddr_ast[index_u16].address_u32 = 0x0u;
    }
}

/**
 ***************************************************************************************************
 * \brief correctable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \retval E_OK         everything OK
 * \retval E_NOT_OK     an uncorrectable ECC error was detected
 *
 * This function clears the correctable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_EccClearCorrCoreAddresses();
 * }
 * \endcode
 *
 * \attention If this function is called for example on safety core any other correctable/uncorrectable error
 *            raised on any other core might be cleared!
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Emm_EccClearCorrCoreAddresses(void)
{
    uint16 index_u16 = 0u;
    uint16 eccdValue_u16 = 0u;

    Std_ReturnType xRet = E_OK;

    for(index_u16 = 0u; index_u16 < RBA_EMM_ECC_CORE_MBIST_COUNT; index_u16++)
    {
        /* common lock needed to ensure that the dummy write workaround isn't interrupted */
        rba_BswSrv_GetLockCommon();

        /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
         * The common lock is used here to ensure that no other source opens EndInitSfty in the background
         * (other cores).
         */
        MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
        eccdValue_u16 = MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD;

        /* check for valid flag entry */
        if((eccdValue_u16 & 0x03E0u) > 0x0u)
        {
            /* check for Uncorrectable Error Detected flag */
            if(((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_CERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_CERR_POS))) &&
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) != (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) &&
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS))) != (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS)))
              )
            {
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD |= 0x0010u;       // address tracking clear

                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD &= (uint16)(~0x0003uL);    // Correctable Error Detected flag clear
            }
            else
            {
                xRet = E_NOT_OK;
            }
        }

        rba_BswSrv_ReleaseLockCommon();
    }

    return xRet;
}

/**
 ***************************************************************************************************
 * \brief read uncorrectable ECC error address and syndrom
 *
 * \param[in,out]   rba_Emm_EccUnCorrCoreAddr_tst* rba_Emm_EccUnCorrCoreAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the uncorrectable error address and save it in a structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccUnCorrCoreAddr_tst returnValue_pst;
 *      rba_Emm_EccReadUnCorrCoreAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 address is not a valid address!
 ***************************************************************************************************
 */
void rba_Emm_EccReadUnCorrCoreAddresses(rba_Emm_EccUnCorrCoreAddr_tst* rba_Emm_EccUnCorrCoreAddr_st)
{
    uint16 index_u16 = 0u;
    uint16 eccdValue_u16 = 0u;

    /* points to the current rba_Emm_Data environment structure */
    rba_Emm_Data_tst *rba_Emm_Data_pst;
    uint32 addressValue_u32;

    uint32 addrInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    addrInfBlk_u32 = 0x0uL;

    /* get the address of the global SWReset environment variable */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x0087u, &InfTab_EntryPtr_pst))
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        addrInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;

        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        rba_Emm_Data_pst = (rba_Emm_Data_tst *)addrInfBlk_u32;

        if(rba_Emm_Data_pst->eccValidFlag_u8 == 0x1u)
        {
            addressValue_u32 = rba_Emm_EccAddressCalculation(rba_Emm_Data_pst->mbistId_u16, rba_Emm_Data_pst->unCorrCoreEtrrValue_u32);
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0u;       // no syndrom available for IFX
            rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = addressValue_u32;
        }
        else
        {
            /* read valid ECC uncorrectable addresses */
            for(index_u16 = 0u; index_u16 < RBA_EMM_ECC_CORE_MBIST_COUNT; index_u16++)
            {
                /* common lock needed to ensure that the dummy write workaround isn't interrupted */
                rba_BswSrv_GetLockCommon();

                /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
                 * The common lock is used here to ensure that no other source opens EndInitSfty in the background
                 * (other cores).
                 */
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                eccdValue_u16 = MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD;

                /* check for valid flag entry and check for Uncorrectable Error Detected flag */
                if((eccdValue_u16 & 0x03E0u) > 0x0u)
                {
                    if(((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) ||
                       ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS)))
                      )
                    {
                        rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0u;
                        MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                        rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = rba_Emm_EccAddressCalculation(rba_Emm_SysCoreMbistIds_ac[index_u16], MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ETRR[0]);

                        /* ECC uncorrectable address found --> break loop */
                        break;
                    }
                }
                else
                {
                    // no address found
                    rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0u;
                    rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = 0x0u;
                }

                rba_BswSrv_ReleaseLockCommon();
            }

        }
    }
    else
    {


        /* read valid ECC uncorrectable addresses */
        for(index_u16 = 0u; index_u16 < RBA_EMM_ECC_CORE_MBIST_COUNT; index_u16++)
        {
            /* common lock needed to ensure that the dummy write workaround isn't interrupted */
            rba_BswSrv_GetLockCommon();

            /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
             * The common lock is used here to ensure that no other source opens EndInitSfty in the background
             * (other cores).
             */
            MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
            eccdValue_u16 = MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD;

            /* check for valid flag entry and check for Uncorrectable Error Detected flag */
            if((eccdValue_u16 & 0x03E0u) > 0x0u)
            {
                if(((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) ||
                   ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS)))
                  )
                {
                    rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0u;
                    MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                    rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = rba_Emm_EccAddressCalculation(rba_Emm_SysCoreMbistIds_ac[index_u16], MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ETRR[0]);

                    /* ECC uncorrectable address found --> break loop */
                    break;
                }
            }
            else
            {
                // no address found
                rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].syndrom_u32 = 0x0u;
                rba_Emm_EccUnCorrCoreAddr_st->unCorrCoreAddr_ast[0].address_u32 = 0x0u;
            }

            rba_BswSrv_ReleaseLockCommon();
        }
    }
}

/**
 ***************************************************************************************************
 * \brief uncorrectable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the uncorrectable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearUnCorrCoreAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearUnCorrCoreAddresses(void)
{
    /* points to the current rba_Emm_Data environment structure */
    rba_Emm_Data_tst *rba_Emm_Data_pst;

    uint32 addrInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    uint16 index_u16 = 0u;
    uint16 eccdValue_u16 = 0u;



    for(index_u16 = 0u; index_u16 < RBA_EMM_ECC_CORE_MBIST_COUNT; index_u16++)
    {
        /* common lock needed to ensure that the dummy write workaround isn't interrupted */
        rba_BswSrv_GetLockCommon();

        /* Bits 0x78xx will not be written to the register because EndInitSfty is not open.
         * The common lock is used here to ensure that no other source opens EndInitSfty in the background
         * (other cores).
         */
        MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;            // Errata MTU_TC.005
        eccdValue_u16 = MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD;

        /* check for valid flag entry */
        if((eccdValue_u16 & 0x03E0u) > 0x0u)
        {
            /* check for Uncorrectable Error Detected flag */
            if(((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_UERR_POS))) ||
               ((eccdValue_u16 & (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS))) == (1uL<<(RBA_REG_MTU_MCx_ECCD_AERR_POS)))
              )
            {
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD |= 0x0010u;       // address tracking clear

                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD = 0x780Fu;        // Errata MTU_TC.005
                MTU.MC[rba_Emm_SysCoreMbistIds_ac[index_u16]].ECCD &= (uint16)(~0x000FuL);    // Correctable/Uncorrectable/Address Error Detected and flag clear
            }
        }

        rba_BswSrv_ReleaseLockCommon();
    }

    /* clear also the entry in the fix-ram area */
    addrInfBlk_u32 = 0x0uL;
    /* get the address of the global SWReset environment variable */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x0087u, &InfTab_EntryPtr_pst))
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        addrInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;

        /* MR12 RULE 11.4, 11.6 VIOLATION: cast cannot be avoided here */
        rba_Emm_Data_pst = (rba_Emm_Data_tst *)addrInfBlk_u32;

        rba_Emm_Data_pst->eccValidFlag_u8 = 0x0u;
        rba_Emm_Data_pst->mbistId_u16 = 0x0u;
        rba_Emm_Data_pst->unCorrCoreEtrrValue_u32 = 0x0u;
    }

}

/**
 ***************************************************************************************************
 * \brief read correctable flash ECC error addresses and syndroms
 *
 * \param[in,out]   rba_Emm_EccCorrFlashAddr_tst* rba_Emm_EccCorrFlashAddr_st     pointer to a struckt
 *
 * \return void
 *
 * This function reads the correctable flash error addresses and save it in an array structure.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccCorrFlashAddr_tst returnValue_pst;
 *      rba_Emm_EccReadCorrFlashAddresses(&returnValue_pst);
 * }
 * \endcode
 *
 * \note 0x00000000 addresses are not valid addresses! --> should be irgnored
 *       The return value is the uncached flash address.
 ***************************************************************************************************
 */
void rba_Emm_EccReadCorrFlashAddresses(rba_Emm_EccCorrFlashAddr_tst* rba_Emm_EccCorrFlashAddr_st)
{
    uint16 index_u16 = 0u;
    uint16 arrayIndex_u16 = 0u;

    /* one array for both flash banks because compatible to JDP */
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(FLASH0.CBABSTAT0 != 0x0u)
    {
        if((FLASH0.CBABTOP0 & (1uL << RBA_REG_FLASH0_CBABTOP0_VLD_POS)) == (1uL << RBA_REG_FLASH0_CBABTOP0_VLD_POS))            // check for valid entry
        {
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].syndrom_u32 = 0x0u;                            // no snydrom available
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].address_u32 = 0xA0000000u | (FLASH0.CBABTOP0 & 0x00FFFFE0u); // read error address

            FLASH0.CBABTOP0 |= (1uL << RBA_REG_FLASH0_CBABTOP0_CLR_POS);      // clear this address entry
            arrayIndex_u16++;
        }
    }

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(FLASH0.CBABSTAT1 != 0x0u)
    {
        if((FLASH0.CBABTOP1 & (1uL << RBA_REG_FLASH0_CBABTOP1_VLD_POS)) == (1uL << RBA_REG_FLASH0_CBABTOP1_VLD_POS))            // check for valid entry
        {
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].syndrom_u32 = 0x0u;                            // no snydrom available
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].address_u32 = 0xA0000000u | (FLASH0.CBABTOP1 & 0x00FFFFE0u); // read error address

            FLASH0.CBABTOP1 |= (1uL << RBA_REG_FLASH0_CBABTOP1_CLR_POS);      // clear this address entry
            arrayIndex_u16++;
        }
    }

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(FLASH0.CBABSTAT2 != 0x0u)
    {
        if((FLASH0.CBABTOP2 & (1uL << RBA_REG_FLASH0_CBABTOP2_VLD_POS)) == (1uL << RBA_REG_FLASH0_CBABTOP2_VLD_POS))            // check for valid entry
        {
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].syndrom_u32 = 0x0u;                            // no snydrom available
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].address_u32 = 0xA0000000u | (FLASH0.CBABTOP2 & 0x00FFFFE0u); // read error address

            FLASH0.CBABTOP2 |= (1uL << RBA_REG_FLASH0_CBABTOP2_CLR_POS);      // clear this address entry
            arrayIndex_u16++;
        }
    }

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while(FLASH0.CBABSTAT3 != 0x0u)
    {
        if((FLASH0.CBABTOP3 & (1uL << RBA_REG_FLASH0_CBABTOP3_VLD_POS)) == (1uL << RBA_REG_FLASH0_CBABTOP3_VLD_POS))            // check for valid entry
        {
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].syndrom_u32 = 0x0u;                            // no snydrom available
            rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[arrayIndex_u16].address_u32 = 0xA0000000u | (FLASH0.CBABTOP3 & 0x00FFFFE0u); // read error address

            FLASH0.CBABTOP3 |= (1uL << RBA_REG_FLASH0_CBABTOP3_CLR_POS);      // clear this address entry
            arrayIndex_u16++;
        }
    }
#endif

    /* cleaning unused array elements with 0 */
    for(index_u16 = arrayIndex_u16; index_u16 < RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE; index_u16++)
    {
        rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[index_u16].syndrom_u32 = 0x0u;
        rba_Emm_EccCorrFlashAddr_st->corrFlashAddr_ast[index_u16].address_u32 = 0x0u;
    }

}

/**
 ***************************************************************************************************
 * \brief flash correctable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the flash correctable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearCorrFlashAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearCorrFlashAddresses(void)
{
    /* Reset ENDINIT */
    Mcu_Rb_ResetEndInit();

    /* clear all FLASH correctable ECC error addresses from the address buffer */
    FLASH0.CBABCFG0 |= (1uL << RBA_REG_FLASH0_CBABCFG0_CLR_POS);      // Clears the complete CBAB0.
    FLASH0.CBABCFG1 |= (1uL << RBA_REG_FLASH0_CBABCFG1_CLR_POS);      // Clears the complete CBAB1.

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    FLASH0.CBABCFG2 |= (1uL << RBA_REG_FLASH0_CBABCFG2_CLR_POS);      // Clears the complete CBAB2.
    FLASH0.CBABCFG3 |= (1uL << RBA_REG_FLASH0_CBABCFG3_CLR_POS);      // Clears the complete CBAB3.
#endif

    /* Set ENDINIT */
    Mcu_Rb_SetEndInit();
}

/**
***************************************************************************************************
* \brief read uncorrectable flash ECC error addresses and syndroms
*
* \param[in,out]   rba_Emm_EccUnCorrFlashAddr_tst* rba_Emm_EccUnCorrFlashAddr_st     pointer to a struckt
*
* \return void
*
* This function reads the uncorrectable flash error address and save it in an array structure.
*
* \rb_example Example:
* \code
* void main(void)
* {
*      rba_Emm_EccUnCorrFlashAddr_tst returnValue_pst;
*      rba_Emm_EccReadUnCorrFlashAddresses(&returnValue_pst);
* }
* \endcode
*
* \note 0x00000000 address is not a valid address!
*       The return value is the uncached flash address.
***************************************************************************************************
*/
void rba_Emm_EccReadUnCorrFlashAddresses(rba_Emm_EccUnCorrFlashAddr_tst* rba_Emm_EccUnCorrFlashAddr_st)
{
    if((FLASH0.UBABSTAT0 != 0x0u) && ((FLASH0.UBABTOP0 & (1uL << RBA_REG_FLASH0_UBABTOP0_VLD_POS)) == (1uL << RBA_REG_FLASH0_UBABTOP0_VLD_POS)))
    {
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0xA0000000u | (FLASH0.UBABTOP0 & 0x00FFFFE0u); // read error address
    }
    else if((FLASH0.UBABSTAT1 != 0x0u) && ((FLASH0.UBABTOP1 & (1uL << RBA_REG_FLASH0_UBABTOP1_VLD_POS)) == (1uL << RBA_REG_FLASH0_UBABTOP1_VLD_POS)))
    {
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0xA0000000u | (FLASH0.UBABTOP1 & 0x00FFFFE0u); // read error address
    }
#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    else if((FLASH0.UBABSTAT2 != 0x0u) && ((FLASH0.UBABTOP2 & (1uL << RBA_REG_FLASH0_UBABTOP2_VLD_POS)) == (1uL << RBA_REG_FLASH0_UBABTOP2_VLD_POS)))
    {
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0xA0000000u | (FLASH0.UBABTOP2 & 0x00FFFFE0u); // read error address
    }
    else if((FLASH0.UBABSTAT3 != 0x0u) && ((FLASH0.UBABTOP3 & (1uL << RBA_REG_FLASH0_UBABTOP3_VLD_POS)) == (1uL << RBA_REG_FLASH0_UBABTOP3_VLD_POS)))
    {
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0xA0000000u | (FLASH0.UBABTOP3 & 0x00FFFFE0u); // read error address
    }
#endif
    else
    {
        /* no valid uncorrectable ECC flash address available */
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].syndrom_u32 = 0x0u;
        rba_Emm_EccUnCorrFlashAddr_st->unCorrFlashAddr_ast[0].address_u32 = 0x0u;
    }
}

/**
 ***************************************************************************************************
 * \brief flash uncorrectable ECC address buffer clear function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function clears the flash uncorrectable ECC address buffer.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccClearUnCorrFlashAddresses();
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Emm_EccClearUnCorrFlashAddresses(void)
{
    /* Reset ENDINIT */
    Mcu_Rb_ResetEndInit();

    /* clear all FLASH uncorrectable ECC error addresses from the address buffer */
    FLASH0.UBABCFG0 |= (1uL << RBA_REG_FLASH0_UBABCFG0_CLR_POS);      // Clears the complete UBAB0.
    FLASH0.UBABCFG1 |= (1uL << RBA_REG_FLASH0_UBABCFG1_CLR_POS);      // Clears the complete UBAB1.

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    FLASH0.UBABCFG2 |= (1uL << RBA_REG_FLASH0_UBABCFG2_CLR_POS);      // Clears the complete UBAB2.
    FLASH0.UBABCFG3 |= (1uL << RBA_REG_FLASH0_UBABCFG3_CLR_POS);      // Clears the complete UBAB3.
#endif

    /* Set ENDINIT */
    Mcu_Rb_SetEndInit();
}

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/* ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ */

/* #if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)) */
#endif
/* ******************************************** */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

