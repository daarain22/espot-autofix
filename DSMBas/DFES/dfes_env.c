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

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault code memory (fcm) - handle of a new report
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


__PRAGMA_USE__dsm__1_5ms__constant__arr8__START
/* data state machine is a constant table
 * newState = DFES_stMacData [oldState + inputTrigger]
 */
const uint8 DFES_stMacData[DFES_DATA_NR_STATES * DFES_DATA_NR_TRIGGER] =
{
        /* DFES_ST_DATA_ERASED                        */
          DFES_ST_DATA_ERASED                    ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV    ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERASED                    ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_ERASED                    ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV         */
          DFES_ST_DATA_ERASED                    ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV    ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV     ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV     ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_FRZONLY                       */
          DFES_ST_DATA_FRZONLY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV    ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERASED                    ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_ERASED                    ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ                 ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV        */
          DFES_ST_DATA_FRZONLY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV    ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV     ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV     ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOW                        */
          DFES_ST_DATA_SHADOW                    ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOW                    ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW                    ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV         */
          DFES_ST_DATA_SHADOW                    ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWFRZ                     */
          DFES_ST_DATA_SHADOWFRZ                 ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOW                    ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ                 ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV      */
          DFES_ST_DATA_SHADOWFRZ                 ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWOK                      */
          DFES_ST_DATA_SHADOWOK                  ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV       */
          DFES_ST_DATA_SHADOWOK                  ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWOKFRZ                 */
          DFES_ST_DATA_SHADOWOKFRZ               ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK                  ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ                 ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV    */
          DFES_ST_DATA_SHADOWOKFRZ               ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV   ,  /* 3 = PASSED    */
          DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV  ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_OKENTRY                       */
          DFES_ST_DATA_OKENTRY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_OKENTRY                   ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_OKENTRY                   ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY                   ,  /* 3 = PASSED    */
          DFES_ST_DATA_OKENTRY                   ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK      ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_OKENTRY_ACTSEQ_LCK            */
          DFES_ST_DATA_OKENTRY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK        ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK        ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK        ,  /* 3 = PASSED    */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK        ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK    */
          DFES_ST_DATA_OKENTRY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK,  /* 3 = PASSED    */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK    */
          DFES_ST_DATA_OKENTRY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK,  /* 3 = PASSED    */
          DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK        */
          DFES_ST_DATA_OKENTRY                   ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK    ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK    ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK    ,  /* 3 = PASSED    */
          DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK    ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK      ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERROR                         */
          DFES_ST_DATA_ERROR                     ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_ERROR                     ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERROR                     ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY                   ,  /* 3 = PASSED    */
          DFES_ST_DATA_ERROR                     ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR                     ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERROR_ACTSEQ_LCK              */
          DFES_ST_DATA_ERROR                     ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK        ,  /* 3 = PASSED    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK          ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK      */
          DFES_ST_DATA_ERROR                     ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK,  /* 3 = PASSED    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK      */
          DFES_ST_DATA_ERROR                     ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK,  /* 3 = PASSED    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK  ,  /* 5 = FAILED    */
        /* DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK          */
          DFES_ST_DATA_ERROR                     ,  /* 0 = DATACFMD  */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK      ,  /* 1 = CRTSUSFRZ */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK      ,  /* 2 = DLTSUSFRZ */
          DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK    ,  /* 3 = PASSED    */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK      ,  /* 4 = SHADOW    */
          DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK         /* 5 = FAILED    */
};


/* constant table of actions encoded per state
 * actions = DFES_cnvDataStToAct[state]
 */
