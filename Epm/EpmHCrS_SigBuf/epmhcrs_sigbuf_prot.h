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

#ifndef EPMHCRS_SIGBUF_PROT_H_
#define EPMHCRS_SIGBUF_PROT_H_

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "epmhcrs_sigbuf_dat.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Return Values of buffer access functions / error conditions                                    */
#define EPMHCRS_OK         0         /* buffer access function delivers requested values          */
#define EPMHCRS_ERROR      1         /* buffer access function could not provide requested values */
#define EPMHCRS_ERR_WRONG_PARAM  2   /* wrong paramter derived from calling function              */

/* status information about validity of crankshaft buffer entries                                 */
#define BUFINFO_OK      0         /* buffer information is valid       */
#define BUFINFO_NOTOK   0x7F      /* buffer information is not ok      */
#define BUFINFO_NOTUPDT 0xFF      /* buffer information is not updated */

/* Maximal timestamp                                                                              */
#define EPMHCRS_SIGBUF_TIMAX    0x7FFFFFFFUL

/* Maximal ticks number of the TBU0                                                               */
#define TBU0_MAXTICKS           0xFFFFFFUL
#define EXTD_MAXTICKS           0x7FFFFFFFUL

#define BITPERBBYTE             8

/* following defines have to be removed after restructuring of the ASW                            */
#define EPMHCRS_SIGBUFFWD_POS               28
#define EPMHCRS_SIGBUFRVS_POS               29
#define EPMHCRS_SIGBUFGAP_POS               31



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
/* Struct to save the timeout, write index for data buffer and the fill level                     */
typedef struct
{
    volatile sint16     ctBufRdIdx;    /* Buffer read index                                       */
    volatile sint16     ctBufWrIdx;    /* Buffer write index                                      */
    volatile sint16     ctIncLvl;      /* Fill level of the crankshaft data buffer                */
    volatile uint8      ctTout;        /* Counter for the timeout                                 */
} EpmHCrS_IdxLvl_t;


/* Crankshaft data buffer                                                                         */
typedef struct
{
    EpmHCrS_IdxLvl_t    EpmHCrS_IdxLvl_s;
    EpmHCrS_EdgeInf_t   EpmHCrS_EdgeInf_s[EPMHCRS_SIGBUF_MAX];
} EpmHCrS_SigBuf_t;


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* Crankshaft data buffer                                                                         */
extern EpmHCrS_SigBuf_t       EpmHCrS_SigBuf_s;


/*
***************************************************************************************************
* Prototypes
***************************************************************************************************
*/

extern void   EpmHCrS_IniSigBuf(void);
extern void   EpmHCrS_ResetFillLevel(void);
extern sint16 EpmHCrS_GetRdIdx(void);
extern sint16 EpmHCrS_GetWrIdx(void);
extern void   EpmHCrS_UpdToutCnt(void);
extern void   EpmHCrS_FrstGapCorSigBuf(uint8 gapNum);
extern void   EpmHCrS_GetIncTrans(sint32 *tiEdge);
extern void   EpmHCrS_GetIncTransRaw(sint32 *tiEdge);
extern uint32 EpmHCrS_GetBufTiActv(sint16 idxRd);
extern uint32 EpmHCrS_GetBufTiPas (sint16 idxRd);
extern uint32 EpmHCrS_GetBufAgActv(sint16 idxRd);
extern sint16 EpmHCrS_GetBufInc(sint16 idxRd);
extern sint16 EpmHCrS_GetTiDiff(sint16 numDiff, sint32* tiDiff, resMode_t resMode);
extern uint8  EpmHCrS_GetBufTiDiff(sint16 numNew, sint16 numDiff, sint32* tiDiff,
                                   uint8 stMode, sint16 rdIdx);
extern sint16 EpmHCrS_GetNumValidTooth(void);


#endif /* EPMHCRS_SIGBUF_PROT_H_ */
