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

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * Avs_ComDia_Store - Store AdjVal to EEP-MEDIUM based on user demand
 *
 * With this function the user is able to store the AdjVal to the EEP-Medium (Flash or serial
 * EEPROM) on a user defined time point. The function copies the AdjVal from the Mirror to a buffer.
 * This buffer is given to the Eep_Write function. The buffer is necessary to avoid a data
 * inconsistency. The request from the modul can be rejected from this function if a previous order
 * is pending or the given index is not supported.
 *
 * \param     AVS_Id_t     id          - Identifier of AdjVal which should be stored in EEP
 * \param     uint8* stOrder_pu8       - Order status for communication between ASW and EEP
 * \param     AVS_errorReason_t* errorReason
 *                                     - Detailed denial reason in case of error
 * \return    AVS_ComDiaRet_t stStoreValue_ui     - Information whether the order is accepted or not
 * \retval    AVS_STORE_I_ACCEPTED     - Order is accepted
 * \retval    AVS_STORE_E_NOT_ACCEPTED - Order is not accepted
 * \retval    AVS_NOT_OK               - The write Failed. Check errorReason for more information
 * \retval    AVS_OK                   - The Order is placed with the EEP
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

AVS_ComDiaRet_t Avs_ComDia_Store(AVS_Id_t idAvs, uint8* stOrder_pu8, AVS_errorReason_t* errorReason)
{
    /*
     ************************************************************************************************
     * Local - Variables
     ************************************************************************************************
     */
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__START
    static uint8*  Avs_stEepOrder_pu8 = NULL;     /* Pointer to the state of Eep_Write order      */
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__END

    AVS_ComDiaRet_t stStoreValue; /* Status of function. Will be returned to the calling function   */
    AVS_GetReturn_t retValGet;    /* Returned information of get function   */
    AVS_StoreReturn_t retValStore;/* Returned information of store function   */
    uint16          xBlkIdx_u16;  /* Block index                                                    */
    uint16          xOfs_u16;     /* Block internal offset in bytes                                 */
    uint16          numBytes_u16; /* Number of bytes                                                */
    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
    uint16          index_u16;   /* Variable to index through the buffer */
    uint8           dataType_u8;    /* Datatype information, needed for swapping only on LSB machines */
    #endif
    uint8           stRetEep_u8;  /* Return value of Eep_WriteRam                                   */

    /*
     ************************************************************************************************
     * SourceCode
     ************************************************************************************************
     */
    if (Avs_GetStoreInfo(idAvs))
    {
        /* For a valid ID and configured Store function, forward store to ASW */

        retValStore = Avs_AdjValCfgTab_cs[idAvs].ModStoreFuncNew_pfn(stOrder_pu8, errorReason);

        /* Map returned arguments to ComDia */
        switch (retValStore)
        {
            case AVS_STORE_ACCEPTED:
                stStoreValue = AVS_OK;
                break;
            case AVS_STORE_ERROR:
                stStoreValue = AVS_NOT_OK;
                break;

            /* e.G. AVS_GET_* AVS_SET_* */
            default:
                stStoreValue = AVS_NOT_OK;
                *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

                /* Report returned argument by ASW does not fit argument type. This is an implementation error! */
                (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_COMDIA_STORE, INCOR_RET_TYP_ERR);
                break;
        }
    }


    else
    {
        /* -------------------- FIRST CALL IN THIS DRIVING CYCLE? ------------------------------------*/
        /* Check whether this is the first call of Avs_StoreValue in this driving cycle */
        if(Avs_stEepOrder_pu8 == NULL)
        {
            /* First call of Avs_StoreValue. Pointer to order status must be initialized. */
            Avs_stEepOrder_pu8 = stOrder_pu8;
            /* Initialize the order status variable to a defined state */
            *Avs_stEepOrder_pu8 = EEP_ORDSTAT_I_SUCCEEDED;
        }

        /* -------------------- CAN ORDER BE ACCEPTED FROM AVS? --------------------------------------*/
        /* Check if the previous Eep_Write order is pending */
        if(*Avs_stEepOrder_pu8 == EEP_ORDSTAT_I_PENDING)
        {
            /* Order is pending. Simultaneous order is not supported. */
            stStoreValue = AVS_NOT_OK;
            *errorReason = AVS_E_REQUESTSEQUENCEERROR;
        }

        else
        {
            /* Currently no order is active                                                           */
            /* Check whether the given index for the AdjVal is supported and the AjdVal is from       */
            /* type NONVOLATILE                                                                       */
            if (    ((idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL))
                    && (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
            )
            {
                /* -------------------- SAVE POINTER TO ORDER STATUS ---------------------------------*/
                /* Save the pointer to the order status for future calls                              */
                Avs_stEepOrder_pu8 = stOrder_pu8;

                /* -------------------- GET ADJVAL FROM EEP - MIRROR----------------------------------*/
                /* AdjVal is supported                                                                */
                /* Direct Access: Call the Avs_GetDirectValue function                                */
                if (FALSE != (AVS_DIRECTACCESS_BIT3 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
                {
                    //TODO check if this cast can be avoided. Even in migration?
                    retValGet = Avs_GetValueDirect(idAvs, Avs_AdjValBuf_pu8);
                    /* Set Default errorReason */
                    *errorReason = AVS_E_GENERALPROGRAMMINGFAILURE;
                }

                else if (Avs_AdjValCfgTab_cs[idAvs].ModGetFuncNew_pfn != NULL)
                {
                    /* Call the Module_Get function to get the AdjVal from the module                 */
                    retValGet = Avs_AdjValCfgTab_cs[idAvs].ModGetFuncNew_pfn(Avs_AdjValBuf_pu8, errorReason);
                }
                
                else
                {
                    /* no callback function found */
                    retValGet = AVS_GET_IMPL_ERR;
                    *errorReason = AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT; 
                    (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_COMDIA_STORE, INCOR_CFG_ERR);
                }

                if (retValGet != AVS_GET_SUCCEEDED)
                {
                    /* errorReason must be Set by ASW / default function */
                    stStoreValue = AVS_NOT_OK;
                }

                else
                {
                    /* -------------------- STORE ADJVAL IN EEP-MEDIUM -----------------------------------*/
                    /* Fetch the block number */
                    xBlkIdx_u16 = Avs_AdjValCfgTab_cs[idAvs].xBlkIdx_u16;
                    /* Address offset for this adjustment parameter */
                    xOfs_u16 = Avs_AdjValCfgTab_cs[idAvs].xOfs_u16;
                    /* Size of this parameter (in number of bytes) */
                    numBytes_u16 = Avs_AdjValCfgTab_cs[idAvs].numBytes_u16;

                    /* Swap bytes read in MSB first format to the proper endianness before storing */
                    #if CPU_BYTE_ORDER == LOW_BYTE_FIRST
                    {
                        /* Datatype of the adjustment value use for swapping */
                        dataType_u8 = Avs_AdjValCfgTab_cs[idAvs].dataType_u8;

                        /* Swap the byte order before sending it to the EEP */
                        /* Swapping is only needed if the datatype of the element is not uint8/sint8 */
                        index_u16 = 0;
                        if (dataType_u8 == 32)
                        {
                            /* when adjVal is 32bit */
                            while (index_u16 < numBytes_u16)
                            {
                                DiaBas_SwapBytes32(&Avs_AdjValBuf_pu8[index_u16]);
                                index_u16 = index_u16 + 4u;
                            }
                        }
                        else if (dataType_u8 == 16)
                        {
                            /* when adjVal is 16bit */
                            while (index_u16 < numBytes_u16)
                            {
                                DiaBas_SwapBytes16(&Avs_AdjValBuf_pu8[index_u16]);
                                index_u16 = index_u16 + 2u;
                            }
                        }
                        else
                        {
                            /* No swapping needed for uint8/sint8 */
                        }
                    }
                    #endif

                    /* Write the AdjVal which is placed in Avs_AdjValBuf_u8 directly to the EEP medium */
                    stRetEep_u8 = Eep_Write(xBlkIdx_u16, xOfs_u16, numBytes_u16, Avs_AdjValBuf_pu8,
                            stOrder_pu8);


                    /* -------------------- STORE ORDER ACCEPTED FROM EEP? -------------------------------*/
                    /* Check if this order is accepted by interpreting return value of Eep_Write */
                    if (EEP_WRITE_I_ACCEPTED == stRetEep_u8)
                    {
                        /* Write order is accepted from EEP driver. */
                        stStoreValue = AVS_OK;
                    }
                    else
                    {
                        /* Error handling */
                        /* EEP_WRITE_W_FIFO_FULL    - Order-FIFO is full
                           EEP_WRITE_E_WRG_PARAM    - The given parameter list of Eep_Write is wrong.
                           EEP_WRITE_E_SWOFF_ACTIVE - The afterrun state is active */
                        stStoreValue = AVS_NOT_OK;
                        *errorReason = AVS_E_GENERALPROGRAMMINGFAILURE;
                    }
                }
            }

            else
            {
                /* Given index is not supported OR element is volatile */
                stStoreValue = AVS_NOT_SUPPORTED;

                /* Report invalid id error to Det */
                (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_COMDIA_STORE, INVLD_ID_ERR);
            }
        }
    }

    return(stStoreValue);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END