const uint8 DFES_cnvDataStToAct[] =
{
    /* state DFES_ST_DATA_ERASED */
     DFES_DATA_ACTN_NONE

     /* state DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_FRZONLY */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_SHADOW */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_SHADOWFRZ */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_SHADOWOK */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_SHADOWOKFRZ */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV)

    /* state DFES_ST_DATA_OKENTRY */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_OKENTRY_ACTSEQ_LCK */
    ,DFES_DATA_ACTN_LCKSTRT

    /* state DFES_ST_DATA_OKENTRY_ACTSEQ_LCK_ENV_LCK */
    ,(  DFES_DATA_ACTN_LCKSTRT
      | DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)

    /* state DFES_ST_DATA_OKENTRY_ACTSEQ_FRZ_ENV_LCK */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)

    /* state DFES_ST_DATA_OKENTRY_ACTSEQ_ENV_LCK */
    ,(  DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)

    /* state DFES_ST_DATA_ERROR */
    ,DFES_DATA_ACTN_NONE

    /* state DFES_ST_DATA_ERROR_ACTSEQ_LCK */
    ,DFES_DATA_ACTN_LCKSTRT

    /* state DFES_ST_DATA_ERROR_ACTSEQ_LCK_ENV_LCK */
    ,(  DFES_DATA_ACTN_LCKSTRT
      | DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)

    /* state DFES_ST_DATA_ERROR_ACTSEQ_FRZ_ENV_LCK */
    ,(  DFES_DATA_ACTN_CPTRFRZ
      | DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)

    /* state DFES_ST_DATA_ERROR_ACTSEQ_ENV_LCK */
    ,(  DFES_DATA_ACTN_CPTRENV
      | DFES_DATA_ACTN_LCKEND)
};
__PRAGMA_USE__dsm__1_5ms__constant__arr8__END

__PRAGMA_USE__dsm__10ms__RAM__s16__START
static DFES_stCopyFrzDataType DFES_stCopyFrzData;
__PRAGMA_USE__dsm__10ms__RAM__s16__END


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Collects current environment condition/signal values with conversion to DIA scaling
 * and stores data in passed buffer.
 *
 *
 * \param       adBuffer = Address of the buffer ram to store the results
 * \param       adSigNumbers = pointer to calibration values of Signal numbers
 * \param       valSizeSig = Number of available calibration values
 * \param       valSizeRAM = Number of available storage bytes
 * \return      Number of written bytes
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/* this function is not conditioned by Signals / DID configuration on purpose
 * to ease the interface handling with other FCs (outside of DSMBas) using it
 */
