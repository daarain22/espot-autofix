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
 *
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IODIAGHBR_PRV_H
#define RBA_IODIAGHBR_PRV_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHbr_Det.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_DUMMY_DIAG_INFORMATION      0x00000000ul

#define RBA_IODIAGHBR_CONF_NO_DEM_EVENT                0xFFFFu

/* Defines for bit masks to switch signal related functionality on/off */
#define RBA_IODIAGHBR_SIG_NO_TSTPLS                       0x01
#define RBA_IODIAGHBR_SIG_NO_DEMRPRT                      0x02
#define RBA_IODIAGHBR_SIG_NO_DIAG                         0x04

/* Defines for bit masks to switch error related functionality on/off */
#define RBA_IODIAGHBR_ERR_SCG1_NO_TSTPLS                  0x01
#define RBA_IODIAGHBR_ERR_SCG1_NO_DEMRPRT                 0x01
#define RBA_IODIAGHBR_ERR_SCB1_NO_TSTPLS                  0x02
#define RBA_IODIAGHBR_ERR_SCB1_NO_DEMRPRT                 0x02
#define RBA_IODIAGHBR_ERR_SCG2_NO_TSTPLS                  0x04
#define RBA_IODIAGHBR_ERR_SCG2_NO_DEMRPRT                 0x04
#define RBA_IODIAGHBR_ERR_SCB2_NO_TSTPLS                  0x08
#define RBA_IODIAGHBR_ERR_SCB2_NO_DEMRPRT                 0x08
#define RBA_IODIAGHBR_ERR_SCOL_NO_TSTPLS                  0x10
#define RBA_IODIAGHBR_ERR_SCOL_NO_DEMRPRT                 0x10
#define RBA_IODIAGHBR_ERR_OL_NO_TSTPLS                    0x20
#define RBA_IODIAGHBR_ERR_OL_NO_DEMRPRT                   0x20
#define RBA_IODIAGHBR_ERR_OT_NO_TSTPLS                    0x40
#define RBA_IODIAGHBR_ERR_OT_NO_DEMRPRT                   0x40
#define RBA_IODIAGHBR_ERR_UV_NO_TSTPLS                    0x80
#define RBA_IODIAGHBR_ERR_UV_NO_DEMRPRT                   0x80

/* Defines for validity of diagnosis information */
#define RBA_IODIAGHBR_DIAGINFO_DISCARDED                  0x00
#define RBA_IODIAGHBR_DIAGINFO_WAITSTATE                  0x01
#define RBA_IODIAGHBR_DIAGINFO_EVALUATED                  0x02

// The following macro is created to get rid of annoying compiler warnings.
// In case no signal is configured the signal id will not be checked as it is always out of range
#if ( RBA_IODIAGHBR_NUM_SIGNALS == 0 )
# define RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGHBR_NUM_SIGNALS )
#endif

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IODIAGHBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
/* Pointer to the selected post-build configuration data set */
extern P2CONST(rba_IoDiagHbr_PbConfig_tst, AUTOMATIC, RBA_IODIAGHBR_APPL_CONST) rba_IoDiagHbr_Prv_PbConfig_pcst;
#define  RBA_IODIAGHBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H

#define RBA_IODIAGHBR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
extern CONST(rba_IoDiagHbr_DeviceInterface_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED) rba_IoDiagHbr_DummyDeviceInterface_st;
#define RBA_IODIAGHBR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H

/* Runtime diagnosis data */
#define  RBA_IODIAGHBR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
extern rba_IoDiagHbr_SigDiagData_tst rba_IoDiagHbr_SigDiagData_ast [RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES];
#define  RBA_IODIAGHBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H

/*
**********************************************************************************************************************
* LOCAL INLINE FUNCTION
**********************************************************************************************************************
*/
/*!
 ***************************************************************************************************
 * \Local inline function rba_IoDiagHbr_Prv_GetCfgSigId
 * \brief This inline function is to the signal Id in the cfg data.
 *
 *
 * \param[in]       idSignal_cu16       Identifier of the Hbr signal for which diag info is needed.
 * \param[out]      numCfgSigId         Signal Id from Cfg data
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 *
 ***************************************************************************************************
 */

LOCAL_INLINE Std_ReturnType rba_IoDiagHbr_Prv_GetCfgSigId(
        const uint16 idSignal_cu16,
        uint16 * numCfgSigId_pu16,
        uint8    serviceID_u8
    )
{
    Std_ReturnType stRetVal;   /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for Diagosis Signal */

    numDiagSig_u16 = 0xFFFF;       /* Initialise to invalid value */

    stRetVal = E_NOT_OK; /* Initialise return value to "Result pointer contains an invalid value" */

    if (rba_IoDiagHbr_Prv_PbConfig_pcst != NULL_PTR)
    {
        /* check range of the Signal Id*/
        if ( RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE(idSignal_cu16))
        {
            /* Get the signal id from PbConfig data array */
            numDiagSig_u16 = rba_IoDiagHbr_Prv_PbConfig_pcst->hbrSignalConfig_cpcau16[idSignal_cu16];

            /* Set returned value to E_OK*/
            stRetVal = E_OK;
        }
        else
        {
            /* Signal Id out of range */
            RBA_IODIAGHBR_DET_REPORTERROR(serviceID_u8, RBA_IODIAGHBR_E_PARAM_INVLDSIGIDX)
         }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHBR_DET_REPORTERROR(serviceID_u8, RBA_IODIAGHBR_E_PARAM_NOINIT)
    }

    *numCfgSigId_pu16 = numDiagSig_u16;

    return (stRetVal);
}

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


#endif /* END RBA_IODIAGHBR_PRV_H */

