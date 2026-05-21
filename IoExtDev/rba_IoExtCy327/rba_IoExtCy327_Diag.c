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

//-------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"

//-------------------------------------------------------------------------------------------------------------------
//Typedefs
//-------------------------------------------------------------------------------------------------------------------

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

boolean rba_IoExtCy327_G1disable_b;
boolean rba_IoExtCy327_G2disable_b;
boolean rba_IoExtCy327_G3disable_b;

boolean  rba_IoExtCy327_spiDiagSeqDelayFlag_b     = FALSE; /* used to send the diag sequence 4ms after receive data
                                                                is validated */

#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
static boolean rba_IoExtCy327_enableBoosterReset_b;    /* Stores the booster ON/OFF state  */
static boolean rba_IoExtCy327_stBoosterOld_b;        /* Store the booster old value   */
#endif

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
static uint8  rba_IoExtCy327_stEvttstplsState_u8     = 0;  /* Evt Test pulse status            */
static uint8  rba_IoExtCy327_ctEvtNumTstpls_u8       = 0;  /* counter for number of test pulses    */

#endif

static uint8  rba_IoExtCy327_stG1tstpls_u8              = 0;  /* Test pulse status for Sensor Supplies            */
static uint8  rba_IoExtCy327_stG2tstpls_u8              = 0;  /* Test pulse status for Sensor Supplies            */
static uint8  rba_IoExtCy327_stG3tstpls_u8              = 0;  /* Test pulse status for Sensor Supplies            */
uint8 rba_IoExtCy327_cntrG1TstplsRecover_u8    = 0;  /* counter for Recover time                         */
uint8 rba_IoExtCy327_cntrG2TstplsRecover_u8    = 0;  /* counter for Recover time                         */
uint8 rba_IoExtCy327_cntrG3TstplsRecover_u8    = 0;  /* counter for Recover time                         */

uint8  rba_IoExtCy327_ctSpiDiagSeq_u8            = 0;  /* counter to genarate delay for diag sequence */


#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_VAR_16BIT
#include RBA_IOEXTCY327_MEMMAP_H

#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
static uint16 rba_IoExtCy327_ctEvtTstplsTime_u16     = 0;  /* counter for elapsed test pulse time  */
#endif

#define  RBA_IOEXTCY327_STOP_SEC_VAR_16BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
/**
 ***************************************************************************************************
 * rba_IoExtCy327_Diag_SSp
 *
 * Diagnosis for the sensor supply
 *
 *
 * \param           -
 * \return          -
 * \retval
 * \retval
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_Diag_Sequence(void)
{

    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    uint8    stFaultCOM_u8      = RBA_IOEXTCY327_FAULT_00;
    Std_ReturnType    valReturn_uo        = E_OK;
    uint16   xindex_u16;
    uint32*  xSensorSupply_pu32 = &rba_IoExtCy327_VarChipInfo_s.diagSensorSupply_u32;
    uint32   xSensorSupply_u32 =0;
    Spi_DataType*  xData_puo         = Dev_cps->DIAGet_s.Ch_cps->Rx_puo;

    uint8    stDiaGxReg_u8      = (uint8)xData_puo[RBA_IOEXTCY327_DG_IDX_RD_DIA_Gx_REG];
    uint8    stDiaGxSCG_u8      = (uint8)xData_puo[RBA_IOEXTCY327_DG_IDX_RD_DIA_Gx_SCG];
#if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)
    boolean stBoosterEnabled_b = FALSE;		/* Status of booster enable */
    boolean stBoosterActive_b = FALSE;			/* Status of booster ON */
	uint16  xValue_u16;