uint DFES_GetEnv(    uint8  *adBuffer
                           ,const uint16 *adSigNumbers
                           ,uint valSizeSig
                           ,uint valSizeRAM)
{
    uint32 valBuf;
    uint   idxRam;             /* index of buffer ram */
    uint   idxParam;           /* index of calibration parameter */
    uint   numSig;             /* buffer for signal number  */
    uint   numLngth;

    idxRam   = 0;
    idxParam = 0;

    while(   (idxRam < valSizeRAM)
           &&(idxParam < valSizeSig))
    {
        numSig = adSigNumbers[idxParam];    /* Get signal number from calibration */
        /* Get value of signal */
        valBuf = (uint32) (Signals_Get((Signals_Num_t)numSig, SIGNALS_NORM_DIA));

        /* Get length of signal, not available signals, have a length of 0 */
        numLngth = (uint)Signals_GetSigLngth((Signals_Num_t)numSig, SIGNALS_NORM_DIA);
        numLngth = numLngth >> 3;   /* divide by 8 to get number of bytes */

        /* copy now the values byte wise to the buffer, but only if all bytes fit into the buffer */
        /* least significant byte stored at lowest index i.e. internally stored as small endian   */
        if((idxRam + numLngth) <=  valSizeRAM)
        {
            while(numLngth > 0u)
            {
                adBuffer[idxRam] = (uint8) valBuf;  /* store current lowest byte */
                valBuf = valBuf >> 8 ;              /* select next byte */
                idxRam ++;
                numLngth --;
            }
        }
        idxParam ++;    /* select next calibrated value */
    }
    return (idxRam);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Collects current environment condition/signal values with conversion to DIA scaling
 * and stores data in passed buffer.
 *
 *
 * \param       adBuffer = address of the buffer ram to store the results
 * \param       adDidNumbers = pointer to calibration values of DID numbers/IDs
 * \param       valSizeDid = Number of available calibration values
 * \param       valSizeRAM = Number of available storage bytes
 * \return      Number of written bytes
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if ((DFES_CNF_NUM_ENV_DID > 0) || (DFES_CNF_NUM_FRZFR_DID > 0))
uint DFES_GetEnvDid( uint8   *adBuffer
                           ,const uint16 *adDidNumbers
                           ,uint valSizeDid
                           ,uint valSizeRAM)
{
    uint32                  numLngth;   /* Size of DID content                                    */
    Dcm_DIDIndexType_tst    idxDid;     /* Index of DID                                           */
    uint                    idxRam;     /* index of buffer ram                                    */
    uint                    idxParam;   /* index of calibration parameter                         */
    uint16                  numDid;     /* buffer for DID number                                  */

    idxRam   = 0;
    idxParam = 0;

    while((idxRam < valSizeRAM) && (idxParam < valSizeDid))
    {
        numDid   = adDidNumbers[idxParam];  /* get DID number from calibration */
        if(E_OK == Dcm_GetIndexOfDID(numDid, &idxDid))  /* index found */
        {
            if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &numLngth, numDid))  /* size available */
            {
                if((idxRam + numLngth) <= valSizeRAM)   /* DID does fit */
                {
                    if(E_OK == Dcm_GetDIDData(&idxDid, &adBuffer[idxRam]))
                    {
                        ;
                    }
                    else
                    {
                        uint32 fillByte;
                        for(fillByte = 0; fillByte < numLngth; fillByte++)
                        {
                            adBuffer[(idxRam+fillByte)] = 0xFF;
                        }
                    }

                    /* Buffer has been filled (maybe with replacement value) */
                    idxRam += (uint)numLngth;
                }
            }
        }
        idxParam++; /* select next calibrated value */
    }
    return (idxRam);
}
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_SetCopyFrzDataReq places a freeze frame data copy request to the data handler.
 * The lock free serialization protocol allows only one actor placing requests
 * and another actor consuming request.
 * The function is intended only for TCSORT in order to enforce stable Service 02 output.
 * (TCSORT: A single cylinder fault hides the generic misfire entry; uncovering this entry
 *  by a 2nd cylinder fault could lead to change of service 02 data.
 *  This is prevented by data copy request from TCSORT ensuring that the same freeze data are used...)
 *
 * \param       source entry in DFES
 * \param       DFC number of source entry
 * \param       target entry in DFES
 * \param       DFC number of target entry
 * \return      there is no feedback if job has been accepted
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SetCopyFrzDataReq(uint8 srcEntry, uint16 srcDfc, uint8 tarEntry, uint16 tarDfc)
{
    /* protocol start: assure no request is active */
    if (DFES_stCopyFrzData.ackCntr == DFES_stCopyFrzData.reqCntr)
    {
        /* access is serialized via protocol */
        DFES_stCopyFrzData.srcEntry = srcEntry;
        DFES_stCopyFrzData.srcDfc   = srcDfc;
        DFES_stCopyFrzData.tarEntry = tarEntry;
        DFES_stCopyFrzData.tarDfc   = tarDfc;

        /* protocol end: activate request */
        DFES_stCopyFrzData.reqCntr++;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_Proc_Data captures the environment data.
 * DFES_Proc_Data is not restricted to the context of cooperative central actor
 * [but might run within central actor]
 * Scheduling within same actor as tester access will give "data-item consistency" (of entry)
 * without any overhead.
 * [Derived lock handling for similar conditions to allow DSM local decision about atomic handling
 *  - if compressed storing in one HW-atomic handled structure - 32 bits - no atomic necessary.]
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
/* switches to configure DFES_Proc_Data's worst runtime consumption */
#define DFES_DATA_EVAL_MAX_ENTRIES_PER_STEP         32
#define DFES_DATA_CAPTURE_MAX_ENTRIES_PER_STEP      8
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_Proc_Data(void)
{
    static uint8 DFES_idxEntryData;

    DFES_dataEnvSimrCdnType mySimrCdnEnvData;

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    uint idx;                                                        /* array index used for the computation of  PID$9F                               */
#endif

#if (DFES_CNF_NUM_FRZFR_DID == 0)
    uint    numSig;     /* buffer for signal number  */
    uint32  valBuf;     /* buffer for signal data    */
#else /* #if (DFES_CNF_NUM_FRZFR_DID == 0) */
    Dcm_DIDIndexType_tst    idxDid;     /* Index of DID                                           */
    uint32                  szDid;      /* Size of DID                                            */
    uint16                  idxElm;     /* DID                                                    */
    uint8                   didVal[2];  /* DID value                                              */
#endif

    uint16 numDfc;
    uint8  cntrEntries;
    uint8  cntrCptures;

    /* a DFES entry can serve as frz data buffer */
    uint8  idxFrzFrBuf = IDX_NOT_VALID;

    cntrCptures     = 0u;

    /* check for CopyFrzDataReq, e.g. from TCSORT, before we process the data actions!
     * if source or target entry has already new data actions we will process those actions afterwards!
     */
    /* protocol start: check for active request */
    if (DFES_stCopyFrzData.ackCntr != DFES_stCopyFrzData.reqCntr)
    {
        uint16 srcDfc;
        uint16 tarDfc;
        uint8  srcEntry;
        uint8  tarEntry;

        /* access is serialized via protocol */
        srcEntry =  DFES_stCopyFrzData.srcEntry;
        srcDfc =    DFES_stCopyFrzData.srcDfc;
        tarEntry =  DFES_stCopyFrzData.tarEntry;
        tarDfc =    DFES_stCopyFrzData.tarDfc;

        /* protocol end: acknowledge request */
        DFES_stCopyFrzData.ackCntr = DFES_stCopyFrzData.reqCntr;

        /* check whether both entries are still assigned at immediate level.
         * Locking is not required because even if the line assignment changes afterwards,
         * the data state and data content will not change before the copying has finished */
        if(  (DFES_numDFCImdt[srcEntry] == srcDfc)
           &&(DFES_numDFCImdt[tarEntry] == tarDfc)
          )
        {
            /* copy from source entry to the target entry */
            /* MISRA RULE 86 VIOLATION: Return value is here not necessary */
            SrvB_MemCopyU8( &DFES_FrzFrVal[(tarEntry
               *(uint)DFES_numSumTotFrzFrRAM)]
               , &DFES_FrzFrVal[(srcEntry           /* copy from frz buffer   */
                       *(uint)DFES_numSumTotFrzFrRAM)]
               , (uint32)DFES_numSumTotFrzFrRAM);   /* copy all bytes of frz. */

            cntrCptures++; /* overflow protection is not necessary */
        }
    }

    /* process data actions */
    for(cntrEntries = 0u; (  (cntrEntries < DFES_DATA_EVAL_MAX_ENTRIES_PER_STEP)
                           &&(cntrEntries < DFES_numEntries)
                           &&(cntrCptures < DFES_DATA_CAPTURE_MAX_ENTRIES_PER_STEP)
                           ); cntrEntries++)
    {
        uint8 idxFES;
        uint8 stDataIn;
        uint8 stDataOut;
        bool  blkDataUpd;

        DFES_idxEntryData++;
        /* handle overflow of working index, avoids initialization problems */
        if(DFES_idxEntryData >= DFES_numEntries)
        {
            DFES_idxEntryData = 0u;
        }

        idxFES = DFES_idxEntryData;
        blkDataUpd = FALSE;
        stDataIn   = DFES_ST_DATA_ERASED;   /* default init value, we wont use it because of blkDataUpd */
        numDfc     = DFC_UNUSED;            /* default init value, we wont use it because of blkDataUpd */

        /* handle the current data state */
        DSM_LCK_START();
        blkDataUpd = (bool) (  ((DFES_stOrdImdt[idxFES] & DFES_ORD_TRAN_MSK) > 0)
                               /* entry is in transition */
                             ||((DFES_stDTCRecUpdt > 0))
                               /* DFES_stDTCRecUpdt delays capture and ctFrq handling, too */
                             );
        if (!blkDataUpd)
        {
            stDataIn  = DFES_stDataImdt[idxFES];
            stDataOut = DFES_stMacData[  (stDataIn * DFES_DATA_NR_TRIGGER)
                                    + (DFES_CNV_RPRT_TO_DATA_TRIG(DFES_RPRT_DATACFMD))
                                   ];

            DFES_stDataImdt[idxFES] = stDataOut;

            numDfc = DFES_numDFCImdt[idxFES];
        }
        DSM_LCK_END();

        /* process the acknowledged jobs */
        if(  (!blkDataUpd)
           &&(numDfc != DFC_UNUSED) /* numDfc is necessary to capture DFES_EnvBlock */
        )
        {
            uint8 actTrig = DFES_cnvDataStToAct[stDataIn];

            if (actTrig > DFES_DATA_ACTN_NONE)
            {
                if ((actTrig & DFES_DATA_ACTN_LCKSTRT) > 0)
                {
                    /* saturated increment of frequency counter */
                    if(DFES_ctFrq[idxFES] < 255)
                    {
                        DFES_ctFrq[idxFES]++;
                    }
                }


                if ((actTrig & DFES_DATA_ACTN_CPTRFRZ) > 0)
                {
                    /* Reset ctFrq with each freeze frame data capture, this assures 1st envBlock matching to OBD freeze frame.
                     * Mx17 resets ctFrq only at initialization, so MDG1 differs as soon as freeze frame is recaptured.
                     * DFES_DATA_ACTN_LCKSTRT and DFES_DATA_ACTN_CPTRFRZ does not happen together in one actTrig.
                     */
                    DFES_ctFrq[idxFES]= 0;

                    /* If we did not already capture a freeze frame this call, then copy freeze frame data into dfes entry
                     * and use this DFES entry as buffer for further captures during this call */
                    if(idxFrzFrBuf == IDX_NOT_VALID)
                    {
#if (DFES_CNF_NUM_FRZFR_DID == 0)
                        /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                        DFES_GetEnv(&DFES_FrzFrVal[(idxFES*(uint)DFES_numSumTotFrzFrRAM)],
                                    DFES_adAsgnFrzFrSig,
                                    DFES_numSizeFrzFr,
                                    DFES_numSizeFrzFrRAM);

                        /* Add the same for freeze frame extension if necessary */
                        /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                        DFES_GetEnv(&DFES_FrzFrVal[ (idxFES*(uint)DFES_numSumTotFrzFrRAM)
                                                   +DFES_numSizeFrzFrRAM],
                                    DFES_adAsgnExtdFrzFrSig,
                                    DFES_numSizeExtdFrzFr,
                                    DFES_numSizeExtdFrzFrRAM);
#else
                        /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                        DFES_GetEnvDid( &DFES_FrzFrVal[(idxFES*(uint)DFES_numSumTotFrzFrRAM)],
                                        DFES_adAsgnFrzFrDid,
                                        DFES_numSizeFrzFr,
                                        DFES_numSizeFrzFrRAM);

                        /* Add the same for freeze frame extension if necessary */
                        /* MISRA RULE 16.10 VIOLATION: return value is not required in this use case */
                        DFES_GetEnvDid( &DFES_FrzFrVal[ (idxFES*(uint)DFES_numSumTotFrzFrRAM)
                                                        +DFES_numSizeFrzFrRAM],
                                        DFES_adAsgnExtdFrzFrDid,
                                        DFES_numSizeExtdFrzFr,
                                        DFES_numSizeExtdFrzFrRAM);
#endif
                        idxFrzFrBuf = idxFES;
                    }
                    else
                    {
                        /* copy freeze data from from source entry (cache) to the target entry (stored copy) */
                        /* MISRA RULE 86 VIOLATION: Return value is here not necessary */
                        SrvB_MemCopyU8( &DFES_FrzFrVal[(idxFES
                           *(uint)DFES_numSumTotFrzFrRAM)]
                           , &DFES_FrzFrVal[(idxFrzFrBuf        /* copy from freeze buffer   */
                                   *(uint)DFES_numSumTotFrzFrRAM)]
                           , (uint32)DFES_numSumTotFrzFrRAM);   /* copy all bytes of freeze buffer (cache) */
                    }

                    /* call ResponseOnEvent function (EvtType=FRZTAKE) */
                    #if (DSM_EVT_TYP_FRZTAKE_CALL > 0)
                    {
                        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant expression here */
                        DSMAUX_EvtType  Event =
                        {
                            DSM_EVT_TYP_FRZTAKE,
                            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                            (uint8)idxFES,
                            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                            (uint16)numDfc
                        };
                        DSM_EVT_TYP_FRZTAKE_FNC(Event);
                    }
                    #endif

                    cntrCptures++; /* overflow protection is not necessary */
                }


                if ((actTrig & DFES_DATA_ACTN_CPTRENV) > 0)
                {
                    /* store new environmental data
                     * The check specific environment reference gives an offset within the table,
                     * which must be multiplied with the size of one table entry to select the necessary record.
                     */
                    uint envDataStart;  /* address offset within environment array */
                    uint data_offset = 0;   /* size of common data */
                    /* compute start index of current entry
                     * env-size * block number * entry index + block selection
                     * usage of ( + 0) to avoid MISRA error */
                    envDataStart = (uint)DFES_numSizeEnvRAM * ((DFES_numEnvBlk * idxFES)
                                   + ((uint)DSM_MinS( (sint32)(DFES_ctFrq[idxFES] + 1),
                                                      (sint32)(DFES_numEnvBlk + 0)) - 1u));

    #if (DFES_CNF_NUM_ENV_DID == 0)
    #if (DFES_NUM_COMMON_ENV_SIGNALS > 0)
                    /* store common subset of signals */
                    data_offset = DFES_GetEnv(&(DFES_EnvBlock[envDataStart]),
                                              &DFES_xAsgnEnvAllSetsSig_CA[0],
                                              DFES_NUM_COMMON_ENV_SIGNALS,
                                              DFES_numSizeEnvRAM);
                    envDataStart += data_offset;
    #endif
    #else
    #if (DFES_NUM_COMMON_ENV_DID > 0)
                    /* store common subset of DIDs */
                    data_offset = DFES_GetEnvDid(&(DFES_EnvBlock[envDataStart]),
                                                 &DFES_xAsgnEnvAllSetsDid_CA[0],
                                                 DFES_NUM_COMMON_ENV_DID,
                                                 DFES_numSizeEnvRAM);
                    envDataStart += data_offset;
    #endif
    #endif

                    if (data_offset < DFES_numSizeEnvRAM)
                    {
                        /* same behavior as if both kind of signals would be stored
                         * in same array - stop at first signal
                         * which does not fit in RAM area                          */
    #if (DFES_CNF_NUM_ENV_DID == 0)
                        data_offset = DFES_GetEnv(&(DFES_EnvBlock[envDataStart]),
                                                  (DFES_GetAdEnv()
                                                    + (DFES_numSizeEnv * DFES_GetEnvRef(numDfc))),
                                                  DFES_numSizeEnv,
                                                  DFES_numSizeEnvRAM - data_offset);
    #else
                        data_offset = DFES_GetEnvDid(&(DFES_EnvBlock[envDataStart]),
                                                    (DFES_GetAdEnvDid()
                                                       + (DFES_numSizeEnv * DFES_GetEnvRef(numDfc))),
                                                    DFES_numSizeEnv,
                                                    DFES_numSizeEnvRAM - data_offset);
    #endif
                    }

                    /* call ResponseOnEvent function (EvtType=ENVTAKE) */
                    #if (DSM_EVT_TYP_ENVTAKE_CALL > 0)
                    {
                        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant expression here */
                        DSMAUX_EvtType  Event =
                        {
                            DSM_EVT_TYP_ENVTAKE,
                            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                            (uint8)idxFES,
                            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                     expression here  */
                            (uint16)numDfc
                        };
                        DSM_EVT_TYP_ENVTAKE_FNC(Event);
                    }
                    #endif

                    cntrCptures++; /* overflow protection is not necessary */
                }

                if ((actTrig & DFES_DATA_ACTN_LCKEND) > 0)
                {
                    /* saturated increment of frequency counter */
                    if(DFES_ctFrq[idxFES] < 255)
                    {
                        DFES_ctFrq[idxFES]++;
                    }
                }
            }
        }
    }

    /* capture current values for similar conditions evaluation,
     * hence the sampling rate is coupled to the cycle time of DFES_Proc_Data.
     * There are no initialization values [unless DID variant] since signals always returns a value
     * In case of DID variant access could fail - initialization values ensure deterministic value
     * and we do not check whether ASW provides valid values.
     */
#if (DFES_CNF_NUM_FRZFR_DID == 0)

    numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID0C];
    valBuf   = Signals_Get((Signals_Num_t)numSig
               , SIGNALS_NORM_DIA);
    mySimrCdnEnvData.engineSpeedP0C = (uint16)valBuf;

    numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID04];
    valBuf   = Signals_Get((Signals_Num_t)numSig
               , SIGNALS_NORM_DIA);
    mySimrCdnEnvData.loadCondP04 = (uint8)valBuf;

    numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID05];
    valBuf   = Signals_Get((Signals_Num_t)numSig
               , SIGNALS_NORM_DIA);
    mySimrCdnEnvData.coolTempP05 = (uint8)valBuf;
    
