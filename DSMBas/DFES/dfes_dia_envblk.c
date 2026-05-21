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

#include "common.h"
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

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/**
 ***************************************************************************************************
 * Get the number of available check specific environment conditions and a pointer to a list.
 *
 * For the given entry number the assigned DFC is evaluated and for this DFC the number of
 * available env elements is calculated (dependent on the data length). The memory usage of a
 * possible common env data calibration is considered.
 * Furthermore the calibration list is returned by the pointer reference.
 *
 * \param        ptVis         = pointer to the decentral visibility buffer
 * \param        idxEntry / idxVis
 * \return       number of available env data elements
 * \retval       *adAvlElm = pointer which is set to start of calibration list
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DFES_CNF_NUM_CMNENV_ELM == 0)
 #if (DFES_CNF_NUM_ENV_DID == 0)
uint DFES_VisGetSvcEnvAvl(   const DFES_VisType* ptVis
                           , uint            idxVis
                           , const uint16 ** adAvlElm )
 #else
uint DFES_VisGetSvcEnvAvlDid(const DFES_VisType* ptVis,
                             uint                idxVis,
                             const uint16 **     adAvlElm)
 #endif
#else

  #if (DFES_CNF_NUM_ENV_DID == 0)
uint DFES_VisGetSvcEnvAvlDfc(const DFES_VisType* ptVis
                            , uint            idxVis
                            , const uint16 ** adAvlElm )
  #else
uint DFES_VisGetSvcEnvAvlDfcDid(const DFES_VisType* ptVis,
                                 uint                idxVis,
                                 const uint16 **     adAvlElm)
  #endif

#endif
{
#if (DFES_CNF_NUM_ENV_DID > 0)
    Dcm_DIDIndexType_tst    idxDid;          /* Index of DID                                      */
#endif
    uint32                  numLngth;
    uint                    idxEntry;        /* index of DFES line */
    uint                    numCheck;        /* buffer for check number                           */
    uint                    idxRam;          /* index of buffer ram                               */
    uint                    idxParam;        /* index of calibration parameter                    */
    uint16                  numElm;          /* buffer for elements number                        */


    /* convert visible index to real entry index */
    idxEntry  = DFES_VisGetEntry(ptVis,idxVis);

    numCheck = DFES_numDFC[idxEntry];
    /* get environment record number from check specific environment reference calibration
       then add offset to table start address */
    /* MISRA RULE 101 VIOLATION: usage of pointer arithmetic  */
#if (DFES_CNF_NUM_ENV_DID == 0)
    *adAvlElm = DFES_GetAdEnv() + (DFES_numSizeEnv * (DFES_GetEnvRef(numCheck)));
#else
    *adAvlElm = DFES_GetAdEnvDid() + (DFES_numSizeEnv * (DFES_GetEnvRef(numCheck)));
#endif

    /* evaluate the number of active elements */
    idxRam   = DFES_xAsgnEnvAllDataSize;     /* memory spent by common element calibration */
    idxParam = 0;

    while(   (idxRam < (uint)DFES_numSizeEnvRAM)
           &&(idxParam < (uint)DFES_numSizeEnv))
    {
        numElm   = (*adAvlElm)[idxParam];    /* Get element number from calibration        */

#if (DFES_CNF_NUM_ENV_DID == 0)
        /* Get length of signal, not available signals have a length of 0                  */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;           /* divide by 8 to get number of bytes          */
#else
        /* Get length of DID */
        if(E_OK != Dcm_GetIndexOfDID(numElm, &idxDid))
        {
            numLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
        {
            numLngth = 0;
        }
        else
        {
        }
#endif

        if((idxRam + numLngth) <=  (uint)DFES_numSizeEnvRAM)
        {
            idxRam += (uint)numLngth;
            idxParam ++;                              /* select next calibrated value             */
        }
        else
        {
            idxRam = 0xFFFF;                          /* leave the loop                           */
        }
    }
    return(idxParam); /* return value is Parameter index, post increment compensates start with 0 */
}