#endif

    Spi_SequenceType SeqId_uo;

    /* G4S_SCG functionality is not implemented in Cy327A step so G4S_SCG bit of RD_DIA_Gx_SCG is always 0.*
     * Though +5V avilable or not at G4S pin so error is masked.                                           *
     * same is the case with Over temperature detection incse of Cy327 A-STEP so OT err is masked          */
    if(rba_IoExtCy327_ChipStep_u8 == RBA_IOEXTCY327_STEP_A)
    {
        stDiaGxSCG_u8 |= (RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK | RBA_IOEXTCY327_DIAGXSCG_OT_MSK);
    }

    SeqId_uo = Dev_cps->DIAGet_s.Id_cu8;


    /*--------------------------------------------------------------------------------------------*/
    /* first check if diagnostic sequenze received                                                */
    /*--------------------------------------------------------------------------------------------*/

    if (rba_IoExtCy327_ctSpiDiagSeq_u8 == RBA_IOEXTCY327_VAL_ZERO_8)
    {
        if(Spi_GetSequenceResult(SeqId_uo) == SPI_SEQ_OK)
        {

            /******************************************************************************************/
            /* evaluate the control bytes of the received data                                        */
            /******************************************************************************************/
            stFaultCOM_u8       = RBA_IOEXTCY327_FAULT_00;


            for (xindex_u16 = 0 ; xindex_u16 < RBA_IOEXTCY327_DIAGET_LEN ; xindex_u16++ )
            {
                if ( (xData_puo[xindex_u16] & RBA_IOEXTCY327_CHECK_BYTE_MASK) != RBA_IOEXTCY327_CHECK_BYTE_VALUE )
                {
                    stFaultCOM_u8        = RBA_IOEXTCY327_FAULT_100;                 /* set COM error    */
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_COM;

                }
            }

            if (stFaultCOM_u8 == RBA_IOEXTCY327_FAULT_00)                            /* check COM error  */
            {

                /**************************************************************************************/
                /* evaluate the Sensor supply 1                                                       */
                /**************************************************************************************/

                if(((rba_IoExtCy327_stG1tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ_CLR) &&
                   ((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G1SCG_MSK ) == RBA_IOEXTCY327_DIAGSS_ERR ))
                     || (rba_IoExtCy327_stG1tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ))
                {
                    xSensorSupply_u32 |= (RBA_IOEXTCY327_DIAGSS_SS1_SCG | RBA_IOEXTCY327_DIAGSS_SS1_UV);

                }
                if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD1OV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS1_OV;

                }
                else if( (stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD1UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {

                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS1_UV;
                }
                else
                {
                /* do nothing - to remove MISRA WARNING (No concluding 'else' exists in this 'if'-'else'-'if'
                 *                                                statement)*/
                }


                /**************************************************************************************/
                /* evaluate the Sensor supply 2                                                       */
                /**************************************************************************************/
                if(((rba_IoExtCy327_stG2tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ_CLR)
                   && ((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G2SCG_MSK ) == RBA_IOEXTCY327_DIAGSS_ERR ))
                          ||(rba_IoExtCy327_stG2tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ))
                {
                    xSensorSupply_u32 |= (RBA_IOEXTCY327_DIAGSS_SS2_SCG | RBA_IOEXTCY327_DIAGSS_SS2_UV);
                }
                if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD2OV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS2_OV;
                }
                else if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD2UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS2_UV;
                }
                else
                {
                /* do nothing - to remove MISRA WARNING (No concluding 'else' exists in this 'if'-'else'-'if'
                 *            statement)*/
                }


                /**************************************************************************************/
                /* evaluate the Sensor supply 3                                                       */
                /**************************************************************************************/
                if(((rba_IoExtCy327_stG3tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ_CLR) &&
                   ((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G3SCG_MSK ) == RBA_IOEXTCY327_DIAGSS_ERR ))
                ||(rba_IoExtCy327_stG3tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ))
                {
                    xSensorSupply_u32 |= (RBA_IOEXTCY327_DIAGSS_SS3_SCG | RBA_IOEXTCY327_DIAGSS_SS3_UV);
                }
                if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD3OV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS3_OV;
                }
                else if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD3UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS3_UV;
                }
                else
                {
                /* do nothing - to remove MISRA WARNING (No concluding 'else' exists in this 'if'-'else'-'if'
                 *          statement)*/
                }


                /**************************************************************************************/
                /* evaluate the Sensor supply 4                                                       */
                /* Since G4S error bits are not latched, there is no check if testpulse run/req       */
                /* there is no clearing of error bits after read                                      */
                /**************************************************************************************/

                if((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK ) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= (RBA_IOEXTCY327_DIAGSS_SS4_SCG | RBA_IOEXTCY327_DIAGSS_SS4_UV);
                }
                if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4OV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS4_OV;
                }
                else if((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_SS4_UV;
                }
                else
                {
                /* do nothing - to remove MISRA WARNING (No concluding 'else' exists in this 'if'-'else'-'if'
                 *            statement)*/
                }


                /**************************************************************************************/
                /* evaluate the Over Temperature condition                                            */
                /**************************************************************************************/
                if((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_OT_MSK ) == RBA_IOEXTCY327_DIAGSS_ERR )
                {
                    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_OT;
                }

                /**************************************************************************************/
                /* Enabling the Sensor Supply1 :Test Pulse to Validate and Enable/Disable Sensor Supply*/
                /**************************************************************************************/

                if(((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G1SCG_MSK) == RBA_IOEXTCY327_DIAGSS_ERR)
                     && (rba_IoExtCy327_stG1tstpls_u8 != RBA_IOEXTCY327_GxTSTPLS_REQ))
                {
                     rba_IoExtCy327_stG1tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ;
                     /** disable sensor supply1 **/
                     rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G1_MSK,
                                                                                RBA_IOEXTCY327_INIT_G1_MSK );
                }

            SchM_Enter_rba_IoExtCy327_GlobalVariables();
            if((rba_IoExtCy327_stG1tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ) && (rba_IoExtCy327_G1disable_b == FALSE))
                {
                     if(rba_IoExtCy327_cntrG1TstplsRecover_u8 >= RBA_IOEXTCY327_TSTPLS_RECOVER_TIME)
                     {
                    /*enable Gx after 20ms Gap from previous enabling, safer time gap for ASIC and should
                     *                                  not be reduced*/
                         rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G1_MSK,
                                                                                         RBA_IOEXTCY327_INIT_GX_ENA );
                          rba_IoExtCy327_cntrG1TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;
                          rba_IoExtCy327_stG1tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
                     }
                     else
                     {
                         rba_IoExtCy327_cntrG1TstplsRecover_u8++;
                     }
                }
            else
            {
                rba_IoExtCy327_stG1tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
            }

            SchM_Exit_rba_IoExtCy327_GlobalVariables();

            /*************************************************************************************  */
            /* Enabling the Sensor Supply2 :Test Pulse to Validate and Enable/Disable Sensor Supply */
            /*************************************************************************************  */

                if(((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G2SCG_MSK) == RBA_IOEXTCY327_DIAGSS_ERR)
                     && (rba_IoExtCy327_stG2tstpls_u8 != RBA_IOEXTCY327_GxTSTPLS_REQ))
                {

                     rba_IoExtCy327_stG2tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ;
                     rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G2_MSK,
                                                                                    RBA_IOEXTCY327_INIT_G2_MSK );
                }

            SchM_Enter_rba_IoExtCy327_GlobalVariables();
            if((rba_IoExtCy327_stG2tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ) && (rba_IoExtCy327_G2disable_b == FALSE))
                {
                     if(rba_IoExtCy327_cntrG2TstplsRecover_u8 >= RBA_IOEXTCY327_TSTPLS_RECOVER_TIME)
                     {
                    /*enable Gx after 20ms Gap from previous enabling, safer time gap for ASIC and should
                     *                    not be reduced*/
                         rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G2_MSK,
                                                                                    RBA_IOEXTCY327_INIT_GX_ENA );
                          rba_IoExtCy327_cntrG2TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;
                          rba_IoExtCy327_stG2tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
                     }
                     else
                     {
                         rba_IoExtCy327_cntrG2TstplsRecover_u8++;
                     }
                }
            else
            {
                rba_IoExtCy327_stG2tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
            }

            SchM_Exit_rba_IoExtCy327_GlobalVariables();
                /**************************************************************************************/
                /* Enabling the Sensor Supply3 :Test Pulse to Validate and Enable/Disable Sensor Supply*/
                /**************************************************************************************/

                if(((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G3SCG_MSK) == RBA_IOEXTCY327_DIAGSS_ERR)
                     && (rba_IoExtCy327_stG3tstpls_u8 != RBA_IOEXTCY327_GxTSTPLS_REQ))
                {

                    rba_IoExtCy327_stG3tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ;
                    rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G3_MSK,
                                                                            RBA_IOEXTCY327_INIT_G3_MSK );
                }

            SchM_Enter_rba_IoExtCy327_GlobalVariables();
            if((rba_IoExtCy327_stG3tstpls_u8 == RBA_IOEXTCY327_GxTSTPLS_REQ) && (rba_IoExtCy327_G3disable_b == FALSE))
                {
                     if(rba_IoExtCy327_cntrG3TstplsRecover_u8 >= RBA_IOEXTCY327_TSTPLS_RECOVER_TIME)
                     {
                    /*enable Gx after 20ms Gap from previous enabling, safer time gap for ASIC and
                     *                             should not be reduced*/
                         rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_G3_MSK,
                                                                                  RBA_IOEXTCY327_INIT_GX_ENA );
                          rba_IoExtCy327_cntrG3TstplsRecover_u8 = RBA_IOEXTCY327_TSTPLS_RECOVER_TIMERST;
                          rba_IoExtCy327_stG3tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
                     }
                     else
                     {
                         rba_IoExtCy327_cntrG3TstplsRecover_u8++;
                     }
                }
            else
            {
                rba_IoExtCy327_stG3tstpls_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
            }

            SchM_Exit_rba_IoExtCy327_GlobalVariables();
         /*check if EVT is present*/
    #if (RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE ==  STD_ON)

                /**********************************************************************************************
                 * Check for Overvoltage condition of EVT and if present, turn off the External Voltage Supply.
                 * Once the Overvoltage condition heals, and is reported via diagnosis, turn on the supply
                 * again by turning the port pin associated with the ENABLE of the External voltage Supply*
                 **********************************************************************************************/

                /* If EVT reported an OV, then check for DIO pin configured, and switch off the EVT Supply. */
                if(((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4OV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR ) && \
                    (rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST))
                {
                    if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16, rba_IoExtCy327_xEvtPinStIdle_e) ==
                                                                                                      E_NOT_OK)
                    {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                     (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                         RBA_IOEXTCY327_INSTANCE_ID,
                                         RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                         RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif
                    }
                }

                /* OV on EVT was cleared, but no SCG, and the DIO pin is configured. Switch on the EVT Supply */
                /* In case the testpulses of SCG have already exhausted, then an OV occurence and healing on
                 * the EVT pin will not turn on the EVT control.                                              */
                else
                {
                    if(((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4OV_MSK) != RBA_IOEXTCY327_DIAGSS_ERR )   \
                      && ((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK ) != RBA_IOEXTCY327_DIAGSS_ERR ) \
                      && ((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) != RBA_IOEXTCY327_DIAGSS_ERR)  \
                      && (rba_IoExtCy327_ctEvtNumTstpls_u8 < rba_IoExtCy327_EvtPortCtrlNumTstpls_u8 )         \
                      && (rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST))
                    {
                        if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16, rba_IoExtCy327_xEvtPinStActive_e) ==
                                                                                                          E_NOT_OK)
                        {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                         (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                             RBA_IOEXTCY327_INSTANCE_ID,
                                             RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                             RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif
                        }
                    }
		    }		
			/* Check the status(ON,EN) of the booster */			
			 xValue_u16 = rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_RP_IDX_RD_VREG];
			
            /* Check for communication failure. If not, provide status of the bit */
            if((xValue_u16 & RBA_IOEXTCY327_CHECK_BYTE_MASK) == RBA_IOEXTCY327_CHECK_BYTE_VALUE)
            {
                 /* Get the status of the BO_ON bit */
				if((uint8)(xValue_u16 & RBA_IOEXTCY327_VREG_BOON_MSK) == RBA_IOEXTCY327_VREG_BOON_MSK)
                {
                   
                   stBoosterActive_b = TRUE;
                }
				
				 /* Get the status of the BO_EN bit */
               if((uint8)(xValue_u16 & RBA_IOEXTCY327_VREG_BOEN_MSK) == RBA_IOEXTCY327_VREG_BOEN_MSK)
               {
                   
                     stBoosterEnabled_b = TRUE;
               }			 
                
				/* if error is present at start, don't trigger Test impulse after boosting */
			   if((rba_IoExtCy327_enableBoosterReset_b == FALSE) && ((rba_IoExtCy327_stBoosterOld_b == FALSE) &&
			             (stBoosterEnabled_b == TRUE)))			
			    { 	      
				   /* Check for the SCG/UV errors */
					if((((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK) != RBA_IOEXTCY327_DIAGSS_ERR) && \
                         ((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) != RBA_IOEXTCY327_DIAGSS_ERR)))
				    {
					    /* If errors are not there then test impulse should be triggered after Booster switch off */
						rba_IoExtCy327_enableBoosterReset_b = TRUE;
				    }
			    }
			    else if((rba_IoExtCy327_enableBoosterReset_b == TRUE) && ((rba_IoExtCy327_stBoosterOld_b == TRUE) &&
			            (stBoosterActive_b == FALSE)))
			    {
				         /* set counter to EndTime to trigger TestImpuls as booster is switched OFF */
				    rba_IoExtCy327_enableBoosterReset_b = FALSE;
				    rba_IoExtCy327_ctEvtTstplsTime_u16 = rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16;
			    }

			    else
			    {
                   /*removal of misra:*/
                   /*  No concluding 'else' exists in this 'if'-'else'-'if' statement.  MISRA-C:2004 Rule 14.10*/
			    }

			    /* use BoosterEnabled for checking of errors, and falling edge of BoosterActive to trigger testimpuls */
			    rba_IoExtCy327_stBoosterOld_b = rba_IoExtCy327_enableBoosterReset_b ?
			                                             stBoosterActive_b : stBoosterEnabled_b;
			   
            }


                /**************************************************************************************/
                /* In case of SCG, Test Pulse to Validate and Enable/Disable External voltage tracker */
                /**************************************************************************************/
                /* Error reaction:Switch a Port line output to disable the EVT  */
                switch(rba_IoExtCy327_stEvttstplsState_u8)
                {
                    case RBA_IOEXTCY327_GxTSTPLS_REQ_CLR:
                    {
                        /*Check if SCG or UV error present */
                        if((((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK) == RBA_IOEXTCY327_DIAGSS_ERR) || \
                         ((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR)))
                         {
                            /*Check if EVT present in config dataset, McuDio id will be generated only if EVT is
                             * present then only place a call to rbaMcuDio_Set                                  */
                             if(rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST)
                             {
                                 /* Disable Ext Voltage tracker */
                               if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16, rba_IoExtCy327_xEvtPinStIdle_e) ==
                                                                                                     E_NOT_OK)
                                 {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                        RBA_IOEXTCY327_INSTANCE_ID,
                                        RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                        RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif

                                 }
                             }
                             /* Request test pulse */
                             rba_IoExtCy327_stEvttstplsState_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ;
                          /*After error detected, recover start in same raster so Cy327_ctEvt1TstplsTime_u16
                           *             assigned 1*/
                             rba_IoExtCy327_ctEvtTstplsTime_u16 = RBA_IOEXTCY327_EVT_INIT_TSTPLSTIME;
                         }

                     }
                     break;
                    case RBA_IOEXTCY327_GxTSTPLS_REQ:
                     {
                         if(rba_IoExtCy327_ctEvtNumTstpls_u8 < rba_IoExtCy327_EvtPortCtrlNumTstpls_u8)
                         {
                             if(rba_IoExtCy327_ctEvtTstplsTime_u16 >= rba_IoExtCy327_EvtTstPlsOnTimeEnd_u16)
                             {
                                 /* Check whether error still persists */
                            if(((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK) == RBA_IOEXTCY327_DIAGSS_ERR) || \
                                ((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) == RBA_IOEXTCY327_DIAGSS_ERR))
                                {
                                   /*Check if EVT present in config dataset, McuDio id will be generated only
                                    * if EVT is present then only place a call to rbaMcuDio_Set         */
                                     if(rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST)
                                     {
                                         if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16,
                                                 rba_IoExtCy327_xEvtPinStIdle_e) == E_NOT_OK)
                                         {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                                RBA_IOEXTCY327_INSTANCE_ID,
                                                RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                                RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif

                                         }
                                     }
                                 }
                                 else
                                 {
                                     rba_IoExtCy327_stEvttstplsState_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
                                 }
                                 /* Reset test pulse time elapsed counter */
                                 rba_IoExtCy327_ctEvtTstplsTime_u16 = RBA_IOEXTCY327_EVT_RESET_TSTPLSTIME;
                                 /* Increment Number of test pulse completed counter */
                                 rba_IoExtCy327_ctEvtNumTstpls_u8++;

                             }
                             else if(rba_IoExtCy327_ctEvtTstplsTime_u16 >= rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16)
                             {
                              /*Check if EVT present in config dataset, McuDio id will be generated only if EVT is *
                               *present then only place a call to rbaMcuDio_Set                                    */
                                 if(rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST)
                                 {
                                     /* Enable port output to check if the shut-off reason is still persists */
                                     if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16,
                                             rba_IoExtCy327_xEvtPinStActive_e) == E_NOT_OK)
                                     {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                                    RBA_IOEXTCY327_INSTANCE_ID,
                                                    RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                                    RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif

                                     }
                                 }

                                 if(rba_IoExtCy327_ctEvtTstplsTime_u16 != rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16)
                                 {
                                     rba_IoExtCy327_ctEvtTstplsTime_u16++;
                                     /* Check whether error is healed */
                                     if(((stDiaGxSCG_u8 & RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK) ==
                                          RBA_IOEXTCY327_DIAGXSCG_G4SCG_MSK) &&
                                         ((stDiaGxReg_u8 & RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK) ==
                                           RBA_IOEXTCY327_DIAGXREG_SVD4UV_MSK))
                                     {
                                         rba_IoExtCy327_stEvttstplsState_u8 = RBA_IOEXTCY327_GxTSTPLS_REQ_CLR;
                                         /* Reset test pulse time elapsed counter */
                                         rba_IoExtCy327_ctEvtTstplsTime_u16 = RBA_IOEXTCY327_EVT_RESET_TSTPLSTIME;
                                         /* Increment Number of test pulse completed counter */
                                         rba_IoExtCy327_ctEvtNumTstpls_u8++;
                                     }
                                 }
                                 else
                                 {
                                     rba_IoExtCy327_ctEvtTstplsTime_u16++;
                                 }
                             }
                             /* Test pulse recover time */
                             else
                             {
                               /*Check if EVT present in config dataset, McuDio id will be generated only if EVT is *
                                * present then only place a call to rbaMcuDio_Set                                   */
                                 if(rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST)
                                 {
                                     if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16,
                                             rba_IoExtCy327_xEvtPinStIdle_e) == E_NOT_OK)
                                     {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                                    RBA_IOEXTCY327_INSTANCE_ID,
                                                    RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                                    RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif

                                     }
                                 }
                                 rba_IoExtCy327_ctEvtTstplsTime_u16++;
                             }
                         }
                         else
                         {
                             /*Check if EVT present in config dataset, McuDio id will be generated only if EVT is *
                              *present then only place a call to rbaMcuDio_Set                                    */
                             if(rba_IoExtCy327_xMcuDio_u16 != RBA_IOEXTCY327_EVT_NOTEXIST)
                             {
                                 if( rba_IoMcuDio_Set(rba_IoExtCy327_xMcuDio_u16,
                                         rba_IoExtCy327_xEvtPinStIdle_e) == E_NOT_OK)
                                 {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                                RBA_IOEXTCY327_INSTANCE_ID,
                                                RBA_IOEXTCY327_SERVICE_ID_MCUDIO_SET,
                                                RBA_IOEXTCY327_E_MCUSET_NOK);
    #endif

                                 }
                             }
                         }
                     }
                     break;
                     default:
                     break;
                 }