#if DFES_ACTVSIMRCDNPID03_SC == 1     
    numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID03_A];
    valBuf   = Signals_Get((Signals_Num_t)numSig
               , SIGNALS_NORM_DIA);
    mySimrCdnEnvData.lamdaControlP03A = (uint8)valBuf;
    
    numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID03_B];
    valBuf   = Signals_Get((Signals_Num_t)numSig
               , SIGNALS_NORM_DIA);           
    mySimrCdnEnvData.lamdaControlP03B = (uint8)valBuf;
#endif

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1

    for(idx = 0; idx < DFES_PID9F_ARR_SIZE; idx++)
    {
        numSig = DFES_adAsgnFrzFrSig[DFES_POS_FF_PID9F + idx];
        valBuf = Signals_Get((Signals_Num_t)numSig
                   , SIGNALS_NORM_DIA);
        mySimrCdnEnvData.fuelSysP9F[idx] = (uint8)valBuf;
    }
#endif

#else /* #if (DFES_CNF_NUM_FRZFR_DID == 0) */

    idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID0C];                  /* Get DID number           */
    mySimrCdnEnvData.engineSpeedP0C = 0xFFFF;                         /* Replacement value        */
    if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                    /* Get DID index            */
    {
        if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))   /* Get DID size             */
        {
            if(2 == szDid)                                            /* Check DID size           */
            {
                if(E_OK == Dcm_GetDIDData(&idxDid, didVal))           /* Read DID value           */
                {
                    /* OBD PIDs/DIDs from DCM have high byte first order in buffer byte sequence
                     * construct numerical value by shift/multiplication                          */
                    mySimrCdnEnvData.engineSpeedP0C = ((uint16)didVal[0] << 8) + (uint16)didVal[1];
                }
                /* if reading not possible - replacement value 0xFFFF used */
            }
        }
    }

    idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID04];                    /* Get DID number         */
    mySimrCdnEnvData.loadCondP04 = 0xFF;                                /* Replacement value      */
    if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                      /* Get DID index          */
    {
       if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))      /* Get DID size           */
       {
            if(1 == szDid)                                              /* Check DID size         */
            {
                if(E_OK == Dcm_GetDIDData(&idxDid, didVal))             /* Read DID value         */
                {
                    /* Everything fine */
                    mySimrCdnEnvData.loadCondP04 = didVal[0];
                }
            }
       }
    }

    idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID05];                    /* Get DID number         */
    mySimrCdnEnvData.coolTempP05 = 0xFF;                                /* Replacement value      */
    if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                      /* Get DID index          */
    {
       if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))      /* Get DID size           */
       {
            if(1 == szDid)                                              /* Check DID size         */
            {
                if(E_OK == Dcm_GetDIDData(&idxDid, didVal))             /* Read DID value         */
                {
                    /* Everything fine */
                    mySimrCdnEnvData.coolTempP05 = didVal[0];
                }
            }
       }
    }
    
