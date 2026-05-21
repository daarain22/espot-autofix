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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#if (DFES_CNF_NUM_ENV_DID == 0)
  #define DFES_CNF_NUM_ENV_ELM DFES_CNF_NUM_ENV_SIG
  #define DFES_CNF_NUM_CMNENV_ELM DFES_NUM_COMMON_ENV_SIGNALS
#else
  #define DFES_CNF_NUM_ENV_ELM DFES_CNF_NUM_ENV_DID
  #define DFES_CNF_NUM_CMNENV_ELM DFES_NUM_COMMON_ENV_DID
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Read current values of the signals which are part of a given environmental class
 *
 * param            xSet: Environmental class number
 * param            adBuffer: pointer to a buffer where the signal values will be written
 * param            sizeBuffer: Size of the buffer in bytes
 * param            numSignals: Number of element values returned in the buffer
 * param            adAvlSignals: Pointer to the element calibration array of the Env Class xSet
 * \return          OK, XSetNotSupported, BufferTooSmall
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if (DFES_CNF_NUM_CMNENV_ELM == 0)
uint DFES_GetActEnvData(        uint        xSet
                        ,       uint8  *    adBuffer
                        ,       uint8       sizeBuffer
                        ,       uint8  *    numSignals
                        , const uint16 **   adAvlSignals
                       )
#else
uint DFES_GetActEnvDataDfc(     uint        xSet
                        ,       uint8  *    adBuffer
                        ,       uint8       sizeBuffer
                        ,       uint8  *    numSignals
                        , const uint16 **   adAvlSignals
                       )
