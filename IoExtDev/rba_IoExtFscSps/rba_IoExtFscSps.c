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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_ACTIVE

/*
 ***********************************************************************************************************************
 * local Function prototypes
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_writeCtrl( const uint16 xDev_u16 );
static Std_ReturnType rba_IoExtFscSps_evalCtrl ( const uint16 xDev_u16 );
static Std_ReturnType rba_IoExtFscSps_readStat ( const uint16 xDev_u16 );
static Std_ReturnType rba_IoExtFscSps_evalStat ( const uint16 xDev_u16 );
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * \brief   rba_IoExtFscSps_Proc - scheduled process to do chip communication
 *
 *          For each device (sequencer) the stages will be updated and a status is read
 *          Method to write the control of several BIT controlled stages
 *          Method to read the status from a sequencer
 *
 * \ingroup grp_Proc_Cycl
 *
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
void rba_IoExtFscSps_Proc(void)
{
    Std_ReturnType             staExec_en   = E_NOT_OK;
    uint16                     xDev_u16;
    /* ------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* force execution of first subroutines by setting the Exec state to E_OK */
        staExec_en = E_OK;

        /* loop over all devices to do the RD and WR actions */
        for( xDev_u16 = 0 ; xDev_u16 <= rba_IoExtFscSps_PbPtr_pcst->maxidxDev_u16 ; xDev_u16++ )
        {
            /* check if the device is valid on this config set */
            if ( NULL_PTR != rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast )
            {
                //--------------------------------------------------------------
                // evaluate the data from status register which was read before
                // evaluation is started in second schedule
                if (( E_OK == staExec_en ) && ( RBA_IOEXTFSCSPS_STATE_RUNNING == rba_IoExtFscSps_State_en))
                {
                    staExec_en = rba_IoExtFscSps_evalStat( xDev_u16 );
                }
                //--------------------------------------------------------------
                // Read status register
                if ( E_OK == staExec_en )
                {
                    staExec_en = rba_IoExtFscSps_readStat( xDev_u16 );
                }
                //--------------------------------------------------------------
                // evaluate the communication to control register which was sent before
                if ( E_OK == staExec_en )
                {
                    staExec_en = rba_IoExtFscSps_evalCtrl( xDev_u16 );
                }
                //--------------------------------------------------------------
                // Write command register
                if ( E_OK == staExec_en )
                {
                    staExec_en = rba_IoExtFscSps_writeCtrl( xDev_u16 );
                }
            }
        }

        if ( E_OK == staExec_en )
        {
            // set state to running scheduling
            rba_IoExtFscSps_State_en = RBA_IOEXTFSCSPS_STATE_RUNNING;
        }
        else
        {
            // set state to running scheduling but cyclic errors
            rba_IoExtFscSps_State_en = RBA_IOEXTFSCSPS_STATE_RUNNING_ERROR;
        }
    }
}
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"


/**
 ***********************************************************************************************************************
 * \brief   rba_IoExtFscSps_writeCtrl - write a control register to a device
 *
 *          The control register is the bitcoded state of the stages -> so max 8stage can be handled by one sequencer
 *          Each bit position of the control register represent a stage
 *          Only stages which are bit controlled will follow the bit value.
 *          1 switch off a stage
 *          0 switch on a stage
 *
 * \param [in]  unit_16        xDev_u16,              - device number ( 0 for the first device)
 *
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_writeCtrl( const uint16 xDev_u16 )
{
    const rba_IoExtFscSps_DevFix_tst * const Dev_pcst   = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[xDev_u16];
          Std_ReturnType                     staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------ */


    /* ------------------------------------------------------------------------------------------ */
    /* write the control bits to the device  (no checks because it is internal function)          */
    /* ------------------------------------------------------------------------------------------ */
    // transfer the current buffer to device Device_cpst ->buffCtrlReg which was initialised and updated before
    staExec_en = rba_IoExtFscSrv_ActvMethod( Dev_pcst->idxMethWRCtrlReg_cen, // method id
                                             Dev_pcst->adrrCtrlReg_cu16,     // device address
                                             NULL_PTR                        // no callback - evaluation is done in next schedule
                                           );
    return(staExec_en);
}
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"

