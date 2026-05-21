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
//--------------------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------------------
// Includes
//--------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"

#if ( RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON )
#include "rba_IoExtCy327_Prv.h"
#include "rba_IoExtCy327_Cfg_SchM.h"
#if ( RBA_IOEXTCY327_CFG_MEM_API == STD_ON )
#include "rba_IoExtCy327_Mem.h"

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

rba_IoExtCy327_GlobalMemAdr_tst      rba_IoExtCy327_GlobalMemAdr_st;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
/*
*-----------------------------------------------------------------------------------------------
* Function will writes a writes a 15 byte buffer of 8 bit data into CUI customer register.
*
* rba_reentrant  YES
* rba_sync       YES
* Parameter in memSetData_pau8 :Pointer to the source buffer that needs to be copied into Stabi-RAM.
* return value:
* E_OK: Data written successfully into CUI customer register
* E_NOT_OK: Data was not written successfully into CUI customer register
*
*      Data transmission in SEQ1:
*
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      | UNLOCK | ADR1 | DAT1 | ADR2 | DAT2 | ADR3 | DAT3 | ADR4 | DAT4 | ADR5 | DAT5 | LOCK |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      |   0    |  1   |  2   |  3   |   4  |  5   |  6   |  7   |  8   |  9   |  10  |  11  |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*
*      Data transmission in SEQ2:
*
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      | UNLOCK | ADR6 | DAT6 | ADR7 | DAT7 | ADR8 | DAT8 | ADR9 | DAT9 | ADR10| DAT10| LOCK |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      |   0    |  1   |  2   |  3   |   4  |  5   |  6   |  7   |  8   |  9   |  10  |  11  |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*
*      Data transmission in SEQ3:
*
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      | UNLOCK | ADR11| DAT11| ADR12| DAT12| ADR13| DAT13| ADR14| DAT14| ADR15| DAT15| LOCK |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*      |   0    |  1   |  2   |  3   |   4  |  5   |  6   |  7   |  8   |  9   |  10  |  11  |
*      +--------+------+------+------+------+------+------+- ----+------+------+------+------*
*
* Logic used in SPI sequence transmission let us consider by taking first sequence for our reference
* Unlock and Lock are the defines these transmission handled internally so only need setup logic for tx byte from 1-10
* Nothing but the address(0x01-0x0E) followed by data as shown in the above seq1-seq2 diagram
* First copy all the data to be tx into a local array so that once we can tx from local array tx with core
* If local array is not used then doing caliculation and updating into tx buffer will kill lot of run time
*-------------------------------------------------------------------------------------------------
*/
Std_ReturnType rba_IoExtCy327_MemWr(const uint8 *memSetData_pau8 )
{

    Spi_DataType  xNvramWriteSeq_auo[RBA_IOEXTCY327_MEMWR_SEQLEN];
    Spi_SequenceType            SeqId_u8;
    Std_ReturnType  valReturn     = E_OK;
    uint8               nrAddLocation_u8;
    uint8                xWrErrOcc_u8 =0;

    const rba_IoExtCy327_Device_ct  * Dev_cps           = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType * xTxData1_puo =Dev_cps->NVRwr1_s.Ch_cps->Tx_puo;
    Spi_DataType * xTxData2_puo =Dev_cps->NVRwr2_s.Ch_cps->Tx_puo;
    Spi_DataType * xTxData3_puo =Dev_cps->NVRwr3_s.Ch_cps->Tx_puo;

    // Request is pending, no new request will be taken.
    if (rba_IoExtCy327_NVRWr_Pending_b != TRUE)
    {
        //Check first device initialization is done or not
        if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
        {
            //Check the parameter passing is NULL pointer or not
            if (NULL_PTR != memSetData_pau8)
            {
    /*
    *-----------------------------------------------------------------------------------------------
    *Logic used in copying data to local buffer
    *Make array of length 30bytes for 3 set of seq(1-3) each with 12bytes but lock and unlock are handled internally
    *In 30 bytes of transmission it will consists of address followed by data in sequence
    *To write into data0 it as to be addressed with add0 so
    *when nrAddLocation_u8 is 0 it is tx to array with command of that register logical or(|) with nrAddLocation_u8=0
    *So address 0 is selected, Now we need to write data to location 1 so nrAddLocation_u8 is added with 1 to
    *select the next byte nothing but data0, in the same way it will continue for next 14bytes
    *-------------------------------------------------------------------------------------------------
    */
                /*********local copy of data and address to update to tx buffer***************************/
                for (nrAddLocation_u8 = 0 ; nrAddLocation_u8 < RBA_IOEXTCY327_MAX_MEM_AVAL ; nrAddLocation_u8++ )
                {
                    xNvramWriteSeq_auo[2*nrAddLocation_u8]=
                                      (Spi_DataType)(RBA_IOEXTCY327_WR_CUI_ADR |((nrAddLocation_u8) & 0xFFu));
                    xNvramWriteSeq_auo[(2*nrAddLocation_u8)+RBA_IOEXTCY327_MEMWR_OFFSET] =
                                  (Spi_DataType)((RBA_IOEXTCY327_WR_CUI)|((memSetData_pau8[nrAddLocation_u8]&0xFFu)));

                }

                /****Updating all address and data from local array to tx buffer under core lock****/

                SchM_Enter_rba_IoExtCy327_GlobalVariables();      /* lock for global variable writing */

                for (nrAddLocation_u8 = 0 ; nrAddLocation_u8 <10 ; nrAddLocation_u8++ )
                {
                    xTxData1_puo[nrAddLocation_u8+1]=xNvramWriteSeq_auo[nrAddLocation_u8];
                    xTxData2_puo[nrAddLocation_u8+1]=
                                        xNvramWriteSeq_auo[nrAddLocation_u8+RBA_IOEXTCY327_MEMWR_SEQ2_OFFSET];
                    xTxData3_puo[nrAddLocation_u8+1]=
                                        xNvramWriteSeq_auo[nrAddLocation_u8+RBA_IOEXTCY327_MEMWR_SEQ3_OFFSET];

                }
                SchM_Exit_rba_IoExtCy327_GlobalVariables();       /* release Lock after writing      */

                //Check for core is running in ini or drive
                if(rba_IoExtCy327_stSpiInterruptMode_b != FALSE)
                {

                    // After all the 3 sequences transmitted successfully set the flag for next cycle
                    // MISRA RULE 37 VIOLATION: bitwise operation on unsigned data
                    rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 |=(uint8) RBA_IOEXTCY327_REQ_NVR_WRSEQ;//activate sending Tx

                    rba_IoExtCy327_NVRWr_Pending_b = TRUE;

                }
                else
                {
                    // For sequence 1: with address from 0x00 to 0x04
                    SeqId_u8 = Dev_cps->NVRwr1_s.Id_cu8;
                    if (Spi_RbTransmit(SeqId_u8) == E_OK)
                    {
                        while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                        {

                        }
                    }
                    else
                    {
                        //Set that we had error during SPI transmission during sequence 1
                        xWrErrOcc_u8++;
                    }

                    // For sequence 2: with address from 0x05 to 0x09
                    if(xWrErrOcc_u8==RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
                    {
                        SeqId_u8 = Dev_cps->NVRwr2_s.Id_cu8;
                        if (Spi_RbTransmit(SeqId_u8) == E_OK)
                        {
                             while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                             {

                             }
                        }
                        else
                        {
                            //Set that we had error during SPI transmission during sequence 3
                            xWrErrOcc_u8 ++;
                        }
                    }

                   // For sequence 3: with address from 0x0A to 0x0E
                   if(xWrErrOcc_u8==RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
                   {
                       SeqId_u8 = Dev_cps->NVRwr3_s.Id_cu8;
                       if (Spi_RbTransmit(SeqId_u8) == E_OK)
                       {
                            while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                            {

                            }
                       }
                       else
                       {
                           //Set that we had error during SPI transmission during sequence 3
                           xWrErrOcc_u8 ++;
                       }
                   }

                   // Update all the 3 sequences result to system control buffer
                   rba_IoExtCy327_GlobalMemAdr_st.xWrErrOcc_u8    = xWrErrOcc_u8;

                   // To check all the 3 sequences transmitted successfully or not
                   if (xWrErrOcc_u8 != RBA_IOEXTCY327_MEMWR_STATUS_PASSED)
                   {
                       //Communication error, SPI transmission was not successful
    #if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_MEMWR_API,
                             RBA_IOEXTCY327_E_SEQ_SPI );
    #endif
                       valReturn = E_NOT_OK;
                   }
                }
            }
            else
            {
    //Det error for parameter passing is NULL pointer
    #if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                            RBA_IOEXTCY327_INSTANCE_ID,
                            RBA_IOEXTCY327_SERVICE_ID_MEMWR_API,
                            RBA_IOEXTCY327_E_PARAM_NULL );
    #endif
             valReturn = E_NOT_OK;
            }
        }
        else
        {
    //Det error for device initialization is not done
    #if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                            RBA_IOEXTCY327_INSTANCE_ID,
                            RBA_IOEXTCY327_SERVICE_ID_MEMWR_API,
                            RBA_IOEXTCY327_E_SEQ_NO_INIT );
    #endif
             valReturn = E_NOT_OK;
        }
    }
    else
    {
        //Current set of data to be updated is still in pending
        valReturn = E_NOT_OK;
    }
    return (valReturn);
}
/*
*---------------------------------------------------------------------------------------------------------------------
*  Function used to reads 15 byte buffer value of 8 bit data from CUI customer register during ini.
*
*  rba_reentrant  Yes
*  rba_sync       Yes
*
*  param [out]  *memGetData_pu8 Pointer to the variable which receives the 8bit register value.
*  retval          E_OK  if data received successfully from the System control buffer
*  retval          E_NOT_OK if data was not received successfully from the System control buffer
*---------------------------------------------------------------------------------------------------------------------
*/

