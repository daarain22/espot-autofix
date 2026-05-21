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


/**
 * \rba_comp rba_SyC_Power
 * \ingroup rba_SyC
 * \brief Implementation of System Control's Power Supply Device Switch-On Reasons
 *
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_IoSigPwr.h"
#include "rba_Reset.h"
#include "rba_T15.h"

#include "Bfx.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

//error ids
#define RBA_SYC_POWERON_ERROR_NOT_INITIALIZED       (0)           /// Sub-Module Power-On is not initialized
#endif


#define RBA_SYC_POWERON_CRITICAL_SECTION_ID 1


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE VIOLATION: Variable is read via debugger. */
static VAR(boolean, AUTOMATIC) rba_SyC_PowerOn_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static VAR(uint8,                         AUTOMATIC)  rba_SyC_PowerOn_Prv_Reasons_u8;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_PowerOn_PowerFail_ten, AUTOMATIC)  rba_SyC_PowerOn_Prv_PowerFail_e;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_PowerOn_Reasons_MP;                  /// Switch-On reasons
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/* prototype of local functions */
static void rba_SyC_PowerOn_Prv_GetPowerFail(rba_SyC_PowerOn_PowerFail_ten* PowerFail_pe);
static void rba_SyC_PowerOn_Prv_GetWakeups(uint8* Reason_pu8);


/* check if hardware wakeup sources of Stabi (e.g. CY327) could be read */
static void rba_SyC_PowerOn_Prv_GetWakeups(uint8* Reason_pu8)
{

    Std_ReturnType                      PwrWak_StdRet;
    uint8                               PwrWakSrc_u8;

    /* get external data */
    PwrWak_StdRet       = rba_IoSigPwr_ReadWakeUpSources(   &PwrWakSrc_u8);

    if (PwrWak_StdRet == E_OK)
    {
        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_CAN) == TRUE )
        {
            /* store CAN-Wakeup */
            Bfx_SetBit_u8u8(Reason_pu8, (uint8)RBA_SYC_POWERON_REASON_CAN_IDX);
        }

        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN1) == TRUE )
        {
            /* store PIN(1)-Wakeup */
            Bfx_SetBit_u8u8(Reason_pu8, (uint8)RBA_SYC_POWERON_REASON_WAK1_IDX);
        }

        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2) == TRUE )
        {
            /* store PIN(2)-Wakeup */
            Bfx_SetBit_u8u8(Reason_pu8, (uint8)RBA_SYC_POWERON_REASON_WAK2_IDX);
        }

        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN3) == TRUE )
        {
            /* store PIN(3)-Wakeup */
            Bfx_SetBit_u8u8(Reason_pu8, (uint8)RBA_SYC_POWERON_REASON_WAK3_IDX);
        }

        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER) == TRUE )
        {
            /* store StopCounter-Wakeup */
            Bfx_SetBit_u8u8(Reason_pu8, (uint8)RBA_SYC_POWERON_REASON_STC_IDX);
        }
    }
}


/* calculate power fail only on power-on (or if it could not determined before) */
static void rba_SyC_PowerOn_Prv_GetPowerFail(rba_SyC_PowerOn_PowerFail_ten* PowerFail_pe)
{
    #ifndef RBA_SYC_USE_PWR_BIT_API
    rba_IoSigPwr_ReturnType_ten         PwrFail_Ret;
    #else
    Std_ReturnType                      PwrFail_StdRet;
    #endif
    boolean                             PwrFail_b;

    #ifndef RBA_SYC_USE_PWR_BIT_API
    PwrFail_Ret         = rba_IoSigPwr_ReadPwrFailStatus(&PwrFail_b);
    #else
    PwrFail_StdRet      = rba_IoSigPwr_GetReg_Pf_U_Sup(&PwrFail_b);
    #endif

    if((*PowerFail_pe) == RBA_SYC_POWERON_POWERFAIL_UNKNOWN)
    {
        /* process power fail information */
        #ifndef RBA_SYC_USE_PWR_BIT_API
        if(PwrFail_Ret == rba_IoSigPwr_stComplete_e)
        #else
        if(PwrFail_StdRet == E_OK)
        #endif
        {
            if(PwrFail_b == TRUE)
            {
                (*PowerFail_pe) = RBA_SYC_POWERON_POWERFAIL_TRUE;
            }
            else
            {
                (*PowerFail_pe) = RBA_SYC_POWERON_POWERFAIL_FALSE;
            }
        }
        else
        {
            (*PowerFail_pe) = RBA_SYC_POWERON_POWERFAIL_UNKNOWN;
        }
    }
}



/**
 * \brief System Control Power Supply Device Evaluate Switch-On Reasons
 *
 * \rba_service_id 85
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Evaluate Switch-On Reasons.
 * \internal This function reads e.g. from CY327 the status of the WAK-registers at the time of the initialization after a power-on.
 */
