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

#include "DcmDspUDS_DID.h"
#include "Det.h"

/**
 ***************************************************************************************************
 * DcmDspUds_Did_chkIsoNRCRange - Checks ISO NRC Range and return it.
 *
 * If not add the customer specific switch case here *
 *
 * This function checks ISO NRC Range and return it.
 *
 * \param
 *          AVS_errorReason_t  avsErrorReason    : Errorcode received from AVS
 *
 * \retval
 *          Dcm_NegativeResponseCodeType         : if avsErrorReason is in ISO-Range then return ISO-Range,
 *                                                 if not add customer specific switch case and return a customer specific value.
 *
 *
 ***************************************************************************************************
 */
Dcm_NegativeResponseCodeType DcmDspUds_Did_chkIsoNRCRange(AVS_errorReason_t avsErrorReason)
{
        /* Use ErrorCode from Avs_ComDia_Setter() */
        if ((avsErrorReason > AVS_E_ERRORCODE_ISO_START) && (avsErrorReason < AVS_E_ERRORCODE_ISO_END))
        {
            return((uint8)avsErrorReason);
        }
        else
        {
            /* TODO: ComDia-PRES Please add the customer specific switch case here if in
             *       AVS_errorReason_t enums greater than AVS_E_ERRORCODE_ISO_END=0x100 !
             *       In meantime return DCM_E_GENERALREJECT */
            return((uint8)DCM_E_GENERALREJECT);
            PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, DCM_E_DID_AVS_COMDIA_NRCRANGE));
        }
}
/**
 ***************************************************************************************************
 * DcmDspUds_DID_SwapBytes16 - Common function to swap bytes of uint16
 * A function swapping two bytes at the position xValue_pu8. The address needs not to be alligned.
 * \param        xValue_pu8 - pointer to the varible
 *
 * \return       void

 ***************************************************************************************************
 */
void DcmDspUds_DID_SwapBytes16( uint8 * xValue_pu8)
{
    VAR(uint8, AUTOMATIC) temp_u8;

    /* swap bytes 0 <-> 1 */
    temp_u8 = xValue_pu8[0];
    xValue_pu8[0] = xValue_pu8[1];
    xValue_pu8[1] = temp_u8;
    return;
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_SwapBytes32 - Common function to swap bytes of uint32
 * A function swapping four bytes at the position xValue_pu8. The address needs not to be alligned.
 * \param        xValue_pu8 - pointer to the varible
 *
 * \return       void

 ***************************************************************************************************
 */
void DcmDspUds_DID_SwapBytes32( uint8 * xValue_pu8)
{
    VAR(uint8, AUTOMATIC) temp_u8;

    /* swap bytes 0 <-> 3 */
    temp_u8 = xValue_pu8[0];
    xValue_pu8[0] = xValue_pu8[3];
    xValue_pu8[3] = temp_u8;
    /* swap bytes 1 <-> 2 */
    temp_u8 = xValue_pu8[1];
    xValue_pu8[1] = xValue_pu8[2];
    xValue_pu8[2] = temp_u8;
    return;
}




/**
 ***************************************************************************************************
 * DcmDspUDS_DID_ReadSignal - Common function to read Signals
 * A function swapping four bytes at the position xValue_pu8. The address needs not to be alligned.
 * \param        Data - pointer to Databuffer where Signal will be written
 *               signalNumber - unique Signalnumber
 *
 * \return       Std_ReturnType - E_OK/E_NOT_OK
 ***************************************************************************************************
 */
#if 0
Std_ReturnType DcmDspUDS_DID_ReadSignal(uint8* Data, Signals_Num_t signalNumber)
{
    VAR(uint32, AUTOMATIC) SigVal;
    VAR(uint8 , AUTOMATIC) SigLen;
    VAR(Std_ReturnType, AUTOMATIC) retVal = E_NOT_OK;

    SigVal = Signals_Get(signalNumber, SIGNALS_NORM_DIA);
    SigLen = (Signals_GetLngth(signalNumber, SIGNALS_NORM_DIA) >> 3);

    if (SigLen == 1)
    {
        Data[0] = (uint8)(SigVal & 0xff);
        retVal = E_OK;
    }
    else if (SigLen == 2)
    {
        Data[0] = (uint8)((SigVal >> 8) & 0xff);
        Data[1] = (uint8)(SigVal & 0xff);
        retVal = E_OK;
    }
    else if (SigLen == 4)
    {
        Data[0] = (uint8)((SigVal >> 24) & 0xff);
        Data[1] = (uint8)((SigVal >> 16) & 0xff);
        Data[2] = (uint8)((SigVal >> 8) & 0xff);
        Data[3] = (uint8)(SigVal & 0xff);
        retVal = E_OK;
    }
    else
    {
        /* this state should never entered, set DET-Error and avoiding MISRA Warning*/
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_READSIGNAL));
    }
    return retVal;
}
#endif
/**
 ***************************************************************************************************
 * DcmDspUDS_DID_ReadSignal - Common function to read Signals
 * The buffer filled by Signals_GetAdvanced( ) is MSB first, even for floating point numbers
 * \param        Data - pointer to Databuffer where Signal will be written
 *               signalNumber - unique Signalnumber
 *
 * \return       Std_ReturnType - E_OK/E_NOT_OK
 ***************************************************************************************************
 */