#if (DFES_CNF_NUM_CMNENV_ELM > 0) /* switch existence of API */
/**
 ***************************************************************************************************
 * Get the number of available common environment conditions and a pointer to the list.
 *
 * Evaluate the number of common env elements (dependent on the data length). Furthermore the
 * calibration list is returned by the pointer reference.
 *
 * \param        ptVis         = pointer to the decentral visibility buffer
 * \param        idxEntry / idxVis
 * \return       number of available env data elements
 * \retval       *adAvlElm = pointer which is set to start of calibration list
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DFES_NUM_COMMON_ENV_DID == 0)
uint DFES_VisGetSvcEnvAvlCmn(const DFES_VisType* ptVis
                          , uint            idxVis
                          , const uint16 ** adAvlElm )
#else
uint DFES_VisGetSvcEnvAvlCmnDid(const DFES_VisType* ptVis,
                               uint                idxVis,
                               const uint16 **     adAvlElm)
#endif
{
#if (DFES_CNF_NUM_ENV_DID > 0)
    Dcm_DIDIndexType_tst    idxDid;          /* Index of DID                                      */
#endif
    uint32                  numLngth;
    uint                    idxRam;          /* index of buffer ram                               */
    uint                    idxParam;        /* index of calibration parameter                    */
    uint16                  numElm;          /* buffer for elements number                        */


    /* idxVis and ptVis are ignored */
    PARAM_UNUSED(ptVis);
    PARAM_UNUSED(idxVis);

#if (DFES_NUM_COMMON_ENV_DID == 0)
    *adAvlElm = &DFES_xAsgnEnvAllSetsSig_CA[0];
#else
    *adAvlElm = &DFES_xAsgnEnvAllSetsDid_CA[0];
