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

#include "common.h"
#include "avs_inf.h"
#include "avs_priv.h"



/**
 ***************************************************************************************************
 * Avs_ComDia_Setter - Write a value to the AdjVal
 *
 * With this function the user can write a value to the AdjVal.
 *
 * \param          AVS_Id_t            id                - Adjustment value which should be read
 * \param          AVS_BufMSB_t*       buffer            - Pointer to result buffer
 * \param          uint16              dataLength_u16    - Length information
 * \param          AVS_errorReason_t*  errorReason       - Pointer for detailed error information
 * \return         AVS_ComDiaRet_t     stGetValue        - Status of adjustment value in bytes
 * \retval         AVS_NOT_SUPPORTED        - The Write failed. Check errorReason for detailed
 *                                            information
 * \retval         AVS_NOT_OK               - The Write failed. Check errorReason for detailed
 *                                            information
 * \retval         AVS_OK                   - The Write was successful
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

AVS_ComDiaRet_t Avs_ComDia_Setter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16 dataLength_u16, AVS_errorReason_t* errorReason)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

    /* Status of the set function. Will be returned to the calling  function */
    AVS_ComDiaRet_t stSetValue;

    /*
     ************************************************************************************************
     * SourceCode
     ************************************************************************************************
     */

    if(NULL == adjValBuf)
    {
        /* Buffer was a Nullpointer */
        stSetValue = AVS_NOT_SUPPORTED;
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report null pointer error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_SETTER, BUF_NULLPTR_ERR);
    }

    /* Check that given index is not out of range  */
    else if ( (AVS_DEFAULT >= id) || (AVS_MAX_VAL <= id ) )
    {
        /* Adjval with given index not supported */
        stSetValue = AVS_NOT_SUPPORTED;
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report invalid id error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_SETTER, INVLD_ID_ERR);
    }

    /* Check whether the given size in bytes is equal to the configured size              */
    else if (dataLength_u16 == (Avs_AdjValCfgTab_cs[id].numBytes_u16 + Avs_AdjValCfgTab_cs[id].numCtlBytes_u8))
    {
        /* Any precondition was fullfilled, buffer, id and buffersize are valid  */
        /* return argument for call*/
        AVS_SetReturn_t modRet;

        /* Check if Access is legitimate */
        if (FALSE != (AVS_DIRECTACCESS_BIT3 & Avs_AdjValCfgTab_cs[id].stCfgAdjVal_b8))
        {
            /* Call the Avs_SetDirectValue function                                */
            modRet = Avs_SetValueDirect(id, adjValBuf);
            /* Map returned values from  to AVS_ComDiaRet_t */
            switch (modRet)
            {
                case AVS_SET_SUCCEEDED:
                    stSetValue = AVS_OK;
                    break;

                case AVS_SET_PENDING:
                    stSetValue = AVS_PENDING_CD;
                    break;

                case AVS_SET_ERROR:
                    stSetValue = AVS_NOT_OK;
                    /* fill default error reason  */
                    *errorReason = AVS_E_GENERALPROGRAMMINGFAILURE;
                    break;

                /* AVS_SET_IMPL_ERR */
                default:
                    stSetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    break;
            }
        }

        else if (NULL != Avs_AdjValCfgTab_cs[id].ModSetFuncNew_pfn)
        {
            /* Call the Module_Set function                                                   */
            modRet = Avs_AdjValCfgTab_cs[id].ModSetFuncNew_pfn(adjValBuf, errorReason);
            /* Map returned values from  to AVS_ComDiaRet_t */
            switch (modRet)
            {
                case AVS_SET_SUCCEEDED:
                    stSetValue = AVS_OK;
                    break;

                case AVS_SET_PENDING:
                    stSetValue = AVS_PENDING_CD;
                    break;

                case AVS_SET_ERROR:
                    stSetValue = AVS_NOT_OK;
                    break;

                case AVS_SET_IMPL_ERR:
                    stSetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    break;

                /* e.G. AVS_GET_* AVS_STORE_* */
                 default:

                    stSetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

                    /* Report returned argument by ASW does not fit argument type. This is an implementation error! */
                    (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_SETTER, INCOR_RET_TYP_ERR);
                    break;
            }
        }

        else
        {
            /* Value not configured direct, yet no callback function availiable */
            stSetValue = AVS_NOT_SUPPORTED;
            *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

            /* Report no callback function and/or access type error to Det. This is a configuration error! */
            (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_SETTER, INCOR_CFG_ERR);
        }
    }

    else
    {
        /* Given size is not equal to the configured size */
        stSetValue = AVS_NOT_SUPPORTED;
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report incorrect data length error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_SETTER, INCOR_DATALEN_ERR);
    }

    return(stSetValue);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END

