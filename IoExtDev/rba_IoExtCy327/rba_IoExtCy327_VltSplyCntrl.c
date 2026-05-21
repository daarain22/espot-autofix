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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

static Std_ReturnType rba_IoExtCy327_SetVltSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                                 rba_IoSigPwr_SensSplyState_ten stSensSplyState_en );
static Std_ReturnType rba_IoExtCy327_GetVltSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                                 rba_IoSigPwr_SensSplyState_ten* stSignal_pen );

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoSigPwr_SensSplyInterface_tst rba_IoExtCy327_VltSplyCntrlInterface_cst =
{
    &rba_IoExtCy327_SetVltSply,
    &rba_IoExtCy327_GetVltSply
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/*
 ***************************************************************************************************
 * Functions ->
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * rba_IoExtCy327_SetVltSply        This function is used to enable/disable the sensor supplies G1
 *                                  or G2 or G3 of Cy327
 *
 * \param           idSignal_u16   - signal id corresponding to G1 or G2 or G3
 *                  rba_IoSigPwr_SensSplyState_ten  stSensSplyState_pen -
 *                                                               New state of the sensor supply.
 *                                                               rba_IoSigPwr_stSensSplyOff_e
 *                                                               rba_IoSigPwr_stSensSplyOn_e
 *
 * \return          Std_ReturnType - E_OK          - Execution Succesful.
 *                                   E_NOT_OK      - Execution Failed.
 *
 * \note            Schm Locks used for making the API Reentrant.
 *                  i.e To maintain Global Data Consistency.
 *
 ***************************************************************************************************
 */


static Std_ReturnType rba_IoExtCy327_SetVltSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                                 rba_IoSigPwr_SensSplyState_ten stSensSplyState_en )
{
    Std_ReturnType        valReturn = E_NOT_OK;

#if (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON)
    uint8                 powerSetVal_u8;
    uint32*       xSensorSupply_u32   =  &rba_IoExtCy327_VarChipInfo_s.diagSensorSupply_u32;

    /* check whether driver is initialized */
    if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
    {
        /* Check for valid Voltage Supply signal */
        if(idSignal_u16 < RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS)
        {

            switch (rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast[idSignal_u16].xMrlyVltSplySignalNum_u8)
            {
                case RBA_IOEXTCY327_G1:
                {
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();

                    /* Check if to switch off or switch on */
                    if(stSensSplyState_en != rba_IoSigPwr_stSensSplyOff_e)
                    {
                        rba_IoExtCy327_G1disable_b = FALSE;

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_GX_ENA;

                    }
                    else
                    {
                        /* Switch off */

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_G1_MSK;

                        /* Clear the test Pulse recovery counter since Gx is disabled */
                        rba_IoExtCy327_cntrG1TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;

                        rba_IoExtCy327_G1disable_b = TRUE;

                        /* Clear the Tested Flag info for G1 Diag */

                        *xSensorSupply_u32  &= ~ ( RBA_IOEXTCY327_DIAGSS_G1_TESTED );
                    }

                    SchM_Exit_rba_IoExtCy327_GlobalVariables();

                    /* Power set transmission */
                    rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G1_MSK,
                                                                                         powerSetVal_u8);

                    valReturn = E_OK;

                }
                break;
                case RBA_IOEXTCY327_G2:
                {
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();

                    /* Check if to switch off or switch on */
                    if(stSensSplyState_en != rba_IoSigPwr_stSensSplyOff_e)
                    {
                        rba_IoExtCy327_G2disable_b = FALSE;

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_GX_ENA;

                    }
                    else
                    {
                        /* Switch off */

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_G2_MSK;

                        /* Clear the test Pulse recovery counter since Gx is disabled */
                        rba_IoExtCy327_cntrG2TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;

                        rba_IoExtCy327_G2disable_b = TRUE;

                        /* Clear the Tested Flag info for G2 Diag */

                        *xSensorSupply_u32  &= ~ ( RBA_IOEXTCY327_DIAGSS_G2_TESTED );

                    }

                    SchM_Exit_rba_IoExtCy327_GlobalVariables();

                    /* Power set transmission */
                    rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G2_MSK,
                                                                                         powerSetVal_u8);

                    valReturn = E_OK;

                }
                break;
                case RBA_IOEXTCY327_G3:
                {
                    SchM_Enter_rba_IoExtCy327_GlobalVariables();

                    /* Check if to switch off or switch on */
                    if(stSensSplyState_en != rba_IoSigPwr_stSensSplyOff_e)
                    {

                        rba_IoExtCy327_G3disable_b = FALSE;

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_GX_ENA;

                    }
                    else
                    {
                        /* Switch off */

                        powerSetVal_u8 = RBA_IOEXTCY327_INIT_G3_MSK;

                        /* Clear the test Pulse recovery counter since Gx is disabled */
                        rba_IoExtCy327_cntrG3TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;

                        rba_IoExtCy327_G3disable_b = TRUE;

                        /* Clear the Tested Flag info for G3 Diag */

                        *xSensorSupply_u32  &= ~ ( RBA_IOEXTCY327_DIAGSS_G3_TESTED );

                    }

                    SchM_Exit_rba_IoExtCy327_GlobalVariables();

                    /* Power set transmission */
                    rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G3_MSK,
                                                                                         powerSetVal_u8);

                    valReturn = E_OK;

                }
                break;
                default:
                {
                   /* Signal ID passed for other than G1 or G2 or G3 / Not configured in current PB data set */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                   (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_SET_VLTSPLY,
                                    RBA_IOEXTCY327_E_VLTSPLY_INVALID_SIG );
#endif
                }
                break;
            } /* End of switch (rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast[idSignal_u16].xMrlyVltSplySignalNum_u8)*/
        }/* End of if(idSignal_u16 < RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS) */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            // Requested status to be set is invalid for the signal.
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_SET_VLTSPLY,
                             RBA_IOEXTCY327_E_PARAM_RANGE );
        }
