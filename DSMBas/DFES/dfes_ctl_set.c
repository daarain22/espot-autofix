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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DFES_stCtlSetting;
uint8 DFES_stDTCRecUpdt;    /* AUTOSAR Dem_DisableDTCRecordUpdate */
uint8 DFES_stDTCStorage;    /* AUTOSAR 3.14 Dem_DisableDTCStorage */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/**
 ***************************************************************************************************
 * This function stops or resumes the storage of DFCs in the error memory.
 *
 * It can be used to implement diagnostic service $85 ControlDTCSetting
 *
 * NOTE: per switch (bit) global coordination is necessary!
 *
 * \param       setType = to indicate whether storage shall stop or start again
 * \param       ctlOption = additional control option (not used)
 * \return      0 if failed, 1 if succeeded
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_ctlSetting( uint setType, uint ctlOption)
{
    uint stReturn; /* buffer for return value */

    stReturn = 1;

    switch (setType)
    {
        case DFES_CTLSET_DIA_OFF : /* The server shall stop the setting of DTCs  */
        {
            DSM_LCK_START();
            SrvB_SetBitU8(&DFES_stCtlSetting, DFES_CTLSET_TESTER_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_DIA_ON : /* The server shall resume the setting of DTCs */
        {
            DSM_LCK_START();
            SrvB_ClrBitU8(&DFES_stCtlSetting, DFES_CTLSET_TESTER_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_NVRAM_LCK : /* The error memory is locked during postdrive  */
        {
            DSM_LCK_START();
            SrvB_SetBitU8(&DFES_stCtlSetting, DFES_CTLSET_NVRAM_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_NVRAM_RLS : /* The NVRAM is released again (cancelled postdrive) */
        {
            DSM_LCK_START();
            SrvB_ClrBitU8(&DFES_stCtlSetting, DFES_CTLSET_NVRAM_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_DISABLE_DTC_REC_UPDT :
        /* disable environment data update for existing entries */
        {
            DSM_LCK_START();
            SrvB_SetBitU8(&DFES_stDTCRecUpdt, DFES_DTC_REC_UPDT_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_ENABLE_DTC_REC_UPDT :
        /* re-enable environment data update for existing entries */
        {
            DSM_LCK_START();
            SrvB_ClrBitU8(&DFES_stDTCRecUpdt, DFES_DTC_REC_UPDT_POS);
            DSM_LCK_END();
            break;
        }

        case DFES_CTLSET_SET_DISABLE_DTC_STORAGE_MSK :
        /* disable creation of new entries for certain DTCGroups / events */
        /* DTCGroups are bit coded, all groups are enabled by 0x00 */
        {
            DFES_stDTCStorage = (uint8)ctlOption;
            break;
        }


        default:
        {
            stReturn = 0;
            break;
        }
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