Std_ReturnType DcmDspUDS_DID_ReadSignal(uint8* Data, Signals_Num_t signalNumber)
{

    VAR(uint16 , AUTOMATIC) SigLen;
    VAR(Std_ReturnType, AUTOMATIC) retVal = E_NOT_OK;
    retVal = Signals_GetAdvanced(signalNumber,   SIGNALS_NORM_DIA, Data, &SigLen, (uint16)4);
    return retVal;
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_SetActVal_u16 - Utility for Set and enable an actuator value
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_SetActVal_u16(uint8 numActrID_u8, uint16 dValue_u16, Dcm_NegativeResponseCodeType * errorCode_pu8)
{

    VAR (Std_ReturnType, AUTOMATIC) stRetVal_u8; /* Return value                 */
    VAR (uint8, AUTOMATIC) stATS_u8; /* Return status of ATS         */
    VAR (uint8, AUTOMATIC) stATSEnaCond;

    /* Get Enable Condition */
    stATSEnaCond = ATS_GetEnaCond(numActrID_u8);

    if (stATSEnaCond != FALSE)
    {
        /* Set actuator value: */
        stATS_u8 = ATS_SetIntvValEx((sint16)dValue_u16, TRUE, numActrID_u8, TRUE);

        if (stATS_u8 == ATS_SETINTV_ACT)
        {
            /* Setting actuator value was accepted by actuator-module */
            stRetVal_u8 = E_OK;
            *errorCode_pu8 = 0;
        }
        else
        {
            if ((stATS_u8 == ATS_SETINTV_INACT_RNG) || (stATS_u8 == ATS_SETINTV_INACT_LIM))
            {
                /* Setting actuator value was rejected by actuator-module */
                stRetVal_u8 = E_NOT_OK;
                *errorCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
            }
            else
            {
                stRetVal_u8 = E_NOT_OK;
                *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
    }
    else
    {
        stRetVal_u8 = E_NOT_OK;
        *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
    }

    return (stRetVal_u8);
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_SetActVal_u8 - Utility for Set and enable an actuator value
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_SetActVal_u8(uint8 numActrID_u8, uint8 dValue_u8, Dcm_NegativeResponseCodeType * errorCode_pu8)
{

    VAR (Std_ReturnType, AUTOMATIC) stRetVal_u8; /* Return value                 */
    VAR (uint8, AUTOMATIC) stATS_u8; /* Return status of ATS         */
    VAR (uint8, AUTOMATIC) stATSEnaCond;

    /* Get Enable Condition */
    stATSEnaCond = ATS_GetEnaCond(numActrID_u8);

    if (stATSEnaCond != FALSE)
    {
        /* Set actuator value: */
        stATS_u8 = ATS_SetIntvValEx(dValue_u8, TRUE, numActrID_u8, TRUE);

        if (stATS_u8 == ATS_SETINTV_ACT)
        {
            /* Setting actuator value was accepted by actuator-module */
            stRetVal_u8 = E_OK;
            *errorCode_pu8 = 0;
        }
        else
        {
            if ((stATS_u8 == ATS_SETINTV_INACT_RNG) || (stATS_u8 == ATS_SETINTV_INACT_LIM))
            {
                /* Setting actuator value was rejected by actuator-module */
                stRetVal_u8 = E_NOT_OK;
                *errorCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
            }
            else
            {
                stRetVal_u8 = E_NOT_OK;
                *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
    }
    else
    {
        stRetVal_u8 = E_NOT_OK;
        *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
    }

    return (stRetVal_u8);
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_ReadActVal_u8 - Utility for reading of an actuator value
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_ReadActVal_u8(uint8 numActrID_u8, uint8 * Data)
{

    sint16 actVal_s16 = ATS_GetActrVal(numActrID_u8);
    Data[0] = (uint8) (((uint16)actVal_s16) & 0xFF);
    return E_OK;
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_ReadActVal_u16 - Utility for reading of an actuator value
 *
 ***************************************************************************************************
 */



Std_ReturnType DcmDspUds_DID_ReadActVal_u16(uint8 numActrID_u8, uint8 * Data)
{

    sint16 actVal_s16 = ATS_GetActrVal(numActrID_u8);
    Data[0] = (uint8) (((uint16)actVal_s16) >> 8);
    Data[1] = (uint8) (((uint16)actVal_s16) & 0xFF);
    return E_OK;
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_DisableActVal - Utility for Disable replacement of actuator value from tester
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_DisableActVal(uint8 numActrID_u8, Dcm_NegativeResponseCodeType * errorCode_pu8)
{
    VAR (Std_ReturnType, AUTOMATIC) stRetVal_u8; /* Return value                 */
    VAR (uint8, AUTOMATIC) stATS_u8; /* Return status of ATS         */

    /* Disable actuator value: */
    stATS_u8 = ATS_SetIntvValEx(0, FALSE, numActrID_u8, FALSE);

    if (stATS_u8 == ATS_SETINTV_INACT_DEM)
    {
        /* Disabling actuator value was accepted by signal-module */
        stRetVal_u8 = E_OK;
        *errorCode_pu8 = 0;
    }
    else
    {
        if (stATS_u8 != ATS_SETINTV_INACT_RNG)
        {
            /* Disabling actuator value was rejected by actuator-module */
            stRetVal_u8 = E_NOT_OK;
            *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
        }
        else
        {
            stRetVal_u8 = E_NOT_OK;
            *errorCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
        }
    }

    return (stRetVal_u8);
}

/*****************************************************************************************************
 * DcmDspUds_DID_GetAvsId - Utility for Get AvsId
 *
 * The new AVS interface from October 2013
 *
 *   AVS_ComDiaRet_t Avs_ComDia_Getter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16* lengthInfo_pu16, AVS_errorReason_t* errorReason)
 *   AVS_ComDiaRet_t Avs_ComDia_Setter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16 dataLength_u16, AVS_errorReason_t* errorReason)
 *   AVS_ComDiaRet_t Avs_ComDia_Store(AVS_Id_t id, uint8* stOrder_pu8, AVS_errorReason_t* errorReason)
 *
 ****************************************************************************************************/
Std_ReturnType DcmDspUds_DID_GetAvsId(AVS_Id_t idAdjVal, uint16 expNumBytes_u16, uint8 * data_pu8)
{
    AVS_ComDiaRet_t    stRetAvs_e;          /* Return value from AVS interface                               */
    AVS_errorReason_t  avsErrorReason;      /* AVS Error reason, for future use in RDBI, comes with AR40.7.0 */
    Std_ReturnType     stRetVal_u8;         /* Return value                                                  */
    uint16             lenInfo_u16;         /* Length configured in AVS and Free Buffer Size in Future       */

    /* For future use free buffersize should be used for lenInfo_u16 */
    lenInfo_u16 = expNumBytes_u16 ;

    /* Read adjustment value from EEP-Miror, errorReason_u8 is not used yet, for future use*/
    /* AVS check free buffer size lenInfo_u16 */
    stRetAvs_e = Avs_ComDia_Getter(idAdjVal, data_pu8, &lenInfo_u16, &avsErrorReason);

    /* Check configured max DID Length with configured AVSId Length, Avs return this in lenInfo_u16 */
    if (lenInfo_u16 <= expNumBytes_u16)
    {
        /* Check AVS returnvalue */
        if(stRetAvs_e == AVS_OK)
        {
            /* Success */
            stRetVal_u8 = E_OK;
            //*errorCode_pu8 = 0;
        }
        else if(stRetAvs_e == AVS_PENDING_CD)
        {
            /* Pending */
            stRetVal_u8 = DCM_E_PENDING;
            //*errorCode_pu8 = 0;
        }
        else if(stRetAvs_e == AVS_NOT_OK)
        {
            /* AdjVal NOT_OK */
            stRetVal_u8 = E_NOT_OK;
            /* TODO:mba2si 23.10.2013 Add Errorcode when RDBI this supports in newer version !
             * Use avsErrorReason from Avs_ComDia_Setter() but check the ISO NRC range before
             * errorCode_pu8 = DcmDspUds_Did_chkIsoNRCRange(avsErrorReason); */
        }
        else
        {
            /* AVS returns a not specified returnvalue or
             * returns AVS_NOT_SUPPORTED only if we have a configuration error between AVS and DID or we call Avs_ComDia_Setter with a parameter == NULLPOINTER
             * configuration error or something not initialised */
            stRetVal_u8 = E_NOT_OK;
            //*errorReason_u8 = DCM_E_GENERALREJECT;

            /* Set DET-Entry */
            PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, DCM_E_DID_AVS_COMDIA_GETTER));
        }
    }
    else
    {
        /* AVS or DID Configuration-Error, Lenght doesn't fit */
        stRetVal_u8 = E_NOT_OK;
        /* Set DET-Error */
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, DCM_E_DID_AVS_COMDIA_GETTER_CONFIGERROR));
    }

    return(stRetVal_u8);
}


/**
 ***************************************************************************************************
 * DcmDspUds_DID_SetAvsId - Utility for setting adjustment value
 *
 * The new AVS interface from October 2013
 *
 *   AVS_ComDiaRet_t Avs_ComDia_Getter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16* lengthInfo_pu16, AVS_errorReason_t* errorReason);
 *   AVS_ComDiaRet_t Avs_ComDia_Setter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16 dataLength_u16, AVS_errorReason_t* errorReason);
 *   AVS_ComDiaRet_t Avs_ComDia_Store(AVS_Id_t id, uint8* stOrder_pu8, AVS_errorReason_t* errorReason);
 *
 ***************************************************************************************************
 */
Std_ReturnType DcmDspUds_DID_SetAvsId(AVS_Id_t idAdjVal, uint16 numSrcBytes_u16, uint8 * srcBuf_pu8, Dcm_NegativeResponseCodeType * errorCode_pu8 )

{

    AVS_ComDiaRet_t    stRetAvs_e;                                  /* Return value from AVS interface */
    AVS_errorReason_t  avsErrorReason = AVS_E_ERRORCODE_ISO_END;    /* Returned error reason from AVS interface */
    Std_ReturnType     stRetVal_u8;                                 /* Return value */

    /* Initialization, avoids compiler warning */
    stRetAvs_e     = AVS_NOT_OK;
    stRetVal_u8    = E_NOT_OK;

    /* Write adjustment Value to EEP-Miror */
    stRetAvs_e = Avs_ComDia_Setter(idAdjVal, srcBuf_pu8, numSrcBytes_u16, &avsErrorReason);

    /* Check returnvalue */
    if(stRetAvs_e == AVS_OK)
    {
        /* Success */
        stRetVal_u8 = E_OK;
        *errorCode_pu8  = 0;
    }
    else if(stRetAvs_e == AVS_PENDING_CD)
    {
        /* Pending */
        stRetVal_u8 = DCM_E_PENDING;
        *errorCode_pu8  = 0;
    }
    else if(stRetAvs_e == AVS_NOT_OK)
    {
        /* AdjVal NOT_OK or NOT_SUPPORTED */
        stRetVal_u8 = E_NOT_OK;
        /* AVS or ASW must return in case AVS_NOT_OK an avsErrorReason, if it's still the initvalue, set DET-Error, ErrId =  DCM_E_DID_AVS_COMDIA_STORENOERRET as offset + AVSId*/
        if (avsErrorReason == AVS_E_ERRORCODE_ISO_END)
        {
            PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, (DCM_E_DID_AVS_COMDIA_SETNOERRET + (uint8)idAdjVal)));
        }
        *errorCode_pu8 = DcmDspUds_Did_chkIsoNRCRange(avsErrorReason);
    }
    else
    {
        /* AVS returns a not specified returnvalue or
         * returns AVS_NOT_SUPPORTED only if we have a Configurationerror between AVS and DID or we call Avs_ComDia_Setter with a parameter = NULLPOINTER
         * configuration error or something not initialised */
        stRetVal_u8 = E_NOT_OK;
        /* Ask Eckart, is DCM_E_GENERALREJECT for configurationserror ok ? */
        /* Answer: Yes, DCM_E_GENERALREJECT are allowed here to use, AVS should not use it !      */
        *errorCode_pu8 = DCM_E_GENERALREJECT;
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, DCM_E_DID_AVS_COMDIA_SETTER));
    }
    return(stRetVal_u8);
}

/**
 ***************************************************************************************************
 * DcmDspUds_DID_StoreAvsId -  Utility for set and store adjustment values
 *
 * The new AVS interface from October 2013
 *
 *   AVS_ComDiaRet_t Avs_ComDia_Getter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16* lengthInfo_pu16, AVS_errorReason_t* errorReason);
 *   AVS_ComDiaRet_t Avs_ComDia_Setter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16 dataLength_u16, AVS_errorReason_t* errorReason);
 *   AVS_ComDiaRet_t Avs_ComDia_Store (AVS_Id_t id, uint8* stOrder_pu8, AVS_errorReason_t* errorReason);
 *
 ***************************************************************************************************
 */
//TODO: 13.11.2013 mba2si :Review mit Eckart notwendig
Std_ReturnType DcmDspUds_DID_StoreAvsId(AVS_Id_t idAdjVal, uint16 numSrcBytes_u16, uint8 * srcBuf_pu8, Dcm_NegativeResponseCodeType * errorCode_pu8)
{
    AVS_ComDiaRet_t    stRetAvs_e;                                   /* Return value from AVS interface */
    AVS_errorReason_t  avsErrorReason = AVS_E_ERRORCODE_ISO_END;     /* AVS Error reason                */
    Std_ReturnType     stRetVal_u8;                                  /* Return value */

     /* Initialization, avoids compiler warning */
    stRetAvs_e    = AVS_NOT_OK;
    stRetVal_u8   = E_NOT_OK;

    if(Dcm_stCallWr == DCM_INITIAL)
    {
       /* Set actuator value */
       stRetVal_u8 = DcmDspUds_DID_SetAvsId(idAdjVal, numSrcBytes_u16, srcBuf_pu8, errorCode_pu8);

       if(stRetVal_u8 == E_OK)      /* is Set AVS accepted ?                            */
       {
           /* Call Avs store value function anly once, Dcm_stEepOrder is processed and changed by EEP-Statemachine  */
           stRetAvs_e = Avs_ComDia_Store(idAdjVal, &Dcm_stEepOrder, &avsErrorReason);

           /* Check returnvalue */
           if(stRetAvs_e == AVS_OK)
           {
               /* Success, continue - Write request is accepted                          */
               Dcm_stCallWr = DCM_PENDING;
           }
           else if(stRetAvs_e == AVS_NOT_OK)
           {
               /* AdjVal NOT_OK */
               stRetVal_u8 = E_NOT_OK;

               /* AVS or ASW must return in case AVS_NOT_OK an avsErrorReason, if it's still the initvalue, set DET-Error, ErrId =  DCM_E_DID_AVS_COMDIA_STORENOERRET as offset + AVSId*/
               if (avsErrorReason == AVS_E_ERRORCODE_ISO_END)
               {
                   PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, (DCM_E_DID_AVS_COMDIA_STORENOERRET + (uint8)idAdjVal)));
               }
               // Use ErrorCode from Avs_ComDia_Setter() but check the ISO NRC range before
               *errorCode_pu8 = DcmDspUds_Did_chkIsoNRCRange(avsErrorReason);
           }
           else
           {
               /* AVS returns a not specified return value
                * Avs_ComDia_Store will never return AVS_PENDING_CD or AVS_NOT_SUPPORTED!
                * Ralf said Avs_ComDia_Store will never return AVS_PENDING_CD and AVS_NOT_SUPPORTED !!! */
               stRetVal_u8 = E_NOT_OK;
               *errorCode_pu8 = DCM_E_GENERALREJECT;
               PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_AVS_ID, DCM_E_DID_AVS_COMDIA_STORE));
           }
       }
       else
       {
           /* Do nothing: the return value and the error code of the SetAdjVal function will be used */
       }
    }

    /* Continued request?                                                                  */
    if(Dcm_stCallWr == DCM_PENDING)
    {
        switch(Dcm_stEepOrder)
        {
            case EEP_ORDSTAT_I_PENDING:
            {
                /* Order is accepted but not processed                                    */
                /* --> routine must be called again:                                      */
                stRetVal_u8 = DCM_E_PENDING;
                *errorCode_pu8  = 0;
                break;
            }
            case EEP_ORDSTAT_I_SUCCEEDED:
            {
                stRetVal_u8 = E_OK;
                *errorCode_pu8  = 0;
                /* Reinitialize call status */
                Dcm_stCallWr = DCM_INITIAL;
                break;
            }
            default:
            {
                /* Write access to EEPROM not possible or request is aborted              */
                stRetVal_u8 = E_NOT_OK;
                *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
                /* Reinitialize call status */
                Dcm_stCallWr = DCM_INITIAL;
                break;
            }
        }
    }
    return(stRetVal_u8);
}



