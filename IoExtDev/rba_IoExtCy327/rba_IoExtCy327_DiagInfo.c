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

//---------------------------------------------------------------------------------------------------------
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

#include "rba_IoExtCy327_Prv.h"

#if ( RBA_IOEXTCY327_CFG_DIAGPWR_API == STD_ON )

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

static Std_ReturnType rba_IoExtCy327_SplyGetDiagInfo(  uint16  idSignal_u16, uint32* stDiagInfo_pu32 );

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoDiagPwr_DeviceInterfaceVltSply_tst rba_IoExtCy327_VltSplyDiagInterface_cst =
{
    &rba_IoExtCy327_SplyGetDiagInfo
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_IoExtCy327_SplyGetDiagInfo : Get information of the sensor supplies (config and errors)
 *
 * Function return the information about the sensor supplies
 * =================================================================================================
 *
// provide Bitpos for Error Info interfaces of devices - given by rba_IoDiagPwr
//
//      updated since last call
//      |

//      |
//      | | | |                       COM error (communication error)
//      | | | |                       |
//      | | | |                       |         UV tested flag
//      | | | |                       |         | OT tested flag
//      | | | |                       |         | | SCG tested flag
//      | | | |                       |         | | | OV tested flag
//      | | | |                       |         | | | |
//      | | | |                       |         | | | |
//      | | | |                       |         | | | |         UV error (open load)
//      | | | |                       |         | | | |         | OT error (overtemperature)
//      | | | |                       |         | | | |         | | SCG error (short to ground)
//      | | | |                       |         | | | |         | | | OV error (short to battery)
//      | | | |                       |         | | | |         | | | |
//      V V V V                       V         V V V V         V V V V
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     | |0|0|0|0|0|0|0|0|0|0|0|0|0|0| |0|0|0|0| | | | |0|0|0|0| | | | |
//     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     |       |       |       |       |       |       |       |       |
//     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0

 *
 * =================================================================================================
 *
 * =================================================================================================
*/


static Std_ReturnType rba_IoExtCy327_SplyGetDiagInfo( uint16  idSignal_u16, uint32* stDiagInfo_pu32 )
{

     Std_ReturnType        valReturn      = E_OK;
#if( (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) || (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON) )
     uint32*       xSensorSupply_u32   =  &rba_IoExtCy327_VarChipInfo_s.diagSensorSupply_u32;
#endif

    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_GET_DIAG_INFO,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        valReturn = E_NOT_OK;
    }
    else
    {
        if ( NULL_PTR == stDiagInfo_pu32 )
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
           (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                            RBA_IOEXTCY327_INSTANCE_ID,
                            RBA_IOEXTCY327_SERVICE_ID_GET_DIAG_INFO,
                            RBA_IOEXTCY327_E_PARAM_NULL );
#endif
               valReturn = E_NOT_OK;
        }
    }

#if( (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) || (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON) )

    if(valReturn != E_NOT_OK)
    {
        switch (rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast[idSignal_u16].xMrlyVltSplySignalNum_u8)
        {
            case RBA_IOEXTCY327_G1:
            {
                if((*xSensorSupply_u32 & RBA_IOEXTCY327_DIAGSS_G1_NEW) == RBA_IOEXTCY327_DIAGSS_G1_NEW)
                {
                    /* make a bit field 32bit for Chip error and for G1 erros*/
                    /*Since OT is always testable so tested flag is always set if new diag info is available*/
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();
                    *stDiagInfo_pu32 = (  (*xSensorSupply_u32 &  (( RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS1   |
                                                                    RBA_IOEXTCY327_DIAGSS_SS1_UV     |
                                                                    RBA_IOEXTCY327_DIAGSS_SS1_OV     |
                                                                    RBA_IOEXTCY327_DIAGSS_SS1_SCG )))|
                                                                    RBA_IOEXTCY327_TESTEDFLAG_OT

                                       );

                    /* check if G1 is tested */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G1_TESTED ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_TESTEDFLAG_GX );
                    }


                    /* Clear the G1 bit from the original bit field */
                    /* reset the new flag and the finished flags and all error flags */


                    *xSensorSupply_u32  &= ~ (  RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS1 |
                                                RBA_IOEXTCY327_DIAGSS_SS1_UV |
                                                RBA_IOEXTCY327_DIAGSS_SS1_OV |
                                                RBA_IOEXTCY327_DIAGSS_SS1_SCG|
                                                RBA_IOEXTCY327_DIAGSS_G1_TESTED
                                              );
                    SchM_Exit_rba_IoExtCy327_GlobalVariables();
                }
            }

            break;

            case RBA_IOEXTCY327_G2:
            {
                if((*xSensorSupply_u32 & RBA_IOEXTCY327_DIAGSS_G2_NEW)== RBA_IOEXTCY327_DIAGSS_G2_NEW)
                {
                    /*create bit field for Chip errors*/
                    /*Since OT is always testable so tested flag is always set if new diag info is available*/
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();
                    *stDiagInfo_pu32 =  (*xSensorSupply_u32 & ( RBA_IOEXTCY327_TESTEDFLAG_OT ));

                    /* check if new flag is set */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G2_NEW ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_NEW );
                    }
                    /* check if G2 OT error is there */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS2_OT ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_OT );
                    }
                    /* check if G2 comm error is there */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS2_COM ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_COM );
                    }
                    /* check if G2 is tested */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G2_TESTED ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_TESTEDFLAG_GX );
                    }

                    /*create bit field for G2 errors*/
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS2_UV ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_UV );
                    }
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS2_OV ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_OV );
                    }
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS2_SCG ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_SCG );
                    }



                    /* reset the new flag and G2 errors from the original bit field */

                    *xSensorSupply_u32  &= ~ (  RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS2 |
                                                RBA_IOEXTCY327_DIAGSS_SS2_UV |
                                                RBA_IOEXTCY327_DIAGSS_SS2_OV |
                                                RBA_IOEXTCY327_DIAGSS_SS2_SCG|
                                                RBA_IOEXTCY327_DIAGSS_G2_TESTED
                                              );
                    SchM_Exit_rba_IoExtCy327_GlobalVariables();
                }
            }


            break;

            case RBA_IOEXTCY327_G3:
            {
                if((*xSensorSupply_u32 & RBA_IOEXTCY327_DIAGSS_G3_NEW)== RBA_IOEXTCY327_DIAGSS_G3_NEW )
                {
                    /*create bit field for Chip errors*/
                    /*Since OT is always testable so tested flag is always set if new diag info is available*/
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();
                    *stDiagInfo_pu32 =  (*xSensorSupply_u32 & ( RBA_IOEXTCY327_TESTEDFLAG_OT ));


                    /* check if new flag for G3  is set */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G3_NEW ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_NEW );
                    }
                    /* check if G3 OT error is there */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS3_OT ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_OT );
                    }
                    /* check if G3 comm error is there */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS3_COM ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_COM );
                    }


                    /* check if G3 is tested */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G3_TESTED ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_TESTEDFLAG_GX );
                    }


                    /* make a bit field 32bit for G3 */
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS3_UV ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_UV );
                    }
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS3_OV ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_OV );
                    }
                    if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS3_SCG ) )
                    {
                        Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_SCG );
                    }


                    /* reset the new flag and the finished flags and all error flags */

                    *xSensorSupply_u32  &= ~ (  RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS3 |
                                                RBA_IOEXTCY327_DIAGSS_SS3_UV |
                                                RBA_IOEXTCY327_DIAGSS_SS3_OV |
                                                RBA_IOEXTCY327_DIAGSS_SS3_SCG|
                                                RBA_IOEXTCY327_DIAGSS_G3_TESTED
                                              );
                    SchM_Exit_rba_IoExtCy327_GlobalVariables();
                }
            }

            break;

