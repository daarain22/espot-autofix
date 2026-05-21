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
 * Avs_ComDia_Getter - Read current value of AdjVal
 *
 * With this function the user can read the current RAM value of the AdjVal.
 *
 * \param          AVS_Id_t            id                - Adjustment value which should be read
 * \param          AVS_BufMSB_t*       buffer            - Pointer to result buffer
 * \param          uint16*             lengthInfo_pu16   - Exchange for length information
 * \param          AVS_errorReason_t*  errorReason       - Pointer for detailed error information
 * \return         AVS_ComDiaRet_t     stGetValue        - Status of adjustment value in bytes
 * \retval         AVS_NOT_SUPPORTED        - The Read failed. Check errorReason for detailed
 *                                            information
 * \retval         AVS_NOT_OK               - The Read failed. Check errorReason for detailed
 *                                            information
 * \retval         AVS_OK                   - The read was successful
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START


AVS_ComDiaRet_t Avs_ComDia_Getter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16* lengthInfo_pu16, AVS_errorReason_t* errorReason)
{
    /*
     ************************************************************************************************
     * Local - Variables
     ************************************************************************************************
     */

    /* Status of the get function. Will be returned to the calling  function */
        AVS_ComDiaRet_t stGetValue;

    /*
     ************************************************************************************************
     * SourceCode
     ************************************************************************************************
     */

    /* check that buffer is not NULL */
    if(adjValBuf == NULL)
    {
        /* No target buffer provided */
        stGetValue = AVS_NOT_SUPPORTED;
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report null pointer error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_GETTER, BUF_NULLPTR_ERR);
    }

    /* Check that given index is not our of range  */
    else if ( (AVS_DEFAULT >= id) || (AVS_MAX_VAL <= id ) )
    {
        /* Adjval with given index not supported */
        stGetValue = AVS_NOT_SUPPORTED;
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report invalid id error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_GETTER, INVLD_ID_ERR);
    }

    /* Check that buffer size is sufficient */
    else if  (Avs_AdjValCfgTab_cs[id].numBytes_u16 > *lengthInfo_pu16)
    {
        /* buffer size was insufficient */
        stGetValue = AVS_NOT_OK; //Should this be "NOT_OK" or "NOT_SUPPORTED" since it is "NOT_SUPPORTED" in Setter!
        *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

        /* Report insufficient buffer size error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_GETTER, INCOR_BUFSIZE_ERR);
    }

    else
    {
        /* All the preconditions were fullfilled, buffer, id and buffersize are valid  */
        /* return argument for call*/
        AVS_GetReturn_t modRet;

        /* Check for Direct Access */
        if (FALSE != ( AVS_DIRECTACCESS_BIT3 & Avs_AdjValCfgTab_cs[id].stCfgAdjVal_b8 ))
        {
            /* Call the Avs_GetDirectValue function                                */
            modRet = Avs_GetValueDirect(id, adjValBuf);
            /* Map returned values from  to AVS_ComDiaRet_t */
            switch (modRet)
            {
                case AVS_GET_SUCCEEDED:
                    *lengthInfo_pu16 = Avs_AdjValCfgTab_cs[id].numBytes_u16;
                    stGetValue = AVS_OK;
                    break;

                case AVS_GET_PENDING:
                    stGetValue = AVS_PENDING_CD;
                    break;

                case AVS_GET_ERROR:
                    stGetValue = AVS_NOT_OK;
                    /* fill default error reason  */
                    *errorReason = AVS_E_GENERALPROGRAMMINGFAILURE;
                    break;

                /* AVS_GET_IMPL_ERR */
                default:
                    stGetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    break;
            }
        }

        else if (Avs_AdjValCfgTab_cs[id].ModGetFuncNew_pfn != NULL) //idxAdjVal_ui->id
        {
            /* Call the configured get function of the module                                */
            modRet = Avs_AdjValCfgTab_cs[id].ModGetFuncNew_pfn(adjValBuf, errorReason);
            /* Map returned values from  to AVS_ComDiaRet_t */
            switch (modRet)
            {
                case AVS_GET_SUCCEEDED:
                    *lengthInfo_pu16 = Avs_AdjValCfgTab_cs[id].numBytes_u16;
                    stGetValue = AVS_OK;
                    break;

                case AVS_GET_PENDING:
                    stGetValue = AVS_PENDING_CD;
                    break;

                case AVS_GET_ERROR:
                    stGetValue = AVS_NOT_OK;
                    break;

                case AVS_GET_IMPL_ERR:
                    stGetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    break;

                /* e.G. AVS_SET_* AVS_STORE_* */
                default:

                    stGetValue = AVS_NOT_OK;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

                    /* Report returned argument by ASW does not fit argument type. This is an implementation error! */
                    (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_GETTER, INCOR_RET_TYP_ERR);
                    break;
            }
        }

        else
        {
            /* Buffersize sufficient but neither direct access nor get function configured */
            stGetValue = AVS_NOT_SUPPORTED;
            *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

            /* Report no callback function and/or access type error to Det. This is a configuration error! */
            (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_COMDIA_GETTER, INCOR_CFG_ERR);
        }
    }

    return(stGetValue);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END

