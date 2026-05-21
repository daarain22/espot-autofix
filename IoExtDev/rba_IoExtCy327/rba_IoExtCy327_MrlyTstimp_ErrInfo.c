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
***************************************************************************************************
</RBHead>*/

//--------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
#include "rba_IoExtCy327_Prv.h"

#if ( RBA_IOEXTCY327_CFG_DIAGPWR_API == STD_ON )

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

static   Std_ReturnType  rba_IoExtCy327_SetMrlyTestImp(uint16  idSignal_u16);
static   Std_ReturnType  rba_IoExtCy327_GetMrlyErrInfo(uint16  idSignal_u16,uint32  * stDiagInfo_pu32 );

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoDiagPwr_DeviceInterfaceMrly_tst rba_IoExtCy327_MrlyDiagInterface_cst =
{
    &rba_IoExtCy327_GetMrlyErrInfo,
    &rba_IoExtCy327_SetMrlyTestImp
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#endif

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_IoExtCy327_SetMrlyTestImp : Request a testimpulse for the powerstage
 *
 * Request a testimpulse to evaluate all error cases which can be detected by the chip
 * This routine set the impulse request flag. The background process check the flags and
 * start the testimpulse via SPI if possible.
 *
 * \param           void
 * \return          uint32          bit coded error information (and additional chip info)
 * \retval                          0x00 = started
 * \retval                          0x01 = not started (still reserved by further request)
 *
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtCy327_SetMrlyTestImp(uint16  idSignal_u16)
{
    Std_ReturnType valReturn = E_OK;
    const rba_IoExtCy327_SignalConfig_tst *signalCfgId_cacst = rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast;
    uint16 mrlySignalID_u16 = signalCfgId_cacst[idSignal_u16].xMrlyVltSplySignalNum_u8 ;
    uint32*   xMainRelay_u32 =  &rba_IoExtCy327_VarChipInfo_s.diagMainRelay_u32;
    /*--------------------------------------------------------------------------------------------*/
     /*check whether the configuration dataset has been update*/
    if(NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_MRLYTESTIMP,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        valReturn = E_NOT_OK;
    }
    else if (RBA_IOEXTCY327_CFG_MAX_NO_MRLY <= mrlySignalID_u16  )
    {
 #if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_MRLYTESTIMP,
                         RBA_IOEXTCY327_E_PARAM_RANGE );
 #endif
        valReturn = E_NOT_OK;
        /* check if a testimpulse sequence is still requestet or running */
    }
    else if((*xMainRelay_u32 & RBA_IOEXTCY327_DIAGMR_ACTV) == RBA_IOEXTCY327_TSTIMPULSE_NOT_REQ_RUNN)
    {
        /* free -> then set request for first sequence*/
        *xMainRelay_u32  |= RBA_IOEXTCY327_DIAGMR_T0_TSTREQ;
        valReturn = E_OK;  /*------------> OK, testimpulse request flag set                */
    }
    else
    {
        valReturn = E_NOT_OK;   /*------------> ERROR, not started (reserved by further request)*/
    }

    return(valReturn);
}