#endif

    /* evaluate the number of active elements */
    idxRam   = 0;
    idxParam = 0;

    while(   (idxRam < (uint)DFES_numSizeEnvRAM)
           &&(idxParam < (uint)DFES_CNF_NUM_CMNENV_ELM))
    {
        numElm   = (*adAvlElm)[idxParam];    /* Get element number from calibration       */

#if (DFES_NUM_COMMON_ENV_DID == 0)
        /* Get length of signal, not available signals have a length of 0                 */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes                 */
#else
        /* Get length of DID */
        if(E_OK != Dcm_GetIndexOfDID(numElm, &idxDid))
        {
            numLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
        {
            numLngth = 0;
        }
        else
        {
        }
#endif

        if((idxRam + numLngth) <=  (uint)DFES_numSizeEnvRAM)
        {
            idxRam += (uint)numLngth;
            idxParam ++;                              /* select next calibrated value             */
        }
        else
        {
            idxRam = 0xFFFF;                          /* leave the loop                           */
        }
    }
    return(idxParam); /* return value is Parameter index, post increment compensates start with 0 */
}
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Get the number of available environment blocks.
 *
 * This function simply returns the configuration value.
 *
 * \return             Number of available blocks.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetSvcEnvBlkAvl( void )
{
    return(DFES_numEnvBlk);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Get the dfc specific environment data for a specified entry, block and offset.
 *
 * Because the environment conditions are stored in diagnostic interface scaling, the values can
 * be used direct. But the for access to the data the start address must be calculated from the
 * length of the previous bytes. The memory usage of a possible common env data calibration
 * is considered. In case of DID usage, Mode is ignored and handled as Mode 1.
 *
 * \param       ptVis    = pointer to the decentral visibility buffer
 * \param       idxEntry / idxVis
 * \param       numBlk
 * \param       idxBlk
 * \param       stMode  only relevant for signal interface
 * \return      valid bytes of return value, if not available 0
 * \retval      *SignalData / *Data
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if (DFES_CNF_NUM_CMNENV_ELM == 0)
 #if (DFES_CNF_NUM_ENV_DID == 0)
uint DFES_VisGetSvcEnvData(const DFES_VisType* ptVis
                           , uint      idxVis
                           , uint      numBlk
                           , uint      idxBlk
                           , uint      stMode
                           , uint32 *  SignalData )
 #else
uint DFES_VisGetSvcEnvDataDid(const DFES_VisType*   ptVis,
                              uint                  idxVis,
                              uint                  numBlk,
                              uint                  idxBlk,
                              uint8*                Data)

 #endif
#else
  #if (DFES_CNF_NUM_ENV_DID == 0)
uint DFES_VisGetSvcEnvDataDfc(const DFES_VisType* ptVis
                           , uint      idxVis
                           , uint      numBlk
                           , uint      idxBlk
                           , uint      stMode
                           , uint32 *  SignalData )
  #else
uint DFES_VisGetSvcEnvDataDfcDid(const DFES_VisType*   ptVis,
                              uint                  idxVis,
                              uint                  numBlk,
                              uint                  idxBlk,
                              uint8*                Data)
  #endif
#endif
{
#if (DFES_CNF_NUM_ENV_DID == 0)
    uint32                  valBuf;        /* buffer for assembling the value                     */
    uint32                  numLngthRef;
#else
    Dcm_DIDIndexType_tst    idxDid;        /* Index of DID                                        */
    uint8*                  DataPtr;
#endif
    const uint16 *          adAvlElm;      /* pointer to start of element list                    */
    uint32                  numLngth;
    uint                    numCheck;      /* buffer for check number                             */
    uint                    idxRam;        /* index of buffer ram                                 */
    uint                    idxParam;      /* index of calibration parameter                      */
    uint                    numRet;        /* Return value                                        */
    uint                    idxStrt;       /* Start index for environment block                   */
    uint                    idxEntry;      /* index of DFES line */
    uint16                  numElm;        /* buffer for element number                           */


    /* convert visible index to real entry index */
    idxEntry  = DFES_VisGetEntry(ptVis,idxVis);

    /* limit block number according frequency counter */
    numBlk = (uint)SrvB_Min_U32((uint32)numBlk,(uint32)((uint)DFES_ctFrq[idxEntry] - 1u));

    numRet = 0;
    numCheck = DFES_numDFC[idxEntry];
    /* get environment record number from check specific environment reference calibration
       then add offset to table start address */
    /* MISRA RULE 101 VIOLATION: usage of pointer arithmetic  */
#if (DFES_CNF_NUM_ENV_DID == 0)
    adAvlElm = DFES_GetAdEnv() + (DFES_numSizeEnv * (DFES_GetEnvRef(numCheck)));
#else
    adAvlElm = DFES_GetAdEnvDid() + (DFES_numSizeEnv * (DFES_GetEnvRef(numCheck)));
#endif

    /* evaluate the number of active elements */
    idxRam   = DFES_xAsgnEnvAllDataSize; /* memory spent by common element calibration */
    idxParam = 0;
    idxStrt  = (((idxEntry * (uint)DFES_numEnvBlk) + numBlk) * (uint)DFES_numSizeEnvRAM  );

    while(   (idxRam < (uint)DFES_numSizeEnvRAM)
           &&(idxParam < (uint)DFES_numSizeEnv))
    {
        numElm   = adAvlElm[idxParam];   /* Get element number from calibration */

#if (DFES_CNF_NUM_ENV_DID == 0)
        /* Get length of signal, not available signals have a length of 0                         */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes       */
        numLngthRef = numLngth;
#else
        if(E_OK != Dcm_GetIndexOfDID(numElm, &idxDid))
        {
            numLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
        {
            numLngth = 0;
        }
        else
        {
        }
#endif
        /* check if this is the searched value */
        if(    (idxParam >= idxBlk)
            && ((idxRam + numLngth) <= (uint)DFES_numSizeEnvRAM))
        {
            numRet = (uint)numLngth;
            /* fetch and copy the value. Value must be copied byte by byte because it may start
               on an odd address or have an odd length */
#if (DFES_CNF_NUM_ENV_DID == 0)
            valBuf = 0;
            while(numLngth > 0u)
            {
                valBuf |= ((uint)(DFES_EnvBlock[(idxStrt + idxRam )]) <<
                                                                ((numLngthRef - numLngth) << 3u));
                idxRam ++;
                numLngth --;
            }
            if(stMode < 2u)
            {
                *SignalData = valBuf;
            }
            else
            {
                /* signal data must be provided in internal scaling, call signals conversion first*/
                *SignalData = (uint32) Signals_CnvToInt((sint32) valBuf
                                                        , (Signals_Num_t)numElm
                                                        , SIGNALS_NORM_DIA);

            }
#else
            DataPtr = Data;
            while(numLngth > 0u)
            {
                *DataPtr = (uint8)(DFES_EnvBlock[(idxStrt + idxRam )]);
                idxRam++;
                DataPtr++;
                numLngth --;
            }
#endif
            /*break  the loop */
            idxRam = 0xFFFF;
        }
        idxRam += (uint)numLngth;
        idxParam ++;    /* select next calibrated value             */
    }
    return(numRet);
}



#if (DFES_CNF_NUM_CMNENV_ELM > 0) /* switch existence of API */
/**
 ***************************************************************************************************
 * Get the common environment data for a specified entry, block and offset.
 *
 * Because the environment conditions are stored in diagnostic interface scaling, the values can
 * be used direct. But the for access to the data the start address must be calculated from the
 * length of the previous bytes.
 * In case of DID usage, Mode is ignored and handled as Mode 1.
 *
 * \param       ptVis    = pointer to the decentral visibility buffer
 * \param       idxEntry / idxVis
 * \param       numBlk
 * \param       idxBlk
 * \param       stMode  only relevant for signal interface
 * \return      valid bytes of return value, if not available 0
 * \retval      *SignalData / *Data
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DFES_NUM_COMMON_ENV_DID == 0)
uint DFES_VisGetSvcEnvDataCmn(const DFES_VisType* ptVis
                         , uint      idxVis
                         , uint      numBlk
                         , uint      idxBlk
                         , uint      stMode
                         , uint32 *  SignalData )
#else
uint DFES_VisGetSvcEnvDataCmnDid(const DFES_VisType*   ptVis,
                            uint                  idxVis,
                            uint                  numBlk,
                            uint                  idxBlk,
                            uint8*                Data)
#endif
{
    const uint16 *          adAvlElm;       /* pointer to start of element list                   */
    uint32                  numLngth;
#if (DFES_CNF_NUM_ENV_DID == 0)
    uint32                  valBuf;         /* buffer for assembling the value                    */
    uint                    numLngthRef;
#else
    Dcm_DIDIndexType_tst    idxDid;         /* Index of DID                                       */
    uint8*                  DataPtr;
#endif
    uint                    idxEntry;       /* index of DFES line */
    uint                    idxRam;         /* index of buffer ram                                */
    uint                    idxParam;       /* index of calibration parameter                     */
    uint                    numRet;         /* Return value                                       */
    uint                    idxStrt;        /* Start index for environment block                  */
    uint16                  numElm;         /* buffer for element number                          */

    /* convert visible index to real entry index */
    idxEntry  = DFES_VisGetEntry(ptVis,idxVis);

    /* limit block number according frequency counter */
    numBlk = (uint)SrvB_Min_U32((uint32)numBlk,(uint32)((uint)DFES_ctFrq[idxEntry] - 1u));
    numRet = 0;

#if (DFES_NUM_COMMON_ENV_DID == 0)
    adAvlElm = &DFES_xAsgnEnvAllSetsSig_CA[0];
#else
    adAvlElm = &DFES_xAsgnEnvAllSetsDid_CA[0];
#endif

    /* evaluate the number of active elements */
    idxRam   = 0;
    idxParam = 0;
    idxStrt  = (((idxEntry * (uint)DFES_numEnvBlk) + numBlk) * (uint)DFES_numSizeEnvRAM  );

    while(   (idxRam < (uint)DFES_numSizeEnvRAM)
           &&(idxParam < (uint)DFES_CNF_NUM_CMNENV_ELM))
    {
        numElm   = adAvlElm[idxParam];   /* Get element number from calibration */

#if (DFES_NUM_COMMON_ENV_DID == 0)
        /* Get length of signal, not available signals have a length of 0                         */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes       */
        numLngthRef = (uint)numLngth;
#else
        if(E_OK != Dcm_GetIndexOfDID(numElm, &idxDid))
        {
            numLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numElm))
        {
            numLngth = 0;
        }
        else
        {
        }
#endif
        /* check if this is the searched value */
        if(    (idxParam >= idxBlk)
            && ((idxRam + numLngth) <= (uint)DFES_numSizeEnvRAM))
        {
            numRet = (uint)numLngth;
            /* fetch and copy the value. Value must be copied byte by byte because it may start
               on an odd address or have an odd length */
#if (DFES_NUM_COMMON_ENV_DID == 0)
            valBuf = 0;
            while(numLngth > 0u)
            {
                valBuf |= ((uint)(DFES_EnvBlock[(idxStrt + idxRam )]) <<
                                                                ((numLngthRef - numLngth) << 3u));
                idxRam ++;
                numLngth --;
            }
            if(stMode < 2u)
            {
                *SignalData = valBuf;
            }
            else
            {
                /* signal data must be provided in internal scaling, call signals conversion first*/
                *SignalData = (uint32) Signals_CnvToInt((sint32) valBuf
                                                        , (Signals_Num_t)numElm
                                                        , SIGNALS_NORM_DIA);

            }
#else
            DataPtr = Data;
            while(numLngth > 0u)
            {
                *DataPtr = (uint8)(DFES_EnvBlock[(idxStrt + idxRam )]);
                idxRam++;
                DataPtr++;
                numLngth --;
            }
#endif
            /*break  the loop */
            idxRam = 0xFFFF;
        }
        idxRam += (uint)numLngth;
        idxParam ++;    /* select next calibrated value             */
    }
    return(numRet);
}
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * Get the byte length of signal/DID values starting with value of first element (SigIdAr[0])
 * up and including to value of index specified element (SigIdAr[idxlookup]).
 *
 * Signals / DIDs have variable size - therefore no immediate access to the stored data is possible.
 * To read a certain element the length of all preceding elements must be summed up.
 * This internal function supports the computation of the position and is prepared to work with
 * different elements arrays (common elements and DFC specific elements).
 * If the referenced element (defined by idxLookUp) does not fit completely in in length the
 * returned index is above length
 * [size of environment data less than 0x7FFF!].
 *
 * \param       SigIdAr[]   array containing list elements (snapshot stored in data)
 * \param       idxLookUp   index of element in SigIdAr[] which position is looked up
 * \param       length      valid size of data[]
 * \return      index of first byte position after elements value of index specified element
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if (DFES_NUM_COMMON_ENV_SIGNALS > 0)
uint DFES_GetSvcEnvDatLen( uint16 const  SigIdAr[]
                           , uint        idxLookUp
                           , uint        length)
{
    uint     idxParam;           /* running index of calibration parameter  SigIdAr[]             */
    uint     idxRam;             /* index of data buffer data[]                                   */
    uint     numSig;             /* buffer for signal number                                      */
    uint     numLngth;           /* size of current signal (first bits then bytes)                */

    /* loop over all previous and current signal and accumulate size                              */
    idxRam   = 0;

    /* calling function must assert that idxLookUp inside SigIdAr[]                               */
    for (idxParam = 0; idxParam <= idxLookUp; idxParam++)
    {
        numSig   = SigIdAr[idxParam];                 /* Get signal number from calibration       */

        /* Get length of signal, not available signals have a length of 0                         */
        numLngth = (uint)Signals_GetSigLngth((Signals_Num_t)numSig, SIGNALS_NORM_DIA);

        /* attention: not byte aligned signals sizes are truncated!
         * -> only byte aligned signals supported           */
        /* (((x)+7) << 3) to support all signals */
        numLngth = numLngth >> 3;                     /* divide by 8 to get number of bytes       */
        idxRam += numLngth;
    }
    /* The end of the referenced signal in data is computed.
     * If the complete signal fits within length - return occupied length (expected case)
     * If the complete signal doesn't fit        - return extreme large number (overflow case)    */
    if (idxRam > length)
    {
        /* defined this way to avoid overflow in calling function
         * as long as (DFES_NUM_ENV_BYT < 0x7FFF) return value > length or DFES_NUM_ENV_BYT
         * which is definitely true (timing, resources otherwise way too expensive...)            */
        idxRam = 0xFFFFu - DFES_NUM_ENV_BYT;
    }
    return(idxRam);
}
#endif

