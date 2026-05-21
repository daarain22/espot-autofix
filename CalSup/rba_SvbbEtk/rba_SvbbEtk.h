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

#ifndef RBA_SVBBETK_H
#define RBA_SVBBETK_H



/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/* Bypassing of 64bit values with HBB is not supported at the moment */
#define RBA_SVBB_HBB64_SUPPORTED    0

#define RBA_SVBBETK_VARIANT_STANDARD   0
#define RBA_SVBBETK_VARIANT_VOLKSWAGEN 1


#if (RBA_SVBB_ETK_ENABLE == 0)
/* This function will not be called by every file that includes svbb.h !                           */
LOCAL_INLINE uint32 rba_SvbbEtk_isActive(void);
LOCAL_INLINE uint32 rba_SvbbEtk_isActive(void)
{
    return 0uL;
}
#endif


#if (RBA_SVBB_ETK_ENABLE != 0)

/*
 ***************************************************************************************************
 * typedefs
 ***************************************************************************************************
 */

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
/* States for rba_SvbbEtk_stEnable */
typedef enum
{
    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
    RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E             = 7,
    RBA_SVBBETK_DISABLE_PROCESS_E                       = 6,
    #endif
    RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E   = 5,
    RBA_SVBBETK_WAITING_FOR_STIMDATA_E                  = 4,
    RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E                  = 3,
    RBA_SVBBETK_WAITING_FOR_CALLABEL_E                  = 2,
    RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E       = 1,
    RBA_SVBBETK_INACTIVE_E                              = 0
}rba_SvbbEtk_stEnable_ten;

#endif

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
/* States for rba_SvbbEtk_stEnable in statemachine_V2*/
typedef enum
{
    RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E                   = 8,
    RBA_SVBBETK_ERROR_FROM_ENABLED_E                        = 7,
    RBA_SVBBETK_STIMULI_VALUES_MISSING_E                    = 6,
    RBA_SVBBETK_STATE_OFF_SAFE_E                            = 5,
    RBA_SVBBETK_NO_WRITEBACK_E                              = 4,
    RBA_SVBBETK_ENABLED_E                                   = 3,
    RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E   = 2,
    RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E  = 1,
    RBA_SVBBETK_NO_CONFIGURATION_E                          = 0
}rba_SvbbEtk_stEnable_ten;

#endif


/*
 ***************************************************************************************************
 * Extern declarations: functions
 ***************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"


extern uint32 rba_SvbbEtk_isActive(void);

/* Functions are used by rba_Byp */
#if (RBA_SVBB_HBB64_SUPPORTED == 1)
extern rba_Svbb_uint64 rba_SvbbEtk_GetHbbValue64(const uint32 SP_cu32, const uint32 Vector_cu32, rba_Svbb_uint64 Value_u64);
#endif

extern uint32 rba_SvbbEtk_GetHbbValue32(const uint32 SP_cu32, const uint32 Vector_cu32, uint32 Value_u32);
extern uint16 rba_SvbbEtk_GetHbbValue16(const uint32 SP_cu32, const uint32 Vector_cu32, uint16 Value_u16);
extern uint8  rba_SvbbEtk_GetHbbValue8 (const uint32 SP_cu32, const uint32 Vector_cu32, uint8  Value_u8);


#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"
#endif


/*
 ***************************************************************************************************
 * Extern declarations: variables
 ***************************************************************************************************
*/



/* RBA_SVBBETK_H */
#endif



/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