/**
 ***************************************************************************************************
 * rba_IoExtCy327_GetErrorInfo : Get error information ofthe mainrelay
 *
 * Function return the error information about the main relay
 * =================================================================================================
// ==================================================================================================
// provide Bitpos for Error Info interfaces of devices - given by Rba_IoDiagPs
//
//      updated since last call
//      |
//      | Testimpulse finished
//      | | T0 testimpulse running
//      | | | T0 testimpulse requested
//      | | | | T1 testimpulse running
//      | | | | | T1 testimpulse requested
//      | | | | | | T2 testimpulse running
//      | | | | | | | T2 testimpulse requested
//      | | | | | | | |
//      | | | | | | | |
//      | | | | | | | |
//      | | | | | | | |               COM error (communication error)
//      | | | | | | | |               |
//      | | | | | | | |               |         OL tested flag
//      | | | | | | | |               |         | OT tested flag
//      | | | | | | | |               |         | | SCG tested flag
//      | | | | | | | |               |         | | | SCB tested flag
//      | | | | | | | |               |         | | | |
//      | | | | | | | |               |         | | | |
//      | | | | | | | |               |         | | | |         OL error (open load)
//      | | | | | | | |               |         | | | |         | OT error (overtemperature)
//      | | | | | | | |               |         | | | |         | | SCG error (short to ground)
//      | | | | | | | |               |         | | | |         | | | SCB error (short to battery)
//      | | | | | | | |               |         | | | |         | | | |
//      V V V V V V V V               V         V V V V         V V V V
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     | | | | | | | | |0|0|0|0|0|0|0| |0|0|0|0| | | | |0|0|0|0| | | | |
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     |       |       |       |       |       |       |       |       |
//     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0
//                 :                   :               :
//                 :                   :               +-+-+-+-+-+-+-+-+
//                 :                   :               |0|0|0|0| | | | | PwrStgDiag_pst->flgErr_u8
//                 :                   :               +-+-+-+-+-+-+-+-+
//                 :                   +-+-+-+-+-+-+-+-+
//                 :                   |0|0|0|0| | | | |                 PwrStgDiag_pst->flgTester_u8
//                 :                   +-+-+-+-+-+-+-+-+
//                 :   +-+-+-+-+-+-+-+-+
//                 :   |0|0|0|0|0|0|0| |                                 rba_IoExtCy327_Prv_DevVar_st.flgComErr_u8
//                 :   +-+-+-+-+-+-+-+-+
// ....+-+-+-+-+-+-+-+-+
// : : | | | | | | | | |                                                  PwrStgDiag_pst->stTestPulse_u8
// ....+-+-+-+-+-+-+-+-+
//
// =================================================================================================

 *
 * =================================================================================================
 *
 * \param           void
 * \return          uint32          bit coded error information
 * \retval                          bit0 : SCB error (short to battery)
 * \retval                          bit1 : SCG error (short to ground)
 * \retval                          bit2 : OT error (overtemperature)
 * \retval                          bit3 : OL error (open load)
 * \retval                          bit8 : SCB tested flag
 * \retval                          bit9 : SCG tested flag
 * \retval                          bit10: OT tested flag
 * \retval                          bit11: OL tested flag
 * \retval                          bit16: COM error (communication error)
 * \retval                          bit24: T2 testimpulse requested
 * \retval                          bit25: T2 testimpulse running
 * \retval                          bit26: T1 testimpulse requested
 * \retval                          bit27: T1 testimpulse running
 * \retval                          bit28: T0 testimpulse requested
 * \retval                          bit29: T0 testimpulse running
 * \retval                          bit30: Testimpulse finished
 * \retval                          bit31: updated since last call
 * =================================================================================================
*/

static Std_ReturnType rba_IoExtCy327_GetMrlyErrInfo(uint16  idSignal_u16, uint32  * stDiagInfo_pu32 )
{
    Std_ReturnType valReturn = E_OK;
    const rba_IoExtCy327_SignalConfig_tst *signalCfgId_cacst = rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast;
    uint16 mrlySignalID_u16 = signalCfgId_cacst[idSignal_u16].xMrlyVltSplySignalNum_u8 ;
    uint32*  xMainRelay_u32 =  &rba_IoExtCy327_VarChipInfo_s.diagMainRelay_u32;
    /*check whether the configuration dataset has been update*/
   if(NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst)
   {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
       (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_GETMRLYERRINFO,
                        RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
       valReturn = E_NOT_OK;

   }
   else if ( NULL_PTR == stDiagInfo_pu32 )
   {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
       (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_GETMRLYERRINFO,
                        RBA_IOEXTCY327_E_PARAM_NULL );
#endif
       valReturn = E_NOT_OK;
   }
   else if (RBA_IOEXTCY327_CFG_MAX_NO_MRLY <= mrlySignalID_u16 )
   {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
       (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_GETMRLYERRINFO,
                        RBA_IOEXTCY327_E_PARAM_RANGE );
#endif
       valReturn = E_NOT_OK;
   }
   else
   {
       /**Core lock to have data consistency for *xMainRelay_u32 */
       SchM_Enter_rba_IoExtCy327_GlobalVariables();
       *stDiagInfo_pu32 =  *xMainRelay_u32;
       /* reset the new flag and the finished flags and all error flags                        */
       *xMainRelay_u32  &= ~ (RBA_IOEXTCY327_DIAGMR_NEW       | RBA_IOEXTCY327_DIAGMR_TSTFIN |   /* clear status */
                              RBA_IOEXTCY327_DIAGMR_SCB_VALID | RBA_IOEXTCY327_DIAGMR_SCB    |   /* clear error  */
                              RBA_IOEXTCY327_DIAGMR_SCG_VALID | RBA_IOEXTCY327_DIAGMR_SCG    |   /* clear error  */
                              RBA_IOEXTCY327_DIAGMR_OL_VALID  | RBA_IOEXTCY327_DIAGMR_OL     |
                              RBA_IOEXTCY327_DIAGMR_COM                                       ); /* clear error  */
       SchM_Exit_rba_IoExtCy327_GlobalVariables();
   }

    return(valReturn);
}
#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H


#endif //#if (RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE == STD_ON )
#endif //#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)


//! @}