/**
 ***********************************************************************************************************************
 * \brief       rba_IoExtFscSps_evalCtrl
 *
 *              This function is called after finished communication to the device
 *              To get the input parameter a callback wrapper is autogenerated.
 *              Check if the transmission was successful and release the mutex
 *
 * \note        This function is running in the interrupt content of the SPI.
 *              It is call via a auto-generated callback which then call this routine with the correct
 *              device id. So no check to device id is required.
 *
 * \note        A callback is always expected because of the further activation by the user interface
 *              Therefore no check is required to avoid bad calls.
 *
 * \param [in]  unit_16        xDev_u16,              - device number ( 0 for the first device)
 *
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_evalCtrl( const uint16 xDev_u16 )
{
    const rba_IoExtFscSps_DevFix_tst * const Dev_pcst      = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[xDev_u16];
          Std_ReturnType                     staExec_en    = E_NOT_OK;
          uint32                             errorBits_u32;
    /* ------------------------------------------------------------------------------------------ */

    staExec_en = rba_IoExtFscSrv_GetMethodError( Dev_pcst->idxMethWRCtrlReg_cen , &errorBits_u32 );

    // check if the previous transmission was successful
    if( staExec_en == E_OK )
    {
        if ( 0 != errorBits_u32 )
        {
            // SPI errors during transmission
            staExec_en = E_NOT_OK;
        }
    }

    return(staExec_en);
}
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"



/**
 ***********************************************************************************************************************
 * \brief   rba_IoExtFscSps_readStat - read the status register
 *
 *          read the daat from the status register
 *          - Content can be a stage diagnosis value
 *          - Content can be a DAC value of a current measurement
 *
 *          the dat will be evaluated in next schedulle.
 *
 *
 * \param [in]  unit_16        xDev_u16,              - device number ( 0 for the first device)
 *
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_readStat( const uint16 xDev_u16 )
{
    const rba_IoExtFscSps_DevFix_tst * const Dev_pcst   = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[xDev_u16];
          Std_ReturnType                     staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------ */


    /* ------------------------------------------------------------------------------------------ */
    /* read the status bits from the device  (no checks because it is internal function)          */
    /* ------------------------------------------------------------------------------------------ */
    staExec_en = rba_IoExtFscSrv_ActvMethod( Dev_pcst->idxMethRDStatReg_cen, // method id
                                             Dev_pcst->adrrStatReg_cu16,     // src address
                                             NULL_PTR                        // no callback - evaluation is done in next schedule
                                           );

    return( staExec_en );
}
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"

/**
 ***********************************************************************************************************************
 * \brief       rba_IoExtFscSps_evalStat
 *
 *              This function is called after finished communication to the device
 *              To get the input parameter a callback wrapper is autogenerated.
 *              Check if the transmission was successful
 *
 * \param [in]  unit_16        xDev_u16,              - device number ( 0 for the first device)
 *
 ***********************************************************************************************************************
 */
