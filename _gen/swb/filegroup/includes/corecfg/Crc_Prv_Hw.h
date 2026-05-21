/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef CRC_PRV_HW_H
#define CRC_PRV_HW_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Crc_Prv_Srv_Hw.h"
#include "rba_BswSrv.h"
/*
 **************************************************************************************************************
 * Include of the addresses for the register of the IFX CRC-HW. The constant RBA_REG_FCE_H
 * already is defined with the hardware-specific file-name to include (e.g. rba_Reg_fce_ifx_dev4.h).
 **************************************************************************************************************
 */
#include RBA_REG_FCE_H

/* Mcu.h is required to change the phase back to init temporary */
#include "Mcu.h"
/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
/* mapping of autosar core numbers (logical) to ifx core numbers (physical) */
#define CRC_PRV_IFX_CORE_0        0  /* BSW : phys. 0, log. 0 */
#define CRC_PRV_IFX_CORE_1        1  /* ASW + Lockstep Code : phys. 0, log. 1 */
#define CRC_PRV_IFX_CORE_2        2  /* ASW : phys. 2 log. 2 */

#define CRC_PRV_IFX_CFG(X)          ((*(X)).CFG)    /* Macro for the configuration register of the FCE engine */
#define CRC_PRV_IFX_INP(X)          ((*(X)).IR)     /* Macro for the input register of the FCE engine */
#define CRC_PRV_IFX_INTRES(X)       ((*(X)).CRC)    /* Macro for the interium result register of the FCE engine */
#define CRC_PRV_IFX_RES(X)          ((*(X)).RES)    /* Macro for the result register of the FCE engine */

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/
LOCAL_INLINE uint32 Crc_Prv_CalcCRC32REVH04C11DB7_Hw (const uint8* Crc_DataPtr, const uint32 Crc_Length_u32, uint32 Crc_StartValue_u32);
LOCAL_INLINE uint32 Crc_Prv_BytesForSwCount_Hw(const uint32 Crc_Length_u32, uint32 Crc_StartValue_u32);    
LOCAL_INLINE uint32 Crc_Prv_CalculateCrc32_Hw(const uint8* Crc_DataPtr, uint32 Crc_Length_u32, uint32 Crc_StartValue_u32);                      
LOCAL_INLINE rba_Reg_FCE_Input_CRC_tst* Crc_Prv_DetectCrcEngineToUse_Hw(void);
LOCAL_INLINE void Crc_Prv_GetRegisterValues_Hw(uint32* registerValues_au32, const rba_Reg_FCE_Input_CRC_tst* const Crc_Address_s_ptr);
LOCAL_INLINE void Crc_Prv_SetRegisterValues_Hw(const uint32* const registerValues_au32, rba_Reg_FCE_Input_CRC_tst* Crc_Address_s_ptr);
LOCAL_INLINE void Crc_Prv_Config_Hw(rba_Reg_FCE_Input_CRC_tst *Crc_Address_s_ptr);
LOCAL_INLINE void Crc_Prv_CalculateCrc_Hw(uint32 const* Crc_data_u32, rba_Reg_FCE_Input_CRC_tst *Crc_Address_s_ptr);
LOCAL_INLINE uint32 Crc_Prv_Result_Hw(rba_Reg_FCE_Input_CRC_tst const *Crc_Address_s_ptr);
LOCAL_INLINE boolean Crc_Prv_UseSoftware_Hw(void);

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
*/
/*
 **********************************************************************************************************************
 * Crc_Prv_DetectCrcEngineToUse_Hw
 *
 * \brief checks which of the two Ifx Crc engines shall be used
 *
 * A-periodical: General function can be called by the Start-Function.
 *
 * \return   rba_Reg_FCE_Input_CRC_tst*     address of the crc engine
 **********************************************************************************************************************
 */
LOCAL_INLINE rba_Reg_FCE_Input_CRC_tst* Crc_Prv_DetectCrcEngineToUse_Hw(void)
{
    rba_Reg_FCE_Input_CRC_tst *Crc_Prv_Engine_u32;

    /* the core to crc hardware assignment is configurable */
    /* default configuration : */  
    /* BSW core gets always crc engine 0, ASW core gets always crc engine 1 */
    
    /* read number of crc engine in CrcHWTable */
    Crc_Prv_Engine_u32 = (&(FCE.CRC[Crc_Core_2_CrcHWTable[rba_BswSrv_GetPhysCore()].Crc32_HW]));
    
    return (Crc_Prv_Engine_u32);
}

