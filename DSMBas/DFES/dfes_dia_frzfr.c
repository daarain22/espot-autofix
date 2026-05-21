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

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Get pointer to a list with available freeze frame data elements
 * and the number of available data elements.
 *
 * For the selected freeze frame type the number of available data elements is evaluated and the
 * pointer to the calibration data is returned.
 *
 * \param      numSelFrzFr    = selection of freeze frame type
 * \arg                       0 = OBD freeze frame
 * \arg                       1 = extended freeze frame (if existing)
 * \return      number of available signals
 * \retval      *adAvlElm = pointer to element list
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if (DFES_CNF_NUM_FRZFR_DID == 0)
uint DFES_GetFrzFrEnvAvl(       const uint16 ** adAvlElm,
                                uint            numSelFrzFr)
#else
uint DFES_GetFrzFrEnvAvlDid(    const uint16 ** adAvlElm,
                                uint            numSelFrzFr)
#endif
{
     uint32 numLngth;
 #if (DFES_CNF_NUM_FRZFR_DID > 0)
     Dcm_DIDIndexType_tst   idxDid;         /* Index of DID                                 */
 #endif
    uint                    idxRam;         /* index of buffer ram                          */
    uint                    idxParam;       /* index of calibration parameter               */
    uint                    numSizeElm;     /* buffer for freeze frame element list size    */
    uint                    numSizeRAM;     /* buffer for freeze frame ram                  */
    uint16                  numElm;         /* buffer for element number                    */

    if(numSelFrzFr == 0u)
    {
        numSizeElm      = DFES_numSizeFrzFr;
        numSizeRAM      = DFES_numSizeFrzFrRAM;
        idxRam          = 0;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        *adAvlElm       = DFES_adAsgnFrzFrSig;
#else
        *adAvlElm       = DFES_adAsgnFrzFrDid;
#endif
    }
    else
    {
        /* replace by extended freeze frame if available */
        numSizeElm      = DFES_numSizeExtdFrzFr;
        numSizeRAM      = DFES_numSumTotFrzFrRAM;
        idxRam          = DFES_numSizeFrzFrRAM;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        *adAvlElm       = DFES_adAsgnExtdFrzFrSig;
#else
        *adAvlElm       = DFES_adAsgnExtdFrzFrDid;
#endif
    }


    /* evaluate the number of active elements */
    idxParam = 0;

    while(   (idxRam   < numSizeRAM)
           &&(idxParam < numSizeElm))
    {
        numElm   = (*adAvlElm)[idxParam];    /* Get element number from calibration       */

#if (DFES_CNF_NUM_FRZFR_DID == 0)
        /* Get length of signal, not available signals have a length of 0                         */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes       */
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

        if((idxRam + numLngth) <=  numSizeRAM)
        {
            idxRam += (uint)numLngth;
            idxParam ++;        /* select next calibrated value             */
        }
        else
        {
            idxRam = 0xFFFF;    /* leave the loop                           */
        }
    }
    return(idxParam); /* return value is Parameter index, post increment compensates start with 0 */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END




/**
 ***************************************************************************************************
 * Reads stored freeze frame data selected by index of parameter within the calibration list.
 *
 * The parameter list is scanned until the demanded parameter is found. Based on the predecessors
 * and their length the start offset is calculated. Then the bytes are copied. Depending on
 * selected Mode the result is returned as stored(diagnostic scaling) or converted back to
 * internal representation. At the moment Mode 0 is handled as Mode 1, because this makes no
 * big difference. In case of DID usage, Mode is ignored and handled as Mode 1.
 *
 * \param       ptVis          = pointer to the decentral visibility buffer
 * \param       idxEntry / idxVis = index of entry for which data is required
 * \param       idxEnv         = offset of environment data within freeze frame
 * \param       numSelFrzFr    = selection of freeze frame type
 * \arg                       0 = OBD freeze frame
 * \arg                       1 = extended freeze frame (if existing)
 * \param       stMode         = query mode
 * \arg                       DFES_FRZFR_TEST_EXISTENCE (0) Evaluate only return value
 * \arg                       DFES_FRZFR_GET_DIA_DATA   (1) Get data in diagnostic scaling
 * \arg                       DFES_FRZFR_GET_INT_DATA   (2) Get data in internal scaling
 * \return      number of data bytes
 * \retval      *SignalData / *Data    = environment data value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
 #if (DFES_CNF_NUM_FRZFR_DID == 0)
uint DFES_VisGetFrzFrEnvData(const DFES_VisType* ptVis,
                             uint                idxVis,
                             uint                idxEnv,
                             uint                numSelFrzFr,
                             uint                stMode,
                             uint32*             SignalData)
 #else
uint DFES_VisGetFrzFrEnvDataDid(const DFES_VisType* ptVis,
                                uint                idxVis,
                                uint                idxEnv,
                                uint                numSelFrzFr,
                                uint8*              Data)
 #endif
{
    uint32                  numLngth;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
    uint32                  numLngthRef;
    uint32                  valBuf;         /* buffer for assembling the value                    */
#else
    Dcm_DIDIndexType_tst    idxDid;         /* Index of DID                                       */
    uint8*                  DataPtr;
#endif
    const uint16 *          adAvlElm;       /* pointer to start of signal / DID list              */
    uint                    idxEntry;       /* index of DFES line                                 */
    uint                    idxRam;         /* index of buffer ram                                */
    uint                    idxParam;       /* index of calibration parameter                     */
    uint                    numRet;         /* Return value                                       */
    uint                    numSizeSig;     /* buffer for freeze frame signal list size           */
    uint                    numSizeRAM;     /* buffer for freeze frame ram                        */
    uint16                  numElm;         /* buffer for signal number                           */

    /* convert visible index to real entry index */
    idxEntry  = DFES_VisGetEntry(ptVis,idxVis);

    if(numSelFrzFr == 0u)
    {
        numSizeSig      = DFES_numSizeFrzFr;
        numSizeRAM      = DFES_numSizeFrzFrRAM;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        adAvlElm        = DFES_adAsgnFrzFrSig;
#else
        adAvlElm        = DFES_adAsgnFrzFrDid;
#endif
        idxRam          = 0;
    }
    else
    {
        /* replace by extended freeze frame if available */
        numSizeSig      = DFES_numSizeExtdFrzFr;
        numSizeRAM      = DFES_numSumTotFrzFrRAM;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        adAvlElm        = DFES_adAsgnExtdFrzFrSig;
#else
        adAvlElm        = DFES_adAsgnExtdFrzFrDid;
#endif
        idxRam          = DFES_numSizeFrzFrRAM;
    }

    numRet   = 0u;
    idxParam = 0u;

    while(   (idxRam   < numSizeRAM)
          && (idxParam < numSizeSig))
    {
        numElm = adAvlElm[idxParam];    /* Get signal / DID number from calibration             */

#if (DFES_CNF_NUM_FRZFR_DID == 0)
        /* Get length of signal, not available signals have a length of 0                        */
        numLngth = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth = numLngth >> 3;       /* divide by 8 to get number of bytes                   */
#else
        /* Get length of DID data */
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
        if((idxParam >= idxEnv) && ((idxRam + numLngth) <= numSizeRAM))
        {
            numRet = (uint)numLngth;
            /* fetch and copy the value. Value must be copied byte by byte because it may start
               on an odd address or have an odd length */
#if (DFES_CNF_NUM_FRZFR_DID == 0)
            numLngthRef = numLngth;
            valBuf = 0;
            while(numLngth > 0u)
            {
                valBuf |= ((uint)(DFES_FrzFrVal[((idxEntry * (uint)DFES_numSumTotFrzFrRAM)
                                                 + idxRam)]) <<
                                                ((uint16)(numLngthRef - numLngth) << 3u));
                idxRam++;
                numLngth--;
            }
            if(stMode < 2u)
            {
                *SignalData = valBuf;
            }
            else
            {
                /* signal data must be provided in internal scaling,call signals conversion first */
                *SignalData = (uint32) Signals_CnvToInt((sint32) valBuf,
                                                  (Signals_Num_t)numElm,
                                                  SIGNALS_NORM_DIA);
            }
#else
            DataPtr = Data;
            while(numLngth > 0u)
            {
                *DataPtr = (DFES_FrzFrVal[((idxEntry * (uint)DFES_numSumTotFrzFrRAM) + idxRam)]);
                idxRam++;
                DataPtr++;
                numLngth--;
            }
#endif
            /*break  the loop */
            idxRam = 0xFFFF;
        }
        idxRam += (uint)numLngth;
        idxParam++;                     /* select next calibrated value                         */
    }
    return(numRet);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END




/**
 ***************************************************************************************************
 * Access function for data element from the freeze frame.
 *
 * This function checks whether the demanded element is contained within the freeze frame and
 * returns the number of available bytes. Depending on the mode only the availability or also
 * the value is returned. Mode selects also between DIAP and OBD scaling.
 * In case of DID usage, Mode is ignored and handled as Mode 1.
 *
 * \param   ptVis                = pointer to the decentral visibility buffer
 * \param   numSignal / numDid   = number of the requested data element
 * \param   numEntry / idxVis    = entry for which the signal is requested
 * \param   numSelFrzFr = selection of freeze frame type
 * \arg                         0 = OBD freeze frame
 * \arg                         1 = extended freeze frame (if existing)
 * \param      stMode   = query mode
 * \arg                         DFES_FRZFR_TEST_EXISTENCE (0) Evaluate only return value
 * \arg                         DFES_FRZFR_GET_DIA_DATA   (1) Get data in diagnostic scaling
 * \arg                         DFES_FRZFR_GET_INT_DATA   (2) Get data in internal scaling
 * \return     number of data bytes
 * \retval     *SignalData / *Data    = environment data value
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
 #if (DFES_CNF_NUM_FRZFR_DID == 0)
uint DFES_VisGetFrzFrSigData(const DFES_VisType* ptVis,
                             uint                numSignal,
                             uint                idxVis,
                             uint                numSelFrzFr,
                             uint                stMode,
                             uint32*             SignalData)
 #else
uint DFES_VisGetFrzFrDidData(const DFES_VisType* ptVis,
                             uint                numDid,
                             uint                idxVis,
                             uint                numSelFrzFr,
                             uint8*              Data)
 #endif
{
    uint32                  numLngth;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
    uint32                  numLngthRef;
    uint32                  valBuf;         /* buffer for assembling the value                    */
#else
    Dcm_DIDIndexType_tst    idxDid;         /* Index of DID                                       */
    uint8*                  DataPtr;
#endif
    const uint16 *          adAvlElm;       /* pointer to start of signal list                    */
    uint                    idxRam;         /* index of buffer ram                                */
    uint                    idxParam;       /* index of calibration parameter                     */
    uint                    numRet;         /* Return value                                       */
    uint                    numSizeSig ;    /* buffer for freeze frame signal list size           */
    uint                    numSizeRAM ;    /* buffer for freeze frame ram                        */
    uint                    numEntry;       /* index of DFES line                                 */
    uint16                  numElm;         /* buffer for signal / DID number                     */



    /* convert visible index to real entry index */
    numEntry  = DFES_VisGetEntry(ptVis,idxVis);

    if(numSelFrzFr == 0u)
    {
        numSizeSig      = DFES_numSizeFrzFr;
        numSizeRAM      = DFES_numSizeFrzFrRAM;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        adAvlElm        = DFES_adAsgnFrzFrSig;
#else
        adAvlElm        = DFES_adAsgnFrzFrDid;
#endif
        idxRam          = 0;
    }
    else
    {
        /* replace by extended freeze frame if available */
        numSizeSig      = DFES_numSizeExtdFrzFr;
        numSizeRAM      = DFES_numSumTotFrzFrRAM;
#if (DFES_CNF_NUM_FRZFR_DID == 0)
        adAvlElm        = DFES_adAsgnExtdFrzFrSig;
#else
        adAvlElm        = DFES_adAsgnExtdFrzFrDid;
#endif
        idxRam          = DFES_numSizeFrzFrRAM;
    }

    numRet      = 0;
    idxParam    = 0;

    while(  (idxRam   < numSizeRAM)
         && (idxParam < numSizeSig))
    {
        numElm      = adAvlElm[idxParam];            /* Get signal number from calibration      */

#if (DFES_CNF_NUM_FRZFR_DID == 0)
        /* Get length of signal, not available signals have a length of 0                        */
        numLngth    = (uint32)Signals_GetSigLngth((Signals_Num_t)numElm, SIGNALS_NORM_DIA);

        numLngth    = numLngth >> 3u;                 /* divide by 8 to get number of bytes     */
        numLngthRef = numLngth;

        /* check if this is the searched value */
        if((numElm == numSignal)
             &&((idxRam + numLngth) <= numSizeRAM))
        {
            numRet = (uint)numLngth;
            /* fetch and copy the value. Value must be copied byte by byte because it may start
               on an odd address or have an odd length */
            valBuf = 0;
            while(numLngth > 0u)
            {
                valBuf |= ((uint)(DFES_FrzFrVal[((numEntry * (uint)DFES_numSumTotFrzFrRAM)
                                                 + idxRam )]) <<
                                                 ((uint16)(numLngthRef - numLngth) << 3u));
                idxRam++;
                numLngth--;
            }
            if(stMode < 2u)
            {
                *SignalData = valBuf;
            }
            else
            {
                /* signal data must be provided in internal scaling,call signals conversion first */
                *SignalData = (uint32) Signals_CnvToInt((sint32) valBuf,
                                                        (Signals_Num_t)numElm,
                                                        SIGNALS_NORM_DIA);
            }
#else
        /* Get length of DID data */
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

        /* check if this is the searched value */
        if((numElm == numDid) && ((idxRam + numLngth) <= numSizeRAM))
        {
            numRet = (uint)numLngth;
            /* fetch and copy the value. Value must be copied byte by byte because it may start
               on an odd address or have an odd length */
            DataPtr = Data;
            while(numLngth > 0u)
            {
                *DataPtr = (DFES_FrzFrVal[((numEntry * (uint)DFES_numSumTotFrzFrRAM) + idxRam)]);
                idxRam++;
                DataPtr++;
                numLngth--;
            }
#endif

            /*break  the loop */
            idxRam = 0xFFFF;
        }
        idxRam += (uint)numLngth;
        idxParam++;                                   /* select next calibrated value           */
    }
    return(numRet);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