#define DCM_DSP_DID_MAXFUNCALLCNT 100 /* for NVM read/ write timeout (10ms * 100 = 1 sec) */
/********************************************************************************************************/
/* Function Name        : DcmDspUDS_DID_NvM_Read                                                     */
/* Function description : Function to read data from NvM                                                */
/* Input parameters     : Pointer to corresponding NvM_Config and pointer to Data for Tester            */
/* Return value         : One of the standardized DCM enum return values:                               */
/*         E_OK         : Data was read successfully from NvM - positive response to tester             */
/*         E_NOT_OK     : Data was not read from NvM - nagative response ($22) to tester                */
/*         DCM_E_PENDING: Pending - function need to be called again - response pending ($78)to tester  */
/********************************************************************************************************/
Std_ReturnType DcmDspUDS_DID_NvM_Read(DcmDspUDS_DID_NvM_Config_t* nvmConfig, uint8 * Data)
{
    uint8 idx;               /* counter to copy the data            */
    Std_ReturnType retVal = E_NOT_OK; /* return value                        */
    NvM_RequestResultType requestResult;     /* result vaule for NvM_GetErrorStatus */

    /* if current state is init */
    if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_Init_e)
    {   /* init function call counter to 0 */
        nvmConfig->functionCallCounter = 0;
        /* set to next state */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteBlock_e;
    }
    /* if function counter is within range */
    if (nvmConfig->functionCallCounter < DCM_DSP_DID_MAXFUNCALLCNT)
    {   /* increase function call counter */
        nvmConfig->functionCallCounter++;
        /* check if current state is WriteBlock */
        if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_ReadWriteBlock_e)
        {   /* call NvM_ReadBlock to trigger the NvM read function */
            if (NvM_ReadBlock(nvmConfig->blockId, NULL_PTR) == E_OK)
            {   /* set state to get error status, the read operation has been successfully triggered.*/
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e ;
            }
            else
            {   /* the read operation has not been successfully triggered,                   *
                 * keep state at ReadWriteBlock_e to try again to place the job in the queue */
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteBlock_e;
            }
            /* return pending */
            retVal = DCM_E_PENDING;
        }
        /* if current state is get error status (pending) */
        else if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_PollStatus_e)
        {   /* call the NvM_GetErrorStatus function to see the progress of the NvM read request */
            if(NvM_GetErrorStatus(nvmConfig->blockId, &requestResult) == E_OK)
            {   /* if the error/status information is pending, the current read operation is still ongoing  */
                if(requestResult == NVM_REQ_PENDING)
                {   /* keep state to try again to get the error/status information */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e;
                    /* return pending */
                    retVal = DCM_E_PENDING;
                }
                /* if the error/status information is OK, the read operation was successful */
                else if ((requestResult == NVM_REQ_OK) || (requestResult == NVM_REQ_RESTORED_FROM_ROM))
                {   /* write was successful, next state */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteSuccess_e;
                }
                /* if the error/status information is any other than OK or pending, the read operation was not successful */
                else
                {   /* set error case */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Error_e;
                }
            }
            /* the error/status information has not been successfully retrieved */
            else
            {   /* keep state to try again to get the error/status information */
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e;
                /* return pending */
                retVal = DCM_E_PENDING;
            }
        }
        else
        {
            /* this state should never entered, set DET-Error and avoiding MISRA Warning */
            PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_READ));
        }

    }
    /* else if timer has elapsed, timeout NvM write request not finished */
    else
    {   /* set error case */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Error_e;
    }
    /* if check result of NvM_GetErrorStatus function was successful */
    if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_ReadWriteSuccess_e)
    {
        /* Data == NULL_PTR -> buffer from NvM config is used */
        if (Data != NULL_PTR)
        {
        /* copy data from NvM config receive buffer to DCM buffer */
            for (idx = 0;idx < nvmConfig->length; idx++)
            {
                Data[idx] = nvmConfig->data[idx];
            }
        }
        /* reset state to init */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Init_e;
        /* set return Value to E_OK to send positive Response */
        retVal = E_OK;
    }
    /* else if check result of NvM_GetErrorStatus function was not successful */
    else if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_Error_e)
    {   /* reset state to init */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Init_e;
        /* set return Value to E_NOT_OK to send negative Response */
        DcmDspUDS_DID_RememberNRC(DCM_E_CONDITIONSNOTCORRECT);
        /* set return Value to E_NOT_OK to send negative Response */
        retVal = E_NOT_OK;
    }
    else
    {
        /* this state should never entered, set DET-Error  and avoiding MISRA Warning */
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_READ2));
    }

    return retVal;
}