#endif
    } /*End of if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst ) */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        // Requested status to be set is invalid for the signal.
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_SET_VLTSPLY,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

#else /* (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) */

    /*input parameter should be made unused if no signal id is configured*/
    RBA_IOEXTCY327_PARAM_UNUSED(idSignal_u16);
    RBA_IOEXTCY327_PARAM_UNUSED(stSensSplyState_en);

#endif /* #if((RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) */

    return valReturn;
}

/**
 *****************************************************************************************************
 * rba_IoExtCy327_GetVltSply        This function is used to get the status of the sensor supplies G1
 *                                  or G2 or G3 of Cy327
 *
 * \param           idSignal_u16          - signal id corresponding to G1 or G2 or G3
 *                  *stSignal_pen         - Pointer to update the status.
 *
 * \return          Std_ReturnType - E_OK          - Execution Succesful.
 *                                   E_NOT_OK      - Execution Failed.
 *
 *****************************************************************************************************
 */

static Std_ReturnType rba_IoExtCy327_GetVltSply( rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                                 rba_IoSigPwr_SensSplyState_ten* stSignal_pen )
{

    Std_ReturnType          valReturn = E_NOT_OK;

#if (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON)
    uint8                   stSignal_u8;

    /* check whether driver is initialized */
    if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
    {
        /* Check for NULL parameter */
        if (NULL_PTR != stSignal_pen )
        {
            /* Check for valid Voltage Supply signal */
            if(idSignal_u16 < RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS)
            {
                switch (rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast[idSignal_u16].xMrlyVltSplySignalNum_u8)
                {
                    case RBA_IOEXTCY327_G1:
                    {

                        /* Read from Power Get */
                       stSignal_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_INIT,RBA_IOEXTCY327_INIT_G1_MSK);

                        /* Check if there is a COM ERROR */
                        if(stSignal_u8 != RBA_IOEXTCY327_PRV_COM_ERR)
                        {
                            if(stSignal_u8 == RBA_IOEXTCY327_INIT_GX_ENA)
                            {
                                *stSignal_pen = rba_IoSigPwr_stSensSplyOn_e;
                            }
                            else
                            {
                                *stSignal_pen = rba_IoSigPwr_stSensSplyOff_e;
                            }

                            valReturn = E_OK;
                        }

                    }
                    break;
                    case RBA_IOEXTCY327_G2:
                    {
                        /* Read from Power Get */
                       stSignal_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_INIT,RBA_IOEXTCY327_INIT_G2_MSK);

                        /* Check if there is a COM ERROR */
                        if(stSignal_u8 != RBA_IOEXTCY327_PRV_COM_ERR)
                        {
                            if(stSignal_u8 == RBA_IOEXTCY327_INIT_GX_ENA)
                            {
                              *stSignal_pen = rba_IoSigPwr_stSensSplyOn_e;
                            }
                            else
                            {
                              *stSignal_pen = rba_IoSigPwr_stSensSplyOff_e;
                            }

                            valReturn = E_OK;

                        }

                    }
                    break;
                    case RBA_IOEXTCY327_G3:
                    {

                        /* Read from Power Get */
                       stSignal_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_INIT,RBA_IOEXTCY327_INIT_G3_MSK);

                        /* Check if there is a COM ERROR */
                        if(stSignal_u8 != RBA_IOEXTCY327_PRV_COM_ERR)
                        {
                            if(stSignal_u8 == RBA_IOEXTCY327_INIT_GX_ENA)
                            {
                              *stSignal_pen = rba_IoSigPwr_stSensSplyOn_e;
                            }
                            else
                            {
                              *stSignal_pen = rba_IoSigPwr_stSensSplyOff_e;
                            }

                            valReturn = E_OK;

                        }

                    }
                    break;

                    default:
                    {
                        /* Signal ID passed for other than G1 or G2 or G3 / Not configured in current PB data set */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                       (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                        RBA_IOEXTCY327_INSTANCE_ID,
                                        RBA_IOEXTCY327_SERVICE_ID_GET_VLTSPLY,
                                        RBA_IOEXTCY327_E_VLTSPLY_INVALID_SIG );
#endif

                    }
                    break;

               }/*End of switch(rba_IoExtCy327_Prv_PbConfig_pcst->Signal_cast[idSignal_u16].xMrlyVltSplySignalNum_u8)*/



            } /* End of if(idSignal_u16 < RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS) */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                // Requested status to be set is invalid for the signal.
                (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                 RBA_IOEXTCY327_INSTANCE_ID,
                                 RBA_IOEXTCY327_SERVICE_ID_GET_VLTSPLY,
                                 RBA_IOEXTCY327_E_PARAM_RANGE );
            }
#endif
        } /* End of  if (NULL_PTR != stval ) */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            // Requested status to be set is invalid for the signal.
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_GET_VLTSPLY,
                             RBA_IOEXTCY327_E_PARAM_NULL );
        }
#endif
    } /* End of if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst ) */
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        // Requested status to be set is invalid for the signal.
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_GET_VLTSPLY,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

#else /* (RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) */

    /*input parameter should be made unused if no signal id is configured*/
    RBA_IOEXTCY327_PARAM_UNUSED(idSignal_u16);
    RBA_IOEXTCY327_PARAM_UNUSED(*stSignal_pen);

#endif /* #if((RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE == STD_ON) */

    return valReturn;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/