/*
 **********************************************************************************************************************
 * Crc_Prv_GetRegisterValues_Hw
 *
 * \brief stores the the data of the registers of the flexible Crc Engine into registerValues_au32:
 *
 * [0]: data of the configuration register.
 * [1]: data of the input register.
 **********************************************************************************************************************
 */
LOCAL_INLINE void Crc_Prv_GetRegisterValues_Hw(uint32* registerValues_au32, const rba_Reg_FCE_Input_CRC_tst* const Crc_Address_s_ptr)
{
    /*
     ******************************************************************************************
     * Saving the registers of the crc engine. This is important if a task, currently
     * using the crc calculation is interrupted by another task. If the interrupting task
     * also executes the crc calculation, the data on the registers in manipulated.
     * This is why the registers must be set back to the original state (with original data).
     * Here the original data is loaded from the register.
     ******************************************************************************************
     */
     registerValues_au32[0] = CRC_PRV_IFX_INP(Crc_Address_s_ptr);
     registerValues_au32[1] = CRC_PRV_IFX_INTRES(Crc_Address_s_ptr);
}

/*
 **********************************************************************************************************************
 * Crc_Prv_SetRegisterValues_Hw
 *
 * \brief restores the the data of the registers of the flexible Crc Engine with the data stored in registerValues_au32:
 *
 * [0]: data of the configuration register.
 * [1]: data of the input register.
 **********************************************************************************************************************
 */
LOCAL_INLINE void Crc_Prv_SetRegisterValues_Hw(const uint32* const registerValues_au32, rba_Reg_FCE_Input_CRC_tst * Crc_Address_s_ptr )
{
    /*
     ******************************************************************************************
     * Restoring the registers of the crc engine. This is important if a task, currently
     * using the crc calculation is interrupted by another task. If the interrupting task
     * also executes the crc calculation, the data on the registers in manipulated.
     * This is why the registers must be set back to the original state (with original data).
     * Here the registers are set back to the original state.
     ******************************************************************************************
     */
    CRC_PRV_IFX_INP(Crc_Address_s_ptr)  = registerValues_au32[0];
    CRC_PRV_IFX_INTRES(Crc_Address_s_ptr) = registerValues_au32[1];
}

/*
 **********************************************************************************************************************
 * Crc_Prv_Config_Hw
 *
 * \brief sets the configuration and the status register of the crc engine for the crc32 calculation.
 * Also the CRC calculation registers on IFX are enabled.
 *
 * A-periodical: General function can be called by the Start-Function.
 *
 * \param    rba_Reg_FCE_Input_CRC_tst* Crc_Address_s_ptr,    address of the crc engine
 **********************************************************************************************************************
 */
LOCAL_INLINE void Crc_Prv_Config_Hw(rba_Reg_FCE_Input_CRC_tst *Crc_Address_s_ptr)
{
    /*
     *****************************************************************************************************************
     * Enables the CRC calculation-registers on IFX. There is an if-condition before setting the bit.
     * This is because the setting of the bit requires to go into the init-phase and to leave it again after
     * setting the bit. The switching of the phases is more time consuming than one if-condition. In the functions
     * (switching phases) there are if-conditions used as well as additional operations. The following condition,
     * makes the whole procedure (switching phases and setting the bit) just must run once.
     *****************************************************************************************************************
     */
    if(FCE.CLC != 0)
    {
    	Mcu_Rb_ResetEndInit();
        FCE.CLC = 0;
        Mcu_Rb_SetEndInit();
    }

    /* Sets the interim result back to zero in the CRC register of IFX */
    CRC_PRV_IFX_INTRES(Crc_Address_s_ptr) = ((uint32)0);

    /* The configuration is not set anymore because it already uses the proper configuration by default.
     * This configuration is not allowed to be changed. */
}

