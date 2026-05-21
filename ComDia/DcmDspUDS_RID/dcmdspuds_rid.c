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
 * $Revision__:$Type______:C$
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

#include "dcmdspuds_rid.h"
#include "DcmDspUds_Rc_Inf.h"  /* header of FC-B (includes ComStack_Types.h) */
#include "DcmDspUds_msg.h"     /* messages, HINT: include AFTER common.h in case of undeclared data types */

#if (DCM_DSP_UDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)


static uint32 Msg_func_u32;
static uint32 Msg_tiTotal_u32;
static uint32 Msg_tiStart_u32;
static uint32 Msg_tiStop_u32;

/**
 ******************************************************************************************************************
 * Dcmdspuds_rc_MeasureTime :
 *  Read timer from MCU
 *
 * \param           None
 * \retval          None
 * \seealso
 ******************************************************************************************************************
 */

FUNC(Std_ReturnType, DCM_APPL_CODE) Dcmdspuds_Rid_MeasureTime(void)
{
   VAR(uint32, AUTOMATIC) tiStart_u32;
   VAR(uint32, AUTOMATIC) tiend_u32;
   Std_ReturnType retVal_u8;


   retVal_u8 = E_OK;
	/* Dummy check to see if the input is received properly */
   if(Msg_func_u32 == DUMMY_ADDRESS)
   {
       tiStart_u32 = Mcu_Rb_GetTIM0;
       rba_BswSrv_PrvGetLockCommon();
       rba_BswSrv_PrvReleaseLockCommon();
       tiend_u32 = Mcu_Rb_GetTIM0;
	   /* Measure total time for locking and unlocking */
       Msg_tiTotal_u32 = (tiend_u32 - tiStart_u32 );
   }
   else
   {
       retVal_u8 = E_NOT_OK;
   }

   return retVal_u8;
}

/**
 ******************************************************************************************************************
 * DcmDspUds_Rc_0305_Result :
 *  Service Request Result for Routine ID 0305
 *
 * \param           dataIn1: Read back time resolution
 *                  OpStatus: not used
 *                  dataOut1: Start time of start routine
 *                  dataOut2: Time when Stop routine was received
 *                  dataOut3: Time for execution of the Function
 *                  CurrentDataLength: Datalength
 *                  ErrorCode: Error code
 * \retval          None
 * \seealso
 ******************************************************************************************************************
 */


FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Result(
                         VAR(uint32, AUTOMATIC) dataIn1,
                         VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut2,
                         P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) dataOut3,
                         P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) CurrentDataLength,
                         CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode)
{

    Std_ReturnType retVal_u8;
    VAR(uint32, AUTOMATIC) tiTotal_u32;
    PARAM_UNUSED(OpStatus);

    retVal_u8 = E_OK;
    *ErrorCode = 0;
    /* Note: Current autosar spec give the datalength in bits but CDG implementation is in bytes */
    *CurrentDataLength = 8;
    *dataOut1 = Msg_tiStart_u32;
    *dataOut2 = Msg_tiStop_u32;
    Msg_tiTotal_u32 = (uint32)(Msg_tiStop_u32 - Msg_tiStart_u32);
	/* Read time in ticks and copy to buffer provided by RC service Note: endianess not considered in copy operation */
    /* MISRA RULE 11.4 VIOLATION: casting to different pointer type is required here*/
    rba_BswSrv_MemCopy8(dataOut3, (const uint8*) &Msg_tiTotal_u32, (uint32)4);
	/* Increment pointer to fill next data */
    dataOut3 = &dataOut3[4];

    if(dataIn1 == 1)
    {
       /* Fill buffer with time in US */
		tiTotal_u32 = (uint32)MCU_RB_TIM0TICKS_TO_US(Msg_tiTotal_u32);
        /* MISRA RULE 11.4 VIOLATION: casting to different pointer type is required here */
        rba_BswSrv_MemCopy8(dataOut3, (const uint8*) &tiTotal_u32,(uint32)4);

    }
    else if(dataIn1 == 2)
    {
        /* Fill buffer with time in S */
        tiTotal_u32 = (uint32)MCU_RB_TIM0TICKS_TO_S(Msg_tiTotal_u32);
        /* MISRA RULE 11.4 VIOLATION: casting to different pointer type is required here */
        rba_BswSrv_MemCopy8(dataOut3, (const uint8*) &tiTotal_u32,(uint32)4);
    }
    else if(dataIn1 == 3)
    {
        /* Note: Current autosar spec give the datalength in bits but CDG implementation is in bytes
		The data length needs to be changed because the provided buffer is not cleared by RC service */
        *CurrentDataLength = 4;
    }
    else
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
        retVal_u8 = E_NOT_OK;
    }


    return retVal_u8;

}

/**
 ******************************************************************************************************************
 * DcmDspUds_Rc_0305_Stop :
 *  Stop service Request for Routine ID 0305
 *
 * \param           dataIn1: address for function rba_BswSrv_PrvGetLockCommon
 *                  OpStatus Unused
 *                  dataOut1: Measured time when the request is Stopped
 *                  ErrorCode: Error
 * \retval          None
 * \seealso
 ******************************************************************************************************************
 */

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Stop(
                         VAR(uint32, AUTOMATIC) dataIn1,
                         VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                         CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                         CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode)
{
    Std_ReturnType retVal_u8;
    retVal_u8 = E_NOT_OK;
    PARAM_UNUSED(OpStatus);



    if(dataIn1 != Msg_func_u32 )
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
    }
    else
    {
        /* Update the time in ticks when request is received */
		Msg_tiStop_u32 = Mcu_Rb_GetTIM0;
        *dataOut1 = Msg_tiStop_u32;
        *ErrorCode = 0;
        retVal_u8 = E_OK;
    }

    return retVal_u8;
}

/**
 ******************************************************************************************************************
 * DcmDspUds_Rc_0305_Start :
 *  Start Service Request Result for Routine ID 0305
 *
 * \param           dataIn1: address for function rba_BswSrv_PrvGetLockCommon
 *                  OpStatus: Unused
 *                  dataOut1: Measured time when the request is started
 *                  ErrorCode: Error code
 * \retval          None
 * \seealso
 ******************************************************************************************************************
 */

FUNC(Std_ReturnType, DCM_APPL_CODE) DcmDspUds_Rid_0305_Start(
                          VAR(uint32, AUTOMATIC) dataIn1,
                          VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                          CONSTP2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) dataOut1,
                          CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode)
{
    Std_ReturnType retVal_u8;
    PARAM_UNUSED(OpStatus);


    retVal_u8 = E_NOT_OK;
    Msg_func_u32 = dataIn1;
	/* Read the MCU time */
    retVal_u8 = Dcmdspuds_Rid_MeasureTime();

    if(retVal_u8 == E_NOT_OK)
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
    }
    else
    {
        /* Update the time in ticks when request is received */
		Msg_tiStart_u32 = Mcu_Rb_GetTIM0;
        *dataOut1 = Msg_tiStart_u32;
        *ErrorCode = 0;
    }

    return retVal_u8;
}


#endif
#endif

