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
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_PRV_H
#define RBA_IODIAGPS_PRV_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPs_Prv_Types.h"
#include "rba_IoDiagPs_Det.h"


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_DUMMY_DIAG_INFORMATION  0x00000000uL

#define RBA_IODIAGPS_CONF_NO_DEM_EVENT            0xFFFFu

/** Amount of rasters after which a non-finished testpulse is requested again */
#define RBA_IODIAGPS_TSTPLS_RETRGRED_MAX               10

/** Testpulse timer values */
#define RBA_IODIAGPS_TSTPLSTMR_NO                     0x00
#define RBA_IODIAGPS_TSTPLSTMR_EVRYRSTER              0x01

/** Defines for bit masks for fixed signal configuration */
#define RBA_IODIAGPS_CONF_SIG_NO_TSTPLS               0x01u
#define RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN          0x02u

/** Defines for bit masks to switch signal related functionality on/off */
#define RBA_IODIAGPS_SIG_NO_TSTPLS                    0x01u
#define RBA_IODIAGPS_SIG_NO_DEMRPRT                   0x02u
#define RBA_IODIAGPS_SIG_NO_DIAG                      0x04u

/** Defines for bit masks to switch error related functionality on/off */
#define RBA_IODIAGPS_ERR_SCB_NO_TSTPLS                0x01u
#define RBA_IODIAGPS_ERR_SCB_NO_DEMRPRT               0x01u
#define RBA_IODIAGPS_ERR_SCG_NO_TSTPLS                0x02u
#define RBA_IODIAGPS_ERR_SCG_NO_DEMRPRT               0x02u
#define RBA_IODIAGPS_ERR_OT_NO_TSTPLS                 0x04u
#define RBA_IODIAGPS_ERR_OT_NO_DEMRPRT                0x04u
#define RBA_IODIAGPS_ERR_OL_NO_TSTPLS                 0x08u
#define RBA_IODIAGPS_ERR_OL_NO_DEMRPRT                0x08u

/** Usability information */
#define RBA_IODIAGPS_USE_DIO     ((uint8)( 0x01u << RBA_IODIAGPS_SIGTYPE_DIO ))
#define RBA_IODIAGPS_USE_PWM     ((uint8)( 0x01u << RBA_IODIAGPS_SIGTYPE_PWM ))
#define RBA_IODIAGPS_USE_CDRV    ((uint8)( 0x01u << RBA_IODIAGPS_SIGTYPE_CDRV ))
#define RBA_IODIAGPS_USE_ALL     ((uint8)( RBA_IODIAGPS_USE_DIO | RBA_IODIAGPS_USE_PWM | RBA_IODIAGPS_USE_CDRV ))

/*
 * The following macros were created to get rid of annoying compiler warnings.
 * In case no signal is configured the signal id will not be checked as it is always out of range
 */
#if ( RBA_IODIAGPS_NUM_SIGNALS_DIO == 0 )
# define RBA_IODIAGPS_DIO_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGPS_DIO_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGPS_NUM_SIGNALS_DIO )
#endif
#if ( RBA_IODIAGPS_NUM_SIGNALS_PWM == 0 )
# define RBA_IODIAGPS_PWM_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGPS_PWM_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGPS_NUM_SIGNALS_PWM )
#endif
#if ( RBA_IODIAGPS_NUM_SIGNALS_CDRV == 0 )
# define RBA_IODIAGPS_CDRV_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGPS_CDRV_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGPS_NUM_SIGNALS_CDRV )
#endif


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
/* Pointer to the selected post-build configuration data set */
extern P2CONST(rba_IoDiagPs_xPbConfig_tst, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) rba_IoDiagPs_Prv_PbConfig_pcst;
#define  RBA_IODIAGPS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

#define RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
extern CONST(rba_IoDiagPs_DeviceInterfaceDio_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
        rba_IoDiagPs_DummyDeviceInterfaceDio_cst;

extern CONST(rba_IoDiagPs_DeviceInterfacePwm_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
        rba_IoDiagPs_DummyDeviceInterfacePwm_cst;

extern CONST(rba_IoDiagPs_DeviceInterfaceCdrv_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
        rba_IoDiagPs_DummyDeviceInterfaceCdrv_cst;
#define RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
extern FUNC( Std_ReturnType, RBA_IODIAGPS_CODE ) rba_IoDiagPs_Prv_CpyRlvSrvData(
    uint16 idSignal_u16,
    uint8 xSigType_u8,
    P2CONST( rba_IoDiagPs_Prv_xSignalServiceUsage_tst, AUTOTMATIC, RBA_IODIAGPS_APPL_DATA ) xSignalServiceUsage_pst,
    P2VAR( rba_IoDiagPs_Prv_dataSrv_tst, AUTOTMATIC, RBA_IODIAGPS_APPL_DATA ) xSrvData_pst );
#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H

#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

#endif /* END RBA_IODIAGPS_PRV_H */

/*
*! @}
*/