/*
 **********************************************************************************************************************
 * Crc_Prv_CalculateCrc_Hw
 *
 * \brief sets the input register of the crc engine to start the crc calculation
 *
 * Periodical: General function can be called by the Update-Function.
 *
 * \param    uint32 const*    Crc_data_u32,        input data for the crc calculation
 * \param    rba_Reg_FCE_Input_CRC_tst* Crc_Address_s_ptr,   address of the crc engine
 **********************************************************************************************************************
 */
LOCAL_INLINE void Crc_Prv_CalculateCrc_Hw(uint32 const* Crc_data_u32, rba_Reg_FCE_Input_CRC_tst *Crc_Address_s_ptr)
{
    CRC_PRV_IFX_INP(Crc_Address_s_ptr) = ((*Crc_data_u32));
}

/*
 **********************************************************************************************************************
 * Crc_Prv_Result_Hw
 *
 * \brief returns the result of the crc calculation (RES register)
 *
 * A-Peridoical: General function  Result_Prv_Crc_Hw can be called by the finish-function
 *
 * \param    rba_Reg_FCE_Input_CRC_tst const* Crc_Address_s_ptr,   address of the crc engine
 * \return   uint32                                      result of crc calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Crc_Prv_Result_Hw(rba_Reg_FCE_Input_CRC_tst const* Crc_Address_s_ptr)
{
    return CRC_PRV_IFX_RES(Crc_Address_s_ptr);
}
    
/**
 **********************************************************************************************************************
 * Crc_Prv_CalcCRC32REVH04C11DB7_Hw
 *
 * \brief calculates the checksum on the hardware
 *
 * \param    const uint8  *const Crc_DataPtr,      Pointer to start address of data block
 * \param    const uint32        Crc_Length,       Length of data block to be calculated in bytes
 * \param          uint32        Crc_StartValue32  Start value when the algorithm starts
 * \return         uint32                          Rest after polynomial division *const Crc_DataPtr / CRC8H1D
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Crc_Prv_CalcCRC32REVH04C11DB7_Hw (const uint8* Crc_DataPtr, 
                             const uint32 Crc_Length_u32, uint32 Crc_StartValue_u32)
{
    /*
     ****************************************************************************************
     * result_u32 gets as value the negated start-value (xored with 0xFFFFFFFF).
     * Commonly, it will be overwritten by the Crc hardware calculation. But sometimes
     * all is calculated by software. This is done by continuing with the software calculation
     * by the use of the hardware calculation result. The hardware Crc result is used as
     * start value. The hardware calculation is directly negating the result. This is why
     * the software calculation (just in special cases SW is necessary) needs to back calculate
     * the negation. If now result_u32 still holds the start-value, it would be back-calculated
     * although it was never negated. To solve this, a negation is done here. So the back
     * calculation of the negated start-value leads again to the original start-value.
     ****************************************************************************************
     */
    uint32 result_u32          = (Crc_StartValue_u32  ^ ((uint32)CRC_XOR_VALUE32));
    uint32 leftForSw_u32       = ((uint32)0);
    uint32 crcTemp;
    uint32_least  index;
    const uint8* data_u8_ptr   = Crc_DataPtr;


    leftForSw_u32  = Crc_Prv_BytesForSwCount_Hw(Crc_Length_u32, Crc_StartValue_u32);

    if(leftForSw_u32 < Crc_Length_u32)
    {
        result_u32 = Crc_Prv_CalculateCrc32_Hw(Crc_DataPtr, (Crc_Length_u32 - leftForSw_u32), Crc_StartValue_u32);
    }

    data_u8_ptr += (Crc_Length_u32 - leftForSw_u32);

    /*
     *******************************************************************************************************************
     * The reason for "result_u32 ^ CRC_XOR_VALUE32" is that the xor must be back calculated.
     * The hardware calculation includes directly the negation of the result (xor with 0xFFFFFFFF). This is correct if 
     * it is the final result. If it is an interim result, this step must be revoked, so it can be used as startvalue 
     * for a following calculation.
     *
     * This result is finally again negated because it is not directly included in the software calculation.
     * But the final result requires this step, according to AR 4.0 Rev. 2.
     *******************************************************************************************************************
     */
     
    /* Initialization of temporary crc result */ 
    crcTemp = result_u32 ^ ((uint32)CRC_XOR_VALUE32);
                     
    for (index = 0; index < leftForSw_u32; ++index)
    {
        /* Impact of temporary rest on next crc rest */
        crcTemp ^= data_u8_ptr[index];

        crcTemp = (crcTemp >> ((uint8)CRC_32_REVH04C11DB7_JUNK)) ^
                   CRC_32_REVH04C11DB7_Tbl[crcTemp & ((uint8)CRC_32_TABLEMASK)];
    }  
    result_u32 = crcTemp ^ ((uint32)CRC_XOR_VALUE32);
                    
    return (result_u32);
}