#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
            case RBA_IOEXTCY327_G4:
            {
            /*Diag info for EVT*/
               if((*xSensorSupply_u32 & RBA_IOEXTCY327_DIAGSS_G4_NEW) == RBA_IOEXTCY327_DIAGSS_G4_NEW)
               {
                   /*create bit field for Chip errors*/
                   SchM_Enter_rba_IoExtCy327_GlobalVariables();
                   *stDiagInfo_pu32 =  (*xSensorSupply_u32 & ( RBA_IOEXTCY327_TESTEDFLAG_OT ));

                   /* check if new flag for G3  is set */
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G4_NEW ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_NEW );
                   }
                   /* check if G3 OT error is there */
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS4_OT ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_OT );
                   }
                   /* check if G3 comm error is there */
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS4_COM ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAPWR_COM );
                   }

                   /* make a bit field 32bit for G4 */
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS4_UV ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_UV );
                   }
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS4_OV ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_OV );
                   }
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_SS4_SCG ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_DIAGSS_SS_SCG );
                   }

                   /* check if G3 is tested */
                   if ( TRUE == Bfx_TstBitMask_u32u32_u8( *xSensorSupply_u32, RBA_IOEXTCY327_DIAGSS_G4_TESTED ) )
                   {
                       Bfx_SetBitMask_u32u32( stDiagInfo_pu32, RBA_IOEXTCY327_TESTEDFLAG_GX );
                   }


                   /* reset the new flag and the finished flags and all error flags */

                   *xSensorSupply_u32  &= ~ (  RBA_IOEXTCY327_DIAGSS_CHIP_ERR_SS4 |
                                               RBA_IOEXTCY327_DIAGSS_SS4_UV |
                                               RBA_IOEXTCY327_DIAGSS_SS4_OV |
                                               RBA_IOEXTCY327_DIAGSS_SS4_SCG|
                                               RBA_IOEXTCY327_DIAGSS_G4_TESTED
                                             );
                   SchM_Exit_rba_IoExtCy327_GlobalVariables();
               }
}
           break;
#endif

            default:
            {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
               (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_GET_DIAG_INFO,
                                RBA_IOEXTCY327_E_PARAM_RANGE );
#endif
               valReturn = E_NOT_OK;

            }
            break;
        }
    }
#else /*(RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) || (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)*/

/*EVT and SS is not configured so whatever id is passed, must be the wrong one*/
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
               (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_GET_DIAG_INFO,
                                RBA_IOEXTCY327_E_PARAM_RANGE );
#endif
    /*input parameter should be made unused if no signal id is configured*/
    RBA_IOEXTCY327_PARAM_UNUSED(idSignal_u16);
    RBA_IOEXTCY327_PARAM_UNUSED(*stDiagInfo_pu32);
    valReturn = E_NOT_OK;
#endif/*#if((RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON)||
           (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON))*/

    return valReturn;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /**  End of RBA_IOEXTCY327_CFG_DIAGPWR_API  **/
#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/


//! @}