FUNC(void, AUTOMATIC) rba_SyC_PowerOn_Init(void)
{
    /* variables */
    rba_SyC_PowerOn_PowerFail_ten       PowerFail_e;
    uint8                               Reason_u8;


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_POWERON_ENTER_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);
    {
        Reason_u8    = rba_SyC_PowerOn_Prv_Reasons_u8;
        PowerFail_e  = rba_SyC_PowerOn_Prv_PowerFail_e;
    }
    RBA_SYC_POWERON_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);


    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/

    /* calculate switch-on reason(s) only on power-on */
    if(Reason_u8 == 0)
    {
        /* check terminal 15 status */
        if( rba_T15_Signal_Get() == rba_T15_Signal_On_e )
        {
            /* store T15-Wakeup */
            Bfx_SetBit_u8u8(&Reason_u8, (uint8)RBA_SYC_POWERON_REASON_ON_IDX);
        }

        /* check if hardware wakeup sources of Stabi (e.g. CY327) could be read */
        rba_SyC_PowerOn_Prv_GetWakeups(&Reason_u8);
    }

    /* calculate power fail only on power-on (or if it could not determined before) */
    rba_SyC_PowerOn_Prv_GetPowerFail(&PowerFail_e);


    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_POWERON_ENTER_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);
    {
        rba_SyC_PowerOn_Prv_Reasons_u8  = Reason_u8;
        rba_SyC_PowerOn_Prv_PowerFail_e = PowerFail_e;
        rba_SyC_PowerOn_Prv_isInitialized_b = TRUE;
    }
    RBA_SYC_POWERON_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);
    // do not use local variables below this line because they are not updated

    /* update measurement points */
    rba_SyC_PowerOn_Reasons_MP = (uint8)rba_SyC_PowerOn_Prv_Reasons_u8;
}


/**
 * \brief System Control Power Supply Device clear power fail information
 *
 * \rba_service_id 86
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Clear power fail information.
 * \warning This function shall not be used if any other function takes care of this, e.g. BattU.
 *
 * \internal This function clears e.g. Power-fail bit in CY327.
 */
FUNC(void, AUTOMATIC) rba_SyC_PowerOn_Init2(void)
{
    #ifndef RBA_SYC_USE_PWR_BIT_API
    (void)rba_IoSigPwr_SetReg_Pf_U_Sup(FALSE); // can be removed in future because this is configurable in driver
    #else
    (void)rba_IoSigPwr_SetReg_Pf_U_Sup(FALSE);
    #endif
}



/* API */

/**
 * \brief User API of System Control Power Supply Device to get Switch On Reasons
 * \ingroup grp_rba_SyC_PowerOn
 *
 * \rba_service_id 87
 * \rba_reentrant
 * \rba_sync
 *
 * \retval 0x01 Wakeup via pin WAK1 was detected
 * \retval 0x02 Wakeup via StoPCounter was detected
 * \retval 0x04 Wakeup via CAN was detected
 * \retval 0x08 Wakeup via pin ON was detected
 * \retval 0x10 Wakeup via pin WAK2 was detected
 * \retval 0x20 Wakeup via pin WAK3 was detected
 * \see rba_SyC_PowerOn_ReasonIdx_ten
 *
 * \par Description:
 * Get Switch On Reasons.
 *
 * \note Multiple bits can be set in return at the same time.
 *
 */
FUNC(uint8, AUTOMATIC) rba_SyC_PowerOn_GetSwitchOnReasons(void)
{
    /* variables */
    uint8   Reasons_u8;

    /* check if sub-component is initialized */
    if(rba_SyC_PowerOn_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERON_GETSWITCHONREASONS_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERON_ERROR_NOT_INITIALIZED);
        #endif
    }

    /* get internal data */
    RBA_SYC_POWERON_ENTER_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);
    {
        Reasons_u8 = rba_SyC_PowerOn_Prv_Reasons_u8;
    }
    RBA_SYC_POWERON_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);

    return Reasons_u8;
}


/**
 * \brief User API of System Control Power Supply Device to get Power Fail Information
 * \ingroup grp_rba_SyC_PowerOn
 *
 * \rba_service_id 88
 * \rba_reentrant
 * \rba_sync
 *
 * \retval
 * \retval RBA_SYC_POWERON_POWERFAIL_UNKNOWN The power fail information is unknown, e.g. initialization is not completed or there was an error accessing the device
 * \retval RBA_SYC_POWERON_POWERFAIL_TRUE The device detected a power fail.
 * \retval RBA_SYC_POWERON_POWERFAIL_FALSE The device detected no power fail.
 *
 * \par Description:
 * Get Power Fail Information
 *
 */
FUNC(rba_SyC_PowerOn_PowerFail_ten,   AUTOMATIC) rba_SyC_PowerOn_GetPowerFailInformation(void)
{
    /* variables */
    rba_SyC_PowerOn_PowerFail_ten         PowerFail_e;

    /* check if sub-component is initialized */
    if(rba_SyC_PowerOn_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERON_GETPOWERFAILINFORMATION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERON_ERROR_NOT_INITIALIZED);
        #endif
    }

    /* get internal data */
    RBA_SYC_POWERON_ENTER_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);
    {
        PowerFail_e = rba_SyC_PowerOn_Prv_PowerFail_e;
    }
    RBA_SYC_POWERON_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERON_CRITICAL_SECTION_ID);

    return PowerFail_e;
}


/*! @} */
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