/**
 **********************************************************************************************************************
 * Crc_Prv_UseSoftware_Hw
 *
 * \brief checks if the current core can use hardware or software crc solution
 *
 * A-periodical: General function can be called by the Start-Function.                                 
 *
 * \return   boolean     TRUE: software solution must be used
 *                       FALSE: hardware solution can be used                  
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Crc_Prv_UseSoftware_Hw(void)
{
    boolean useSoftware_b = FALSE;
    uint8_least physCore_u8 = rba_BswSrv_GetPhysCore();
        
        
    /* If the physcial core number is greater than 2, an additional core has been added.     */ 
    /* For this core there is no CRC engine left.                                            */
    /* If no CRC hardware unit is assigned to the core the core has to use software solution.*/
    if ((physCore_u8 > 2) || (Crc_Core_2_CrcHWTable[physCore_u8].Crc32_HW == HW_UNDEFINED))
    {
        useSoftware_b = TRUE;
    }
        
    return (useSoftware_b);
}

/**
 **********************************************************************************************************************
 * Crc_Prv_BytesForSwCount_Hw
 *
 * \brief checks how many of the bytes must be calculated by software
 *
 * A-periodical: General function can be called by the Start-Function.
 *
 * \return   uint32  The amount of bytes, the software has to calculate
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Crc_Prv_BytesForSwCount_Hw(const uint32 Crc_Length_u32, uint32 Crc_StartValue_u32)
{
    uint32 bytesForSwCount_u32 = ((uint32)0);


    if(Crc_Prv_UseSoftware_Hw() != FALSE)
    {
        bytesForSwCount_u32 = Crc_Length_u32;
    }
    else
    {
        if ((Crc_Length_u32 < ((uint32)4)) && (Crc_StartValue_u32 != ((uint32)0x00000000)))
        {
            bytesForSwCount_u32 = Crc_Length_u32;
        }
    }

    return (bytesForSwCount_u32);
}

/**
**********************************************************************************************************************
* Crc_Prv_CalculateCrc32_Hw
*
* \brief This function is to proceed the whole crc_32-calculation for the use of the AUTOSAR-function: Crc_CalculateCRC32
*
* \param    Crc_DataPtr         Pointer to the start address of the data block
* \param    Crc_Length_u32      Length of data block to be calculated in bytes
* \param    Crc_StartValue_u32  Start value when the algorithm starts
* \return                       Rest after polynomial division *const Crc_DataPtr / CRCH16H1021
**********************************************************************************************************************
*/
LOCAL_INLINE uint32 Crc_Prv_CalculateCrc32_Hw(const uint8* Crc_DataPtr, uint32 Crc_Length_u32, uint32 Crc_StartValue_u32)
{
    uint32 save_registerData_au32 [3];
    uint32 i_u32;
    uint32 result_u32;
   	uint32 start_value_u32 = Crc_StartValue_u32;
    uint32 Crc_StartValueForFirstCalc_u32;
    uint32 Crc_StartValueRemaining_u32;
    uint32 data_tmp_u32;
    const uint8* data_u8_ptr = Crc_DataPtr;
    rba_Reg_FCE_Input_CRC_tst* Crc_Address_s_ptr;
    uint8_least leftBytes_u8 = Crc_Length_u32 % 4;
    

    /* Reversion of the start-value */
    Crc_Prv_ReverseBytes_Hw(&start_value_u32);

    Crc_StartValueForFirstCalc_u32 = start_value_u32;
    Crc_StartValueRemaining_u32 = start_value_u32;

    /* get the address of the crc engine */
    Crc_Address_s_ptr = Crc_Prv_DetectCrcEngineToUse_Hw();

    /* Get the data out of the register of the Crc engine, that will be manipulated */
    Crc_Prv_GetRegisterValues_Hw(save_registerData_au32, Crc_Address_s_ptr);

    /* call Crc_Prv_Config_Hw to set the configuration register */
    Crc_Prv_Config_Hw (Crc_Address_s_ptr);

    /*
     *********************************************************************************************************
     * CRC32 calculation
     * Note: If the input has a length of less than 4 bytes and the start value is not zero,
     * the software solution is called. For all other inputs there is a hardware solution offered.
     * If the input length is not a multiple of 4, the smaller part is calculated as first step.
     * Therefore the startvalue must be moved so it can be xored exactly with the bits that are used
     * for the first calculation and not with the empty bits. By doing this, a part of the start-value
     * can remain for the second calculation.
     *********************************************************************************************************
     */
    if(leftBytes_u8 > 0)
    {
        /* See explanation in the comment above. */
        Crc_StartValueForFirstCalc_u32 >>= (32 - (leftBytes_u8 << 3));

        /* To get the complement of leftBytes_u8, (4 [Amount of bytes in uint32] - leftBytes_u8) is calculated */
        Crc_StartValueRemaining_u32 <<= (leftBytes_u8 << 3);

        /* leftBytes_u8 Stands for the amount of bytes */
        data_tmp_u32 = Crc_Prv_Convert_AU8ToU32_Hw(data_u8_ptr, leftBytes_u8);

        /* Going on in the memory because leftBytes_u8 bytes have been calculated */
        data_u8_ptr += leftBytes_u8;

        /* Including the startvalue into the current calculation */
        data_tmp_u32 ^= Crc_StartValueForFirstCalc_u32;
        

        /* call Crc_Prv_CalculateCrc_Hw to start the calculation */
        Crc_Prv_CalculateCrc_Hw(&data_tmp_u32, Crc_Address_s_ptr);
    }

    /* For the first time calculating (of whole 4 bytes) Crc_StartValueRemaining_u32 must be considered. *
     * To avoid checking this everytime in loop, the first calculation (of whole 4 bytes) is separated.  */
    if(Crc_Length_u32 >= 4)
    {
        data_tmp_u32 = Crc_Prv_Convert_AU8ToU32_Hw(data_u8_ptr, 4);
        data_u8_ptr += 4;

        /* Including the startvalue into the current calculation */
        data_tmp_u32 ^= Crc_StartValueRemaining_u32;
        

        /* call Crc_Prv_CalculateCrc_Hw to start the calculation */
        Crc_Prv_CalculateCrc_Hw(&data_tmp_u32, Crc_Address_s_ptr);
    }

    /*
     ******************************************************************************************************************************
     This is the main calculation in a loop. In every round 4 bytes are calculated by once. This is why in the condition
     "(i_u32 + 3) < Crc_Length_u32" 3 is added to the counter i_u32. Because just if there are at least 4 bytes left
     a next round of the loop is possible. It is also the reason that i_u32 increments always by 4 ("i_u32 += 4").
     The reason that i_u32 starts with 4 ("i_u32 = 4") is that already one calculation with 4 bytes has been executed in advance.
     ******************************************************************************************************************************
     */
    for(i_u32 = 4; (i_u32 + 3) < Crc_Length_u32; i_u32 += 4)
    {
        data_tmp_u32 = Crc_Prv_Convert_AU8ToU32_Hw(data_u8_ptr, 4);
        data_u8_ptr += 4;
        

        /* call Crc_Prv_CalculateCrc_Hw to start the calculation */
        Crc_Prv_CalculateCrc_Hw(&data_tmp_u32, Crc_Address_s_ptr);
    }

    /* call Crc_Prv_Result_Hw to get the result of the crc calculation */
    result_u32 = Crc_Prv_Result_Hw(Crc_Address_s_ptr);

    /* Restore the registers for the interrupted task by setting back the data of the changed CRC-engine registers*/
    Crc_Prv_SetRegisterValues_Hw(save_registerData_au32, Crc_Address_s_ptr);

    return (result_u32);
}

/* CRC_PRV_HW_H */
#endif
