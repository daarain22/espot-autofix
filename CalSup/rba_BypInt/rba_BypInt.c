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

#include "rba_Byp.h"

#include "rba_Byp_rba_BypInt.h"
#include "rba_BypInt_Prv.h"

#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


#if (RBA_BYP_INT_ENABLE != 0)

#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"
rba_BypInt_tst  rba_BypInt_st;
#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 ***************************************************************************************************
 * rba_BypInt_Init - statemaschine initialization for Internal bypass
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
uint32 rba_BypInt_Init(void)
{
    uint32 stEcuGlobal_u32;
    /* initalize internal bypass ascet state for 0 -> 1 detection                                 */
    rba_BypInt_st.EnableOld_u8   = SchM_CData_rba_BypInt_rba_BypInt_Enable_C();
    rba_BypInt_st.stEcu_en       = rba_BypDrv_Inactive_e;

    /* Switch Int-statemachine from inactive to waiting, if BypInt_stAscet_C == 2 */
    /* Switch ETK-statemachine from inactive to waiting, if BypEtk_stAscet_C == 2 */
    stEcuGlobal_u32 = rba_BypInt_StateMachine(RBA_BYPDRV_IS_INI);

    return stEcuGlobal_u32;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_INT_ENABLE != 0) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