#endif

        }

    }
    else
    {
        /*Comm error*/
        xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_COM;
    }

    xSensorSupply_u32 |=   (RBA_IOEXTCY327_DIAGSS_G1_NEW |
                            RBA_IOEXTCY327_DIAGSS_G2_NEW |
                            RBA_IOEXTCY327_DIAGSS_G3_NEW |
                            RBA_IOEXTCY327_DIAGSS_G4_NEW
                            );

    xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_Gx_TESTED;


        /*Core lock for updation of global variable*/
         SchM_Enter_rba_IoExtCy327_GlobalVariables();

         if(rba_IoExtCy327_G1disable_b == TRUE )
         {
             /* G1 disabled Clear Tested Flag info for G1 */
             xSensorSupply_u32  &= ~ (   RBA_IOEXTCY327_DIAGSS_G1_TESTED );
         }

         if(rba_IoExtCy327_G2disable_b == TRUE )
         {
             /* G2 disabled Clear Tested Flag info for G2 */
             xSensorSupply_u32  &= ~ (   RBA_IOEXTCY327_DIAGSS_G2_TESTED );
         }

         if(rba_IoExtCy327_G3disable_b == TRUE )
         {
             /* G3 disabled Clear Tested Flag info for G3 */
             xSensorSupply_u32  &= ~  (  RBA_IOEXTCY327_DIAGSS_G3_TESTED );
         }

         SchM_Exit_rba_IoExtCy327_GlobalVariables();
    }


    /*Core lock for updation of global variable*/
     SchM_Enter_rba_IoExtCy327_GlobalVariables();
     *xSensorSupply_pu32 |= xSensorSupply_u32;
     SchM_Exit_rba_IoExtCy327_GlobalVariables();

    return(valReturn_uo);

}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * void rba_IoExtCy327_Proc_2ms(void).
 *
 * This process is responsible for sending the diag sequence 4ms after previous seq data is validated
 * When EVT or sensor supplies are re-enabled to confirm the error,we should allow the voltage to
 * stabilize before sending the spi sequence,If diag sequence is sent immediately after re-enabling EVT,
 * UV will be detected to avoid this diag sequence is always sent 4ms after the  previous seq data is
 * validated
 *
 * \param           void
 * \return          void
  ***************************************************************************************************
 */


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

