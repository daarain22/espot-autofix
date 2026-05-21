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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - predebouncing of fault checks: function switch.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"     /* Project definitions */
#include "ddrc_inf.h"   /* Interface header */


/*
 ***************************************************************************************************
 * function pointer tabel
 ***************************************************************************************************
 */

/* define a function pointer table to enable quick routing to the debounce functions */
uint (*const DSM_PreDebFunc[]) (DSM_DFCType CName, uint stResult, uint stAttrib, uint32 tiDiff) =
{
    &DSM_DebTiRow,
    &DSM_DebEvntRow,
    &DSM_DebTiUD,
    &DSM_DebEvntUD,
    &DSM_DebTiUDSm,
    &DSM_DebEvntUDSm,
    &DSM_DebTiRowSm,
    &DSM_DebEvntRowSm,
    &DSM_DebNative
};


/**
 ***************************************************************************************************
 * Debounced fault check report interface, for DDRC debounced DFCs
 *
 * This function debounces the test result and
 * reports the new fault state informations to the DSM,
 * via the native interface. For the real debounce functionallity
 * subroutines are called depending on the assigned debounce method
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 ok, 15 defect, >8 FCM entry)
 * \param            stAttrib = tested recognition behaviour, test conditions
 * \param            tiDiff = time difference since last call in us
 * \return           debounce state (Bit0 = preliminary defect, Bit1 = finally defect,
 *                                   Bit2 = preliminary healed, Bit 3 = tested)
 * \seealso          DSM-API Description
 * \usedresources    status word in status array of fault check, pre debouncing counter and status
 *                   for debounced DFC's
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_DebRepCheck(
        DSM_DFCType CName
       ,uint        stResult
       ,uint        stAttrib
       ,uint32      tiDiff
)
{
    uint stReturn;
    uint32 stEnMode;        /* buffer of enabled disable conditions */
    uint32 stClbDisblMsk;   /* buffer for DFC specific disbale mask (application value) */
    uint16 numDfc;
    bool stDisblCondOff;    /* TRUE if no disable condition is active */


    numDfc = CName.id;
    stReturn = DSM_ST_DEB_STAGE_OK_VALUE; /* default value */

    if ((numDfc < DSM_ctCfgPreDebNoDebMax) || (numDfc >= DSM_ctCfgPreDebArMonInternalMax))
    {
        /* Dfc uses original DGS DDRC debounce method
         * DSM_DebRepCheck() accepts even calls for native debounced DFCs */

        /* get current enable modes from DSM configuration */
        #if (DFC_DISBLMSKBYTES_SY != 4)
        stEnMode = (uint32)DFC_GetEnModes();
        #else
        stEnMode = DFC_GetEnModes32();
        #endif

        /* get DFC specific mask with relevant disable conditions (calibration value)*/
        stClbDisblMsk = DFC_GetCtlDisableMsk(numDfc);

        /* get disable condition state from calibrated disableMask and internal disable requests */
        stDisblCondOff = (bool)((!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
                                 &&((stEnMode & stClbDisblMsk) == 0u)
                                 &&((uint)DFES_stCtlSetting == 0u));

        /* check the general enable conditions for the fault check.
           If   (update of inhibit handler required also under disable conditions)
             || (no disable bit is set)
           do a normal debounce + reset debouncing, else reset debouncing  */
        if(  (!DFC_GetCtlDisblBehvMsk(numDfc))
           ||(stDisblCondOff != FALSE)
        )
        {
            stReturn = ((*DSM_PreDebFunc[CName.debmode]) (CName, stResult, stAttrib, tiDiff));

            /* check for debounce counter reset although update of inhibit handler is required */
            /* using this feature reduces usable inhibit limits to 0% debounce level */
            if(stDisblCondOff == FALSE)  /* disable is active */
            {
                /* reset the debouncing */
                DSM_ResetDebounce(CName);
                /* and generate return value */
                stReturn = DSM_GetDebStatus(CName);
            }
        }
        else
        {
            /* reset the debouncing */
            DSM_ResetDebounce(CName);
            /* and generate return value */
            stReturn = DSM_GetDebStatus(CName);
        }
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