/********************************************************************************************************/
/* Function Name        : DcmDspUDS_DID_NvM_Write                                                       */
/* Function description : Function to write data to NvM                                                 */
/* Input parameters     : Pointer to corresponding NvM_Configuration, Data from Tester and ErrorCode    */
/* Return value         : One of the standardized DCM enum return values:                               */
/*         E_OK         : Data was written successfully to NvM - positive response to tester            */
/*         E_NOT_OK     : Data was not written to NvM - nagative response ($72) to tester               */
/*         DCM_E_PENDING: Pending - function need to be called again - response pending ($78) to tester */
/********************************************************************************************************/
Std_ReturnType DcmDspUDS_DID_NvM_Write(DcmDspUDS_DID_NvM_Config_t* nvmConfig, uint8 * Data, Dcm_NegativeResponseCodeType * errorCode_pu8)
{
    uint8 idx;                     /* counter to copy the data            */
    Std_ReturnType retVal = E_NOT_OK;       /* return value                        */
    NvM_RequestResultType requestResult;    /* result vaule for NvM_GetErrorStatus */

    /* initialise ErrorCode to 0 */
    *errorCode_pu8 = 0;
    /* check if current state is init */
    if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_Init_e)
    {   /* init function call counter to 0 */
        nvmConfig->functionCallCounter = 0;

        /* Data == NULL_PTR -> buffer from NvM config is used */
        if (Data != NULL_PTR)
        {
            /* copy data from DCM receive buffer to NvM config buffer */
            for (idx = 0;idx < nvmConfig->length; idx++)
            {
                nvmConfig->data[idx]= Data[idx];
            }
        }
        /* set to next state */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteBlock_e;
    }
    /* if function counter is within range */
    if (nvmConfig->functionCallCounter < DCM_DSP_DID_MAXFUNCALLCNT)
    {   /* increase function call counter */
        nvmConfig->functionCallCounter++;
        /* if current state is WriteBlock */
        if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_ReadWriteBlock_e)
        {   /* call NvM_WriteBlock to trigger the NvM write function */
            if (NvM_WriteBlock(nvmConfig->blockId, NULL_PTR) == E_OK)
            {   /* the write operation has been successfully triggered, set state to get error status */
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e;
            }
            else
            {   /* the write operation has not been successfully triggered,                  *
                 * keep state at ReadWriteBlock_e to try again to place the job in the queue */
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteBlock_e;
            }
            /* return pending */
            retVal = DCM_E_PENDING;
        }
        /* if current state is get error status (pending) */
        else if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_PollStatus_e)
        {   /* call the NvM_GetErrorStatus function to see the progress of the NvM write request */
            if(NvM_GetErrorStatus(nvmConfig->blockId, &requestResult) == E_OK)
            {   /* the error/status information has been successfully retrieved.  */
                if(requestResult == NVM_REQ_PENDING)
                {   /* the error/status information is pending, the current write operation is still ongoing *
                     * keep state to try again to get the error/status information                           */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e;
                    /* return pending */
                    retVal = DCM_E_PENDING;
                }
                /* if the error/status information is OK, the read operation was successful */
                else if (requestResult == NVM_REQ_OK)
                {   /* write was successful, set next state */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_ReadWriteSuccess_e;
                }
                /* if the error/status information is any other than OK or pending, the write operation was not successful */
                else
                {   /* set error case */
                    nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Error_e;
                }
            }
            /* the error/status information has not been successfully retrieved */
            else
            {   /* keep state to try again to get the error/status information */
                nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_PollStatus_e;
                /* return pending */
                retVal = DCM_E_PENDING;
            }
        }
        else
        {
            /* this state should never entered, set DET-Error  and avoiding MISRA Warning */
            PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_WRITE));
        }
    }
    /* else if timer has elapsed, timeout NvM write request not finished */
    else
    {   /* set error case */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Error_e;
    }
    /* if result of NvM_GetErrorStatus function was successful */
    if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_ReadWriteSuccess_e)
    {   /* reset state to init */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Init_e;
        /* return ok to send positive response to tester */
        retVal = E_OK;
    }
    /* else if result of NvM_GetErrorStatus function was not successful */
    else if (nvmConfig->readWriteState_en == DcmDspUDS_DID_NvM_Error_e)
    {   /* reset state to init */
        nvmConfig->readWriteState_en = DcmDspUDS_DID_NvM_Init_e;
        /* set negartive response code to 0x72 */
        *errorCode_pu8 = DCM_E_GENERALPROGRAMMINGFAILURE;
        /* return not ok to send negative response to tester */
        retVal = E_NOT_OK;
    }
    else
    {
        /* this state should never entered, set DET-Error  and avoiding MISRA Warning */
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_WRITE2));
    }
    return retVal;
}