Std_ReturnType rba_IoExtCy327_MemRd( uint8 *memGetData_pau8 )
{
    uint8           xTemp_u8;
    Std_ReturnType  valReturn = E_OK;

    //Check first device initialization is done or not
    if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
    {
        //Check the parameter passing is NULL pointer or not
        if (NULL_PTR != memGetData_pau8)
        {
            if (RBA_IOEXTCY327_MEMRD_STATUS_PASSED == rba_IoExtCy327_GlobalMemAdr_st.xRdWasSucc_u8 )
                {
                    for (xTemp_u8 = 0; xTemp_u8 < RBA_IOEXTCY327_MAX_MEM_AVAL; xTemp_u8++)
                    {
                        //Core locking is not required as values has been updating only once during initialization
                        memGetData_pau8[xTemp_u8] = rba_IoExtCy327_GlobalMemAdr_st.xMemData_au8[xTemp_u8];
                    }
                }
                else
                {
                    valReturn = E_NOT_OK;
                }
        }
        else
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_MEMRD_API,
                        RBA_IOEXTCY327_E_PARAM_NULL );
#endif
         valReturn = E_NOT_OK;
        }
    }
    else
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_MEMRD_API,
                        RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
         valReturn = E_NOT_OK;
    }
    return (valReturn);
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MEM_API == STD_ON) **/
#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

//! @}