/**
 ***************************************************************************************************
 * Avs_GetValueDirect - Read current value of AdjVal without using a module get function
 *
 * This function reads a specified AdjVal. Otherwise to Avs_GetValue, which calls a module
 * get function, the AVS reads the value in RAM itself.
 *
 * \param          AVS_Id_t   id            - Adjustment value which should be read
 * \param          AVS_BufMSB_t* buffer     - Pointer to result buffer
 * \return         uint   stGetValue_ui     - Status of Read
 * \retval         AVS_GET_SUCCEEDED        - Read Successful
 * \retval         AVS_GET_PENDING          - The AVS element is currently being used. read failed
 * \retval         AVS_GET_ERROR            - Error status if read from Eep mirror failed
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__avs__HighSpeed__START



AVS_GetReturn_t Avs_GetValueDirect(AVS_Id_t id, AVS_BufMSB_t* buffer)
{
    AVS_GetReturn_t stGetValue = AVS_GET_IMPL_ERR;  /* Return value which is initialised*/
    uint8   *AdjVal_pau8;   /* Pointer to the Adjustment value */
    uint16  xBlkIdx_u16;    /* Block index */
    uint16  xOfs_u16;       /* Block internal offset in bytes */
    uint16  ctNum_u16;      /* Local counter */
    uint16  numBytes_u16;   /* Variable to hold the configured length of Adjustment Value */
    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
    uint16  index_u16;   /* Variable to index through the buffer */
    uint8   dataType_u8;    /* Datatype information, needed for swapping only on LSB machines */
    #endif

    /* Get number of bytes */
    numBytes_u16 = Avs_AdjValCfgTab_cs[id].numBytes_u16;

    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
    /* Datatype of the adjustment value use for swapping */
    dataType_u8 = Avs_AdjValCfgTab_cs[id].dataType_u8;
    #endif

    /* Check if the Adjustment Value is volatile or non-volatile */
    if (FALSE == (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[id].stCfgAdjVal_b8))
    {

        /* Check if the Adjustement Value is being used in another core                      */
        /* if the Value is not in use, suspend cpu interrrupts for atomic operation          */

        Cpu_SuspendInt();

        if(Avs_Adjval_InUse_AU8[id] == (uint8)0)
        {
            Avs_Adjval_InUse_AU8[id] = (uint8)1;
        }

        else
        {
            /* Avs element is being used by another function.                                */
            /* Hence the element is not read                                                 */
            stGetValue = AVS_GET_PENDING;
        }

        Cpu_ResumeInt();

        if( stGetValue != AVS_GET_PENDING )
        {

            /* This is a volatile Adjustment Value */
            /* Save the address of the Adjustment Value in a pointer */
            AdjVal_pau8 = Avs_AdjValCfgTab_cs[id].AdjVal_pu8;

            /* Copy the data bytewise in a loop */
            for(ctNum_u16 = 0; ctNum_u16 < numBytes_u16; ctNum_u16++)
            {
                buffer[ctNum_u16] = AdjVal_pau8[ctNum_u16];
            }

            /*Set the flag back to 0 as the read is complete                                 */
            Avs_Adjval_InUse_AU8[id] = (uint8)0;
            stGetValue = AVS_GET_SUCCEEDED;

        }

    }

    else

    {
        /* This is a non-volatile Adjustment Value */
        /* Copy the data to call the Eep_ReadRam function */
        /* Fetch the block number */
        xBlkIdx_u16 = Avs_AdjValCfgTab_cs[id].xBlkIdx_u16;
        /* Address offset for this adjustment parameter */
        xOfs_u16 = Avs_AdjValCfgTab_cs[id].xOfs_u16;


        /* Check if the Adjustement Value is being used in another core                      */
        /* if the Value is not in use, suspend cpu interrrupts for atomic operation          */

        Cpu_SuspendInt();

        if(Avs_Adjval_InUse_AU8[id] == (uint8)0)
        {
            Avs_Adjval_InUse_AU8[id] = (uint8)1;
        }
        else
        {
            /* Avs element is being used by another function.                                */
            /* Hence the element is not read                                                 */
            stGetValue = AVS_GET_PENDING;
        }

        Cpu_ResumeInt();
        if( stGetValue != AVS_GET_PENDING )
        {

            /* Call the Eep_ReadRam function to read the data */
            uint retval;
            retval = Eep_ReadRam(xBlkIdx_u16, xOfs_u16, numBytes_u16, buffer);

            /* Check if the read happened successfully */
            if(retval == EEP_READRAM_I_SUCCEEDED)
            {
                /* Read happened successfully, update the return value */
                stGetValue = AVS_GET_SUCCEEDED;

                /* Swap bytes for a little endian machine to fit into the MSB buffer */
                #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
                {
                    /* Swap the byte order after receiving from the EEP */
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
            }
            else
            {
                /* Read failed, for some reason, practically impossible, return error */
                stGetValue = AVS_GET_ERROR;
            }

            /*Set the flag back to 0 as read is complete.                                        */
            Avs_Adjval_InUse_AU8[id] = (uint8)0;
        }



    }

    return (stGetValue);
}

__PRAGMA_USE__CODE__avs__HighSpeed__END