void rba_IoExtCy327_Proc_2ms(void)
{
    Spi_SequenceType SeqId_uo;
    uint32*  xSensorSupply_pu32 = &rba_IoExtCy327_VarChipInfo_s.diagSensorSupply_u32;
    uint32   xSensorSupply_u32 =0;
    const rba_IoExtCy327_Device_ct  * Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;

    SeqId_uo = Dev_cps->DIAGet_s.Id_cu8;

    if(rba_IoExtCy327_spiDiagSeqDelayFlag_b != FALSE)
    {
        rba_IoExtCy327_ctSpiDiagSeq_u8--;
        if(rba_IoExtCy327_ctSpiDiagSeq_u8 == 0)
        {
            rba_IoExtCy327_spiDiagSeqDelayFlag_b = FALSE;
            /*--------------------------------------------------------------------------------------------*/
            /* send the next Diagnosis sequence                                                           */
            /*--------------------------------------------------------------------------------------------*/

            if (Spi_RbTransmit(SeqId_uo) != E_OK)                    /* send diagnosis sequence     */
            {
                 xSensorSupply_u32 |= RBA_IOEXTCY327_DIAGSS_COM;
            }
            else
            {

            }

            SchM_Enter_rba_IoExtCy327_GlobalVariables();

            *xSensorSupply_pu32 |= xSensorSupply_u32;

            SchM_Exit_rba_IoExtCy327_GlobalVariables();
        }
    }
}


#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/
//! @}