#endif
{
#if (DFES_CNF_NUM_ENV_DID == 0)
    uint32                  valBuf;         /* Temporary buffer to store the value of the signal  */
    uint                    sigLngth;       /* Length of the current signal                       */
#else
    Dcm_DIDIndexType_tst    idxElm;         /* Index of DID                                       */
    uint32                  didLngth;       /* Length of the current signal                       */
#endif
    uint                    idxRam;         /* Index of buffer RAM                                */
    uint                    idxParam;       /* Index of calibration parameter array               */
    uint                    retVal;         /* Return value                                       */
    uint                    elmLngthTotal;  /* Total length of all the signals                    */
    bool                    flag;           /* Flag to break the loop                             */



    idxRam        = 0;
    idxParam      = 0;
    elmLngthTotal = 0;
    flag          = TRUE;
    retVal        = DFES_ENVDATA_CLS_INVLD;

    /* If a valid environment class number */
    if(xSet < (uint)DSM_CNF_NUM_ENV_CLASSES)
    {
        retVal = DFES_ENVDATA_OK;

        /* Get the address of the calibration array */
#if (DFES_CNF_NUM_ENV_DID == 0)
        *adAvlSignals = DFES_GetAdEnv() + (DFES_CNF_NUM_ENV_SIG * xSet);

        while((idxParam < (uint)DFES_CNF_NUM_ENV_SIG) &&
              (flag != FALSE))
        {
            sigLngth = (uint)Signals_GetSigLngth((Signals_Num_t)(*adAvlSignals)[idxParam],
                                                 SIGNALS_NORM_DIA);

            sigLngth = sigLngth >> 3;    /* Length in bits converted to bytes */
            elmLngthTotal += sigLngth;

            /* If there is space in the buffer and the signal is a part of stored env data */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand contains no side effects, only status query */
            if((elmLngthTotal <= (uint)sizeBuffer) &&
               (elmLngthTotal <= (uint)SrvB_Sub_U32U32_U16((uint32)DFES_CNF_NUM_ENV_BYTES, (uint32)DFES_xAsgnEnvAllDataSize)))
            {
                valBuf   = (uint32) (Signals_Get((Signals_Num_t)(*adAvlSignals)[idxParam],
                                                 SIGNALS_NORM_DIA));
                /* Fill the buffer byte by byte, in Big Endian format i.e., Most significant bytes
                   followed by least significant bytes */
                while(sigLngth > 0)
                {
                    adBuffer[idxRam] =  (uint8)((valBuf) >> ((0x08 * (sigLngth-1)) & 0xFF));
                    sigLngth--;
                    idxRam++;
                }
#else /* #if (DFES_CNF_NUM_ENV_DID == 0) */
        *adAvlSignals = DFES_GetAdEnvDid() + (DFES_CNF_NUM_ENV_DID * xSet);


        while((idxParam < (uint)DFES_CNF_NUM_ENV_DID) &&
              (flag != FALSE))
        {
            if(E_OK != Dcm_GetIndexOfDID((*adAvlSignals)[idxParam], &idxElm))
            {
                didLngth = 0;
            }
            else if(E_OK != Dcm_GetLengthOfDIDIndex(idxElm, &didLngth, (*adAvlSignals)[idxParam]))
            {
                didLngth = 0;
            }
            else
            {
            }
            elmLngthTotal += (uint)didLngth;

            /* If there is space in the buffer and the signal is a part of stored env data */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand contains no side effects, only status query */
            if((elmLngthTotal <= (uint)sizeBuffer) &&
               (elmLngthTotal <= (uint)SrvB_Sub_U32U32_U16((uint32)DFES_CNF_NUM_ENV_BYTES, (uint32)DFES_xAsgnEnvAllDataSize)))
            {
                if(didLngth > 0)  /* If a valid DID with non-zero length is found */
                {
                    if(E_OK == Dcm_GetDIDData(&idxElm, &adBuffer[idxRam])) /* Read DID value */
                    {
                        ;
                    }
                    else
                    {
                        uint32 fillByte;
                        for(fillByte = 0; fillByte < didLngth; fillByte++)
                        {
                            adBuffer[(idxRam+fillByte)] = 0xFF;
                        }
                    }

                    /* Buffer has been filled (maybe with replacement value) */
                    idxRam += (uint)didLngth;
                }
#endif /* #if (DFES_CNF_NUM_ENV_DID == 0) */
                idxParam ++;        /* To get next signal */
            }
            else
            {
                /* No more work, break the loop */
                flag = FALSE;

                /* There is not enough space in the buffer for the signal but the env block is big
                   enough to store it => Buffer overflow */
                if((elmLngthTotal > (uint)sizeBuffer) &&
                   (elmLngthTotal <= (uint)DFES_CNF_NUM_ENV_BYTES))
                {
                    /* Not enough space, Buffer overflow */
                    retVal = DFES_ENVDATA_BUF_OVRFLW;

                    idxParam = 0u;
                }
            }
        }
    }

    *numSignals = (uint8)idxParam;

    return (retVal);
}



#if (DFES_CNF_NUM_CMNENV_ELM > 0) /* switch existence of API */
/**
 ***************************************************************************************************
 * Read current values of the signals which are part of common environmental class
 *
 * param            adBuffer: pointer to a buffer where the signal values will be written
 * param            sizeBuffer: Size of the buffer in bytes
 * param            numSignals: Number of element values returned in the buffer
 * param            adAvlSignals: Pointer to the common element calibration array for env
 * \return          OK, BufferTooSmall
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint DFES_GetActEnvDataCmn(     uint8  *    adBuffer
                        ,       uint8       sizeBuffer
                        ,       uint8  *    numSignals
                        , const uint16 **   adAvlSignals
                       )
{
#if (DFES_CNF_NUM_ENV_DID == 0)
    uint32                  valBuf;         /* Temporary buffer to store the value of the signal    */
    uint                    sigLngth;       /* Length of the current signal                         */
#else
    Dcm_DIDIndexType_tst    idxElm;         /* Index of DID                                         */
    uint32                  didLngth;       /* Length of the current signal                         */
#endif
    uint                    idxRam;         /* Index of buffer RAM                                  */
    uint                    idxParam;       /* Index of calibration parameter array                 */
    uint                    retVal;         /* Return value                                         */
    uint                    elmLngthTotal;  /* Total length of all the signals                      */
    bool                    flag;           /* Flag to break the loop                               */

    idxRam        = 0;
    idxParam      = 0;
    elmLngthTotal = 0;
    flag          = TRUE;
    retVal = DFES_ENVDATA_OK;

#if (DFES_NUM_COMMON_ENV_DID == 0)
    *adAvlSignals = &DFES_xAsgnEnvAllSetsSig_CA[0];

    while((idxParam < (uint)DFES_CNF_NUM_CMNENV_ELM) &&
          (flag != FALSE))
    {
        sigLngth = (uint)Signals_GetSigLngth((Signals_Num_t)(*adAvlSignals)[idxParam],
                                             SIGNALS_NORM_DIA);

        sigLngth = sigLngth >> 3;    /* Length in bits converted to bytes */
        elmLngthTotal += sigLngth;

        /* If there is space in the buffer and the signal is a part of stored env data */
        if((elmLngthTotal <= (uint)sizeBuffer) &&
           (elmLngthTotal <= (uint)DFES_CNF_NUM_ENV_BYTES))
        {
            valBuf   = (uint32) (Signals_Get((Signals_Num_t)(*adAvlSignals)[idxParam],
                                             SIGNALS_NORM_DIA));
            /* Fill the buffer byte by byte, in Big Endian format i.e., Most significant bytes
               followed by least significant bytes */
            while(sigLngth > 0)
            {
                adBuffer[idxRam] =  (uint8)((valBuf) >> ((0x08 * (sigLngth-1)) & 0xFF));
                sigLngth--;
                idxRam++;
            }
#else /* #if (DFES_NUM_COMMON_ENV_DID == 0) */
    *adAvlSignals = &DFES_xAsgnEnvAllSetsDid_CA[0];


    while((idxParam < (uint)DFES_CNF_NUM_CMNENV_ELM) &&
          (flag != FALSE))
    {
        if(E_OK != Dcm_GetIndexOfDID((*adAvlSignals)[idxParam], &idxElm))
        {
            didLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxElm, &didLngth, (*adAvlSignals)[idxParam]))
        {
            didLngth = 0;
        }
        else
        {
        }
        elmLngthTotal += (uint)didLngth;

        /* If there is space in the buffer and the signal is a part of stored env data */
        if((elmLngthTotal <= (uint)sizeBuffer) &&
           (elmLngthTotal <= (uint)DFES_CNF_NUM_ENV_BYTES))
        {
            if(didLngth > 0) /* If a valid DID with non-zero length is found */
            {
                if(E_OK == Dcm_GetDIDData(&idxElm, &adBuffer[idxRam])) /* Read DID value */
                {
                    ;
                }
                else
                {
                    uint32 fillByte;
                    for(fillByte = 0; fillByte < didLngth; fillByte++)
                    {
                        adBuffer[(idxRam+fillByte)] = 0xFF;
                    }
                }

                /* Buffer has been filled (maybe with replacement value) */
                idxRam += (uint)didLngth;
            }
#endif /* #if (DFES_NUM_COMMON_ENV_DID == 0) */
            idxParam ++;        /* To get next signal */
        }
        else
        {
            /* No more work, break the loop */
            flag = FALSE;

            /* There is not enough space in the buffer for the signal but the env block is big
               enough to store it => Buffer overflow */
            if((elmLngthTotal > (uint)sizeBuffer) &&
               (elmLngthTotal <= (uint)DFES_CNF_NUM_ENV_BYTES))
            {
                /* Not enough space, Buffer overflow */
                retVal = DFES_ENVDATA_BUF_OVRFLW;

                idxParam = 0u;
            }
        }
    }

    *numSignals = (uint8)idxParam;

    return (retVal);
}
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