/**
 ****************************************************************************************************
 * A function to init messages after protokoll change.
 * This function is called by DcmAppl_DcmStartProtocol(); after Protocolchange
 *
 ****************************************************************************************************
 */
void DcmDspUds_DID_Init(void)
{
    /* clear values */
    Dcm_stCallWr = DCM_INITIAL;
    //TODO:mba2si: ReviewPunkt ! Do not init Dcm_stEepOrder because during EEP-Write pending a sessionchange could lead the AVS-Statemachine a new EEP-Write order.
    //AVS_Strore can handle only one EEP-Write access because it stores the eep-mirror to a local ram and req. EPP-Write with local ram.

}

/**
 ****************************************************************************************************
 * Function to freeze the current state of the input signal(s), internal parameter(s) and/or output
 * signal referenced by the dataIdentifier. This function is called by InputOutputControlByIdentifier request
 *
 ****************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_FrzCurState_u8(uint8 numActrID_u8, Dcm_NegativeResponseCodeType* errorCode_pu8)
{
    uint8 dValue_u8 =0 ;
    Std_ReturnType stRetVal_u8;
    dValue_u8 = (uint8)((uint16)ATS_GetActrVal(numActrID_u8) & 0xff);
    stRetVal_u8 = DcmDspUds_DID_SetActVal_u8(numActrID_u8, dValue_u8, errorCode_pu8);
    return stRetVal_u8;
}


Std_ReturnType DcmDspUds_DID_FrzCurState_u16(uint8 numActrID_u8, Dcm_NegativeResponseCodeType* errorCode_pu8)
{
    sint16 dValue_s16 =0 ;
    Std_ReturnType stRetVal_u8;
    dValue_s16 = ATS_GetActrVal(numActrID_u8);
    stRetVal_u8 = DcmDspUds_DID_SetActVal_u16(numActrID_u8, (uint16)dValue_s16, errorCode_pu8);
    return stRetVal_u8;
}

/****************************************************************************************************
* Function to indicate to the ECU that it is requested to freeze the
current state of the input signal(s), internal parameter(s) and/or output
signal referenced by the dataIdentifier
*
****************************************************************************************************
*/

Std_ReturnType DcmDspUds_DID_ResetToDefault(uint8 numActrID_u8, Dcm_NegativeResponseCodeType * errorCode_pu8)
{

    uint8 stATS_u8;
    Std_ReturnType stRetVal_u8 = E_NOT_OK;
    stATS_u8 = ATS_SetDfltVal(numActrID_u8);

    if (stATS_u8 == ATS_SETINTV_ACT)
    {
        /* Setting actuator value was accepted by actuator-module */
        stRetVal_u8 = E_OK;
        *errorCode_pu8 = 0;
    }
    else
    {
        if ((stATS_u8 == ATS_SETINTV_INACT_RNG) || (stATS_u8 == ATS_SETINTV_INACT_LIM))
        {
            /* Setting actuator value was rejected by actuator-module */
            stRetVal_u8 = E_NOT_OK;
            *errorCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
        }
        else
        {
            stRetVal_u8 = E_NOT_OK;
            *errorCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
        }
    }
  return(stRetVal_u8);
}