#if DFES_ACTVSIMRCDNPID03_SC == 1 
    idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID03_A];                    /* Get DID number         */
    mySimrCdnEnvData.lamdaControlP03A = 0xFF;                            /* Replacement value      */
    if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                      /* Get DID index          */
    {
       if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))      /* Get DID size           */
       {
            if(1 == szDid)                                              /* Check DID size         */
            {
                if(E_OK == Dcm_GetDIDData(&idxDid, didVal))             /* Read DID value         */
                {
                    /* Everything fine */
                    mySimrCdnEnvData.lamdaControlP03A = didVal[0];
                }
            }
       }
    }
    idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID03_B];                    /* Get DID number         */
    mySimrCdnEnvData.lamdaControlP03B = 0xFF;                            /* Replacement value      */
    if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                      /* Get DID index          */
    {
       if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))      /* Get DID size           */
       {
            if(1 == szDid)                                              /* Check DID size         */
            {
                if(E_OK == Dcm_GetDIDData(&idxDid, didVal))             /* Read DID value         */
                {
                    /* Everything fine */
                    mySimrCdnEnvData.lamdaControlP03B = didVal[0];
                }
            }
       }
    }
    
#endif

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1

    for(idx = 0; idx < DFES_PID9F_ARR_SIZE; idx++)
    {

        idxElm = DFES_adAsgnFrzFrDid[DFES_POS_FF_PID9F + idx];              /* Get DID number         */

        mySimrCdnEnvData.fuelSysP9F[idx] = 0xFF;                            /* Replacement value      */
        if(E_OK == Dcm_GetIndexOfDID(idxElm, &idxDid))                      /* Get DID index          */
        {
           if(E_OK == Dcm_GetLengthOfDIDIndex(idxDid, &szDid, idxElm))      /* Get DID size           */
           {
                if(1 == szDid)                                              /* Check DID size         */
                {
                    if(E_OK == Dcm_GetDIDData(&idxDid, didVal))             /* Read DID value         */
                    {
                        /* Everything fine */
                        mySimrCdnEnvData.fuelSysP9F[idx] = didVal[0];
                    }
                }
           }
        }
    }