/**
 ***************************************************************************************************
 * Avs_SetValueDirect - Write a Value to the AdjVal without using a module set function
 *
 * This function sets a specified AdjVal. Otherwise to the Avs_SetValue, which calls a module
 * set function, the AVS sets the value in RAM itself.
 *
 * \param          AVS_Id_t   id            - Adjustment value which should be read
 * \param          AVS_BufMSB_t* buffer     - Pointer to result buffer
 * \retval         AVS_SET_SUCCEEDED        - AdjVal is written successfully to RAM or EEP mirror
 * \retval         AVS_SET_PENDING          - AdjVal is in use. Write failed
 * \retval         AVS_SET_ERROR            - Writing of AdjVal to EEP mirror failed
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__avs__HighSpeed__START

AVS_SetReturn_t Avs_SetValueDirect(AVS_Id_t id, AVS_BufMSB_t* buffer)
{
    AVS_SetReturn_t stSetValue = AVS_SET_IMPL_ERR;  /* Return value which is initialised */
    uint8   *AdjVal_pau8;   /* Pointer to the Adjustment value */
    uint16  xBlkIdx_u16;    /* Block index */
    uint16  xOfs_u16;       /* Block internal offset in bytes */
    uint16  ctNum_u16;      /* Local counter */
    uint16  numBytes_u16;   /* Variable to hold the configured length of Adjustment Value */
    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
    uint16  index_u16;   /* Variable to index through the buffer */
    uint8   dataType_u8;    /* Datatype information, needed for swapping only on LSB machines */
    #endif

    /* Save the address of the Adjustment Value in a pointer */
    AdjVal_pau8 = Avs_AdjValCfgTab_cs[id].AdjVal_pu8;

    /* Get number of bytes */
    numBytes_u16 = Avs_AdjValCfgTab_cs[id].numBytes_u16;

    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
    /* Datatype of the adjustment value use for swapping */
    dataType_u8 = Avs_AdjValCfgTab_cs[id].dataType_u8;
    #endif

    /* Check if the Adjustment Value is volatile or non-volatile */
    if (FALSE == (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[id].stCfgAdjVal_b8))
    {
        Cpu_SuspendInt();

        if(Avs_Adjval_InUse_AU8[id] == (uint8)0)
        {

            Avs_Adjval_InUse_AU8[id] = (uint8)1;
        }

        else
        {
           /* Avs element is being used by another function. */
           /* Hence the element is not written into */

               stSetValue = AVS_SET_PENDING;
        }

        Cpu_ResumeInt();

        if( stSetValue != AVS_SET_PENDING)
        {

            /* This is a volatile Adjustment Value */
            /* Copy the data bytewise in a loop */
            for(ctNum_u16 = 0; ctNum_u16 < numBytes_u16; ctNum_u16++)
            {
                AdjVal_pau8[ctNum_u16] = buffer[ctNum_u16];
            }

            /* Set the return status as success */
            stSetValue = AVS_SET_SUCCEEDED;

            /* Set the flag back to 0 as the write is complete */
            Avs_Adjval_InUse_AU8[id] = (uint8)0;
        }
    }
    else
    {
        /* This is a non-volatile Adjustment Value */
        /* Copy the data to call the Eep_WriteRam function */
        /* Fetch the block number */
        xBlkIdx_u16 = Avs_AdjValCfgTab_cs[id].xBlkIdx_u16;
        /* Address offset for this adjustment parameter */
        xOfs_u16 = Avs_AdjValCfgTab_cs[id].xOfs_u16;

        Cpu_SuspendInt();

        if(Avs_Adjval_InUse_AU8[id] == (uint8)0)
        {

            Avs_Adjval_InUse_AU8[id] = (uint8)1;
        }

        else
        {
           /* Avs element is being used by another function. */
           /* Hence the element is not written into */

               stSetValue = AVS_SET_PENDING;
        }

        Cpu_ResumeInt();


        if( stSetValue != AVS_SET_PENDING )
        {
            uint retval;
            /* Swap the bytes from MSB buffer to fit into little endian machines */
            #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
            {
                /* Swap the byte order before sending it to the EEP */
                /* Swapping is only needed if the datatype of the element is not uint8/sint8 */
                index_u16 = 0;
                if (dataType_u8 == 32)
                {
                    /* when adjVal is 32bit */
                    while (index_u16 < numBytes_u16)
                    {
                        DiaBas_SwapBytes32(&buffer[index_u16]);
                        index_u16 = index_u16 + 4u;
                    }
                }
                else if (dataType_u8 == 16)
                {
                    /* when adjVal is 16bit */
                    while (index_u16 < numBytes_u16)
                    {
                        DiaBas_SwapBytes16(&buffer[index_u16]);
                        index_u16 = index_u16 + 2u;
                    }
                }
                else
                {
                    /* No swapping needed for uint8/sint8 */
                }
            }
            #endif
            /* Call the Eep_WriteRam function to Write the data */
            retval = Eep_WriteRam(xBlkIdx_u16, xOfs_u16, numBytes_u16, buffer);

            /* Check if the write to Eep happened successfully */
            if (retval == EEP_WRITERAM_I_SUCCEEDED)
            {
                /* Write happened successfully, set the return status accordingly */
                stSetValue = AVS_SET_SUCCEEDED;
            }
            else
            {
                /* Write failed, the only probable reason can be if Eep_WriteRam is called in
                PostDrive, set status accordingly */
                stSetValue = AVS_SET_ERROR;
            }
            /* Swap back the bytes to make them MSB first as they were received initially! */
            #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
            {
                /* Swap the byte order after sending it to the EEP */
                /* Swapping is only needed if the datatype of the element is not uint8/sint8 */
                index_u16 = 0;
                if (dataType_u8 == 32)
                {
                    /* when adjVal is 32bit */
                    while (index_u16 < numBytes_u16)
                    {
                        DiaBas_SwapBytes32(&buffer[index_u16]);
                        index_u16 = index_u16 + 4u;
                    }
                }
                else if (dataType_u8 == 16)
                {
                    /* when adjVal is 16bit */
                    while (index_u16 < numBytes_u16)
                    {
                        DiaBas_SwapBytes16(&buffer[index_u16]);
                        index_u16 = index_u16 + 2u;
                    }
                }
                else
                {
                    /* No swapping needed for uint8/sint8 */
                }
            }
            #endif
            /* Set the flag back to 0 as the write is complete */
            Avs_Adjval_InUse_AU8[id] = (uint8)0;
        }
    }

    /* Return the status */
    return (stSetValue);
}

__PRAGMA_USE__CODE__avs__HighSpeed__END