#if (DFES_NUM_COMMON_ENV_DID > 0)
uint DFES_GetSvcEnvDatLenDid(uint16 const   DidAr[],
                             uint           idxLookUp,
                             uint           length)
{
    Dcm_DIDIndexType_tst    idxDid;    /* Index of DID                                            */
    uint32                  numLngth;  /* size of current signal (first bits then bytes)          */
    uint                    idxParam;  /* running index of calibration parameter  DidAr[]         */
    uint                    idxRam;    /* index of data buffer data[]                             */
    uint16                  numDid;    /* buffer for DID number                                   */

    /* loop over all previous and current DIDs and accumulate size                              */
    idxRam = 0;

    /* calling function must assert that idxLookUp inside DidAr[]                                 */
    for (idxParam = 0; idxParam <= idxLookUp; idxParam++)
    {
        numDid = DidAr[idxParam]; /* Get DID number from calibration                              */

        if(E_OK != Dcm_GetIndexOfDID(numDid, &idxDid))
        {
            numLngth = 0;
        }
        else if(E_OK != Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numDid))
        {
            numLngth = 0;
        }
        else
        {
        }
        idxRam += (uint)numLngth;
    }
    /* The end of the referenced DID in data is computed.
     * If the complete DID fits within length - return occupied length (expected case)
     * If the complete DID doesn't fit        - return extreme large number (overflow case)    */
    if (idxRam > length)
    {
        /* defined this way to avoid overflow in calling function
         * as long as (DFES_NUM_ENV_BYT < 0x7FFF) return value > length or DFES_NUM_ENV_BYT
         * which is definitely true (timing, resources otherwise way too expensive...)            */
        idxRam = 0xFFFFu - DFES_NUM_ENV_BYT;
    }
    return(idxRam);
}
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