#endif

#endif

    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    DFES_dataEnvSimrCdn = mySimrCdnEnvData;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

}


/**
 ***************************************************************************************************
 * DFES_IsObdFrzFrmAvl() returns whether an OBD freeze frame has ever been captured and fixed.
 * Return value is FALSE during transition because DFES_stDataImdt/DFES_ctFrq is ambiguous then.
 *
 * \param      idxEntry entry index
 * \return     bool
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
bool DFES_IsObdFrzFrmAvl(uint8 idxEntry)
{
    bool    retVal;

    retVal = FALSE;

    if (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)
    {
        /* not in transition */
        if(DFES_ctFrq[idxEntry] > 0)
        {
            /* means there has ever been a FAILED result,
             * still TRUE after leaving Pending to Service
             */
            retVal = TRUE;
        }
    }
    return (retVal);
}


/**
 ***************************************************************************************************
 * DFES_GetEntryStFromData() returns the entry state part contributed by the data state machine.
 * Central DFES actor must control entrySt as soon as debounced fault has been reached
 * data state machine handles only FRZONLY and SHADOW states.
 * [All parameter are passed - no global value used such that the caller is responsible for consistency.]
 *
 * \param      currStData; the input must be reduced to current data bit field
 *             (DFES_DATA_POS/DFES_DATA_LEN)
 * \param      curEntrySt; current entry state in MDG1 format
 * \return     entry state in MDG1 format (DFES_entrySt)
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint8 DFES_GetEntryStFromData(uint8 currStData, uint8 curEntrySt)
{
    uint8 entrySt;

    entrySt = curEntrySt;

    switch (currStData)
    {
        case DFES_ST_DATA_ERASED:
        case DFES_ST_DATA_ERASED_ACTSEQ_FRZ_ENV:
        {
            entrySt = DFES_ENTRY_DAT_ERASED(curEntrySt);
            break;
        }

        case DFES_ST_DATA_FRZONLY:
        case DFES_ST_DATA_FRZONLY_ACTSEQ_FRZ_ENV:
        {
            entrySt = DFES_ENTRY_DAT_FRZFRM(curEntrySt);
            break;
        }

        case DFES_ST_DATA_SHADOW:
        case DFES_ST_DATA_SHADOW_ACTSEQ_FRZ_ENV:
        case DFES_ST_DATA_SHADOWFRZ:
        case DFES_ST_DATA_SHADOWFRZ_ACTSEQ_FRZ_ENV:
        case DFES_ST_DATA_SHADOWOK:
        case DFES_ST_DATA_SHADOWOK_ACTSEQ_FRZ_ENV:
        case DFES_ST_DATA_SHADOWOKFRZ:
        case DFES_ST_DATA_SHADOWOKFRZ_ACTSEQ_FRZ_ENV:
        {
            entrySt = DFES_ENTRY_DAT_SHADOW(curEntrySt);
            break;
        }

        default:
        {
            break; /* init value of entrySt is the previous state (no change) */
        }
    }
    return (entrySt);
}

/**
 ***************************************************************************************************
 * DFES_IsPndDataAct() returns open actions at data state handler.
 *
 *
 * \param      currStData; the input must be reduced to current data bit field
 *             (DFES_DATA_CURR_POS/DFES_DATA_LEN)
 * \return     bool; TRUE in case of open actions
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
bool DFES_IsPndDataAct(uint8 currStData)
{
    bool pendAct;

    pendAct = FALSE;

    if (DFES_cnvDataStToAct[currStData] > DFES_DATA_ACTN_NONE)
    {
        pendAct = TRUE;
    }
    return (pendAct);
}

__PRAGMA_USE__CODE__dsm__NormalSpeed__END
