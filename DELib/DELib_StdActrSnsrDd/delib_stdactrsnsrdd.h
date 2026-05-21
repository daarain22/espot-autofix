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

#ifndef DELIB_STDACTRSNSRDD_H_
#define DELIB_STDACTRSNSRDD_H_


/**************************************************************************************************************
 * ************************************************************************************************************
 * ***************** Local structure of Coordinator process****************************************************
 * ************************************************************************************************************
 */
typedef struct
{

    uint32                           stMon;
    uint32                          *stMonSens;
    sint16                           rDesVal;
    uint8                            stRaw;
    uint8                            stRaw2;
    uint8                            stPlaus;
    DELib_DigInPar_t  const *DigInCal;
    DELib_DigInPar_t  const *DigInCal2;
    sint16                          *rAct;
    sint16                    *ratActPosnmsg;
    const sint16                    *ratActLinCur;
    uint8                           stActmsg;
	uint8                           stDesValmsg;
	uint8                           *stAct2msg;
	uint8							stAct1;
	uint8							stAct2;
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    DSM_FIdType                     FidQlySensInvld;
    DSM_FIdType                     FidQlySensFrzn;
    uint8                           *stSensDSQ;
    sint16                          *rSens;
    DevLib_TransStagePar            const *TransStage;
    SrvX_RampParam_t                const *RmpSlp;
#endif
}ActrElec_DDSens;

typedef struct
{
    DELib_DigIn_stat  *stDebSens;
    DELib_DigIn_stat  *stDebSens2;
    sint32             rDesValFltState;
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    DevLib_TransStageState TransStageState;
#endif

}ActrElec_DDSensStat;

#endif /* DELIB_STDACTRSNSRDD_H_ */
