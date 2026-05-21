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
 * \rba_comp rba_Byp
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Byp.h"
#include "rba_Byp_rba_Byp.h"
#include "rba_Byp_Prv.h"

#if RBA_BYP_ENABLE

#define  RBA_BYP_START_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"

/* State variable of tuning protection. */
#if (RBA_BYP_XCP_ENABLE == 1)
uint8  rba_Byp_EcuSecuIsActive_u8;
#endif

#if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )
/* Export internal variable for inline functions. Do not use directly */
uint8 rba_Byp_stDisableActivation_u8;
#endif

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"

/* RBA_BYP_ENABLE */
#endif


#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

#if RBA_BYP_ENABLE


/**
 ***************************************************************************************************
 * rba_Byp_EcuSecuIsActive
 *
 * give state of tuning protection
 *
 * \param   -
 * \return  state of tuning protection
 * \retval 0: tuning protection is not active
 *         1: tuning protection is active --> No Bypass allowed
 ***************************************************************************************************
 */
/* ToDo: rba_Byp_EcuSecuIsActive should be inlined */
uint32 rba_Byp_EcuSecuIsActive(void)
{
    uint32 EcuSecuIsActive_u32 = 0; // return value

    #if 0  // EcuSecu does not provide the needed service yet. Therfore this code is ignored
    uint32 adFn_u32;
    EcuMode_ModeType_t (*EcuMode_pfn)(void);

    /* Attention: If Tuning protection modul is not existing, it is not possible to activate the bypass. */

    /* Check if tuning protection is active  */
    adFn_u32 = MemLay_GetIntInfo(IB_TP_SUBID, (uint32)TPROT_ECUMODE_GETMODE_E);
    /* IGNORE RULE 0305: Cast from 32-bit value to pointer is necessary.
                         Changes in code must be done when this code is ported to a none 32-bit µC */
    EcuMode_pfn = (EcuMode_ModeType_t(*)(void))adFn_u32;
    if (EcuMode_pfn != NULL)
    {
        if (ECUMODE_APPLICATION_E != EcuMode_pfn())
        {
            /* ECU is not in Calibration mode, because tuning protection is active */
            EcuSecuIsActive_u32 = 1;
        }
        else
        {
            /* ECU is in Calibration mode, Bypass can be activated */
            EcuSecuIsActive_u32 = 0;
        }
    }
    #endif

    return EcuSecuIsActive_u32;
}

/*  RBA_BYP_ENABLE */
#endif


/**
 ***************************************************************************************************
 * rba_Byp_Init
 *
 * Initialization process for to initialize all kinds of .
 *
 * \param   -
 * \return  -
 * \retval
 ***************************************************************************************************
 */
void rba_Byp_Init(void)
{
    #if RBA_BYP_ENABLE
    #if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )

    uint32 stEcuGlobal_u32 = 0;

        #if (RBA_BYP_ETK_ENABLE == 1)
            #if (RBA_BYPETK_DISTAB_VERSION != 17)
                stEcuGlobal_u32 |= rba_BypEtk_Init() << (uint32)rba_BypDrv_stPosEtk_e;
            #endif
        #endif

        #if (RBA_BYP_INT_ENABLE == 1)
            stEcuGlobal_u32 |= rba_BypInt_Init() << (uint32)rba_BypDrv_stPosInt_e;
        #endif

        #if (RBA_BYP_XCP_ENABLE == 1)
            stEcuGlobal_u32 |= rba_BypXcp_Init() << (uint32)rba_BypDrv_stPosXcp_e;
        #endif

    rba_Byp_stEcuGlobal = (uint8)stEcuGlobal_u32;

    /* ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) ) */
    #endif
    /* RBA_BYP_ENABLE */
    #endif
    return;
}

/**
 ***************************************************************************************************
 * rba_Byp_InitEnd
 *
 * Check if Stimuli-Data is available
 * Process must be placed at the end of the iniEnd-Task
 *
 * \param   -
 * \return  -
 * \retval
 ***************************************************************************************************
 */
void rba_Byp_InitEnd(void)
{
    #if RBA_BYP_ENABLE
    #if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )

    uint32 stEcuGlobal_u32 = 0;


    #if (RBA_BYP_ETK_ENABLE == 1)
        #if (RBA_BYPETK_DISTAB_VERSION != 17)
        stEcuGlobal_u32 |= rba_BypEtkIniEnd() << (uint32)rba_BypDrv_stPosEtk_e;
        #endif
    #endif

    #if (RBA_BYP_INT_ENABLE == 1)
    stEcuGlobal_u32 |= ( rba_BypInt_StateMachine(RBA_BYPDRV_NO_INI) << (uint32)rba_BypDrv_stPosInt_e );
    #endif

    #if (RBA_BYP_XCP_ENABLE == 1)
    stEcuGlobal_u32 |= rba_BypXcp_Init() << (uint32)rba_BypDrv_stPosXcp_e;
    #endif

    rba_Byp_stEcuGlobal = (uint8)stEcuGlobal_u32;

    /* ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) ) */
    #endif
    /* RBA_BYP_ENABLE */
    #endif

    return;
}


/**
 ***************************************************************************************************
 * rba_Byp_StateMachine - statemaschine for all kinds of Bypass
 *
 * The bypass state machine decides to activate the bypass or resets the ECU in case of
 * a communication problem with the external interface
 *
 * \param
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Byp_StateMachine(void)
{
    #if RBA_BYP_ENABLE
    #if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )

    uint32 stEcuGlobal_u32 = 0;

    #if (RBA_BYP_ETK_ENABLE == 1)
        #if (RBA_BYPETK_DISTAB_VERSION != 17)
            /* Switch ETK-statemachine from waiting to active, if stimuli data is available */
            stEcuGlobal_u32 |= ( rba_BypEtk_StateMachine(RBA_BYPDRV_NO_INI) << (uint32)rba_BypDrv_stPosEtk_e );
        #endif
    #endif

    #if (RBA_BYP_INT_ENABLE == 1)
    stEcuGlobal_u32 |= ( rba_BypInt_StateMachine(RBA_BYPDRV_NO_INI) << (uint32)rba_BypDrv_stPosInt_e );
    #endif

    #if (RBA_BYP_XCP_ENABLE == 1)
    stEcuGlobal_u32 |= ( rba_BypXcp_StateMachine() << (uint32)rba_BypDrv_stPosXcp_e );
    #endif

    rba_Byp_stEcuGlobal = (uint8)stEcuGlobal_u32;

    return;

    /* ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) ) */
    #endif
    /* RBA_BYP_ENABLE */
    #endif
}


#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"



/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