#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_evalStat( const uint16 xDev_u16 )
{
    const rba_IoExtFscSps_DevFix_tst * const Dev_pcst      = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[xDev_u16];
          rba_IoExtFscSps_DevVar_tst * const Dev_pst       = &rba_IoExtFscSps_Dev_ast[xDev_u16];
          Std_ReturnType                     staExec_en    = E_NOT_OK;
          uint32                             errorBits_u32;
          uint16                             xData_u16;
          uint8                              xIdx_u8;
    /* ------------------------------------------------------------------------------------------ */

    /* check if the method is executed well */
    staExec_en = rba_IoExtFscSrv_GetMethodError( Dev_pcst->idxMethRDStatReg_cen, &errorBits_u32 );

    if( E_OK == staExec_en )
    {
        if ( 0 == errorBits_u32 )
        {
            /* -------------------------------------------------------------------------------------- */
            /* received data available                                                                */
            /* -------------------------------------------------------------------------------------- */
            // copy data from method buffer to local buffer
            xData_u16 = Dev_pst->buffStatReg_u16;
            xIdx_u8   = (uint8)( (xData_u16 & RBA_IOEXTFSCSPS_STATUS_IDX_MSK ) >> RBA_IOEXTFSCSPS_STATUS_IDX_POS ) ;

            // check if the buffer is filled - check if check field is not zero
            if ( RBA_IOEXTFSCSPS_STATUS_CHECK_VAL == ( xData_u16 & RBA_IOEXTFSCSPS_STATUS_CHECK_MSK ) )
            {
                /* check if the value is a diagnosis value or current measurement */
                if( RBA_IOEXTFSCSPS_STATUS_TYP_DIAG == ( RBA_IOEXTFSCSPS_STATUS_TYP_MSK & xData_u16 ) )
                {
                    /* -------------------------------------------------------------------------------------- */
                    /*       1 = diag data                                                                    */
                    /*     | |             | CHECKPATTERN  |            PAYLOAD            |                  */
                    /*     +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
                    /*     | 1 |   |   |   | 0 | 1 | 0 | 1 |OFF|FIN|OL |SCC|SCH|OL |SCC|SCH| buffStatReg_u16  */
                    /*     #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
                    /*     |   |<--stage-->|               |   |   |   tested  |   error   |                  */
                    /*     |   |   index   |               |                               |                  */
                    /*                                     |                               |                  */
                    /*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
                    /*     |NEW| 0 | 0 | 0 | 0 | 0 | 0 | 0 |OFF|FIN|OL |SCC|SCH|OL |SCC|SCH| DiagVal_u16      */
                    /*     #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
                    /*                                     |   |   |   tested  |   error  |                    */
                    /* -------------------------------------------------------------------------------------- */
                    /* check if index is valid */
                    if ( Dev_pcst->numStages_u8 > xIdx_u8)
                    {
                        /* or the new diagnosis data to the remaining informations of the stage */
                        SchM_Enter_rba_IoExtFscSps_Diag();
                        Dev_pcst->Stg_cpast[xIdx_u8].DiagVal_u16 |= RBA_IOEXTFSCSPS_STATUS_PAYLOAD_MSK & xData_u16;
                        Dev_pcst->Stg_cpast[xIdx_u8].DiagVal_u16 |= RBA_IOEXTFSCSPS_DIAG_NEW_MSK;

                        /* clear the device error flags by using he inverted bitmask*/
                        Dev_pst->DiagVal_u16 &= RBA_IOEXTFSCSPS_DEV_DIAG_COM_MSK_INV;
                        Dev_pst->DiagVal_u16 &= RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK_INV;
                        SchM_Exit_rba_IoExtFscSps_Diag();

                        if ( 1u == (1u & (xData_u16 >> RBA_IOEXTFSCSPS_DIAG_FIN_POS) ) )  // debug feature
                        {                                                               // debug feature
                            Dev_pcst->Stg_cpast[xIdx_u8].cntTstFin_u16++;               // debug feature
                        }                                                               // debug feature
                    }
                    else
                    {
                        // received stage number out of range -> SPI Error
                        SchM_Enter_rba_IoExtFscSps_Diag();
                        Dev_pst->DiagVal_u16 |= RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK;
                        SchM_Exit_rba_IoExtFscSps_Diag();

                        staExec_en = E_NOT_OK;
                    }
                }
                else
                {
                    /* -------------------------------------------------------------------------------------- */
                    /*       0 = sense data                                                                   */
                    /*     | |             | CHECKPATTERN  |            PAYLOAD            |                  */
                    /*     +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
                    /*     | 0 |   |   |   | 0 | 1 | 0 | 1 |   |   |   |   |   |   |   |   | buffStatReg_u16  */
                    /*     #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
                    /*     |   |<--Sense-->|               |<------------ADC result ------>|                  */
                    /*     |   |   index   |               |                               |                  */
                    /*                                     |                               |                  */
                    /*     +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+                  */
                    /*     |NEW| 0 | 0 | 0 | 0 | 0 | 0 | 0 |   |   |   |   |   |   |   |   | Adc_u16          */
                    /*     #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#                  */
                    /*     |   |                           |<------------ADC result ------>|                  */
                    /*                                                                                        */
                    /* -------------------------------------------------------------------------------------- */
                    if ( Dev_pcst->numAdcs_u8 > xIdx_u8)
                    {
                        /* overwrite the remaining current value by the new value */
                        SchM_Enter_rba_IoExtFscSps_Diag();
                        Dev_pcst->Adc_cpast[xIdx_u8].Adc_u16  = RBA_IOEXTFSCSPS_STATUS_PAYLOAD_MSK & xData_u16;
                        Dev_pcst->Adc_cpast[xIdx_u8].Adc_u16 |= RBA_IOEXTFSCSPS_CURR_NEW_MSK;
                        SchM_Exit_rba_IoExtFscSps_Diag();
                    }
                    else
                    {
                        // received adc number out of range -> SPI error
                        SchM_Enter_rba_IoExtFscSps_Diag();
                        Dev_pst->DiagVal_u16 |= RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK;
                        SchM_Exit_rba_IoExtFscSps_Diag();

                        staExec_en = E_NOT_OK;
                    }
                }
            } // if ( RBA_IOEXTFSCSPS_STATUS_CHECK_VAL == ( xData_u16 & RBA_IOEXTFSCSPS_STATUS_CHECK_MSK ) )
        }
        else
        {
            // SPI errors during transmission -> SPI error
            SchM_Enter_rba_IoExtFscSps_Diag();
            Dev_pst->DiagVal_u16 |= RBA_IOEXTFSCSPS_DEV_DIAG_SPI_MSK;
            SchM_Exit_rba_IoExtFscSps_Diag();

            staExec_en = E_NOT_OK;
        }
    }
    else
    {
        // interface call not possible -> COM error
        SchM_Enter_rba_IoExtFscSps_Diag();
        Dev_pst->DiagVal_u16 |= RBA_IOEXTFSCSPS_DEV_DIAG_COM_MSK;
        SchM_Exit_rba_IoExtFscSps_Diag();
    }

    return( staExec_en );
}
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"

//#ifdef RBA_IOEXTFSCSPS_ACTIVE
#endif
