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


#define _CRC_VD_C      /* Used by own header to determine that it is included by its owner.      */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "crc_vd_inf.h"
#include "crc_vd_priv.h"



/**************************************************************************************************/
/* Function Name        : CrC_VD_Proc_Ini()                                                       */
/* Function description :                                                                         */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/**************************************************************************************************/


/* Debounce state variable for HW main switch raising and falling */
static SrvX_DebounceState_t stMnHWCrCDeb;

/* Debounce state variable for CAN  main switch raising and falling  */
static SrvX_DebounceState_t stMnCANCrCDeb;

/* Debounce state parameter for Limiter */
static SrvX_DebounceState_t stSpdLimCrCDeb;

/* Debounce state parameter for Non Plausibility */
static SrvX_DebounceState_t stPanNonPlausDeb;

/* Debounce state parameter for panel error  CAN info */
static SrvX_DebounceState_t stPanFailCANDeb;


/* Debounce state variable for HW  main switch */
static SrvX_DebounceState_t stMnSwtCrCDeb;

/* varible to hold Tip-Down step1 turnOn delay */
static sint32               tiDebStpOne ;

/* varible to hold Tip-Down step2 turnOn delay */
static sint32               tiDebStpTwo ;

/* varible to hold Tip-Up step1 turnOn delay */
static sint32               tiDebStpUpOne ;

/* varible to hold Tip-Up step2 turnOn delay */
static sint32               tiDebStpUpTwo ;

/* varible to hold Decceleration turnOn delay */
static sint32               tiDeclDeb ;

/* varible to hold Acceleration turnOn delay */
static sint32               tiAccDeb ;

/* varible to hold panel info */
static uint16               stCrCPanPlaus ;

/* variable to hold panel key info */
static uint16               stCrCPan;

/* variable to hold status key info*/
static uint16               stCrCkey;

/* memory element for status key info*/
static uint16               stCrCkeyOld;

/*variable to hold non plausibility status*/
static uint8                stCrCPanNonPlaus;


/*variable to store debounced panel error */
static uint8                stCrCPanFailCAN;

/* variable hold CAN final failure */
static uint8                stCANFailFinal;

/* local variable to hold panel version type previous value */
static uint8                stPanVerBuffer;

/* local variable to hold learned panel info  */
static uint8                stPanVerLrn ;

/* local variable holding the status panel version learning */
static uint8                stPanVerOk ;

/* variable holding the status of panel failure */
static uint8                stPanChanged;

/* counter for panel learning */
static uint8                cntCrCLrn ;

/* variable for  learning status */
static uint8                stPanLrn ;


/* variable to hold panel failure due to main swich difference */
static uint8                stPanFailMnDiff;

/* static variable to hold state machine state */
static uint8                stMnButton;

/* variable used in state machine to hold main switch status */
static uint8                stMnSwt ;

/* status  of main switch ready off */
static uint8                stRdyOff ;

/* status  of main switch ready on */
static uint8                stRdyOn ;

/* status of CAN and HW main switch are different or Not    */
static uint8                stMnSwtDiff ;

/*variable to detect raising edge */
static uint8                stCntChkOld;

/* variable to hold state machine state Tip Down status */
static uint8                stTipDownState;

/* variable to hold state machine state Tip Up status  */
static uint8                stTipUpState;

/* variable to hold No Tip Up Flag status  */
static uint8                stNoTipUpFlg;

/* variable to hold No Tip Down Flag status  */
static uint8                stNoTipDownFlg;

/* variable to hold status of tip up */
static uint8                stTipUp ;

/* variable to hold status of tip down */
static uint8                stTipDown ;

/* variable to hold status of Tip up step size */
static uint8                stTipUpStpSize ;

/* variable to hold status of Tip down step size */
static uint8                stTipDownStpSize ;

/* Variable to hold status of main switch information read from EEPROM */
static uint8                stMnSwtEEP;

void CrC_VD_Proc_Ini(void)
{

    /* EEP read status */
    uint8   stEepRead;                          

    /* EEP read status */
    uint8   stEepRead1;                          

    /* Output message initialized */
    CrC_stKey = 1;

    /* Output message initialized */
    CrC_stKeyDeb = 0;

    /* Output message initialized */
    CrC_stErr = 0;

     /* Output message initialized */
    CrC_stKeySig = 0;

     /* Output message initialized */
    CrC_stCodSMLS = 0;

     /* Output message initialized */
    CrC_stSixPos  = 0;

     /* Output message initialized */
    CrC_stSpdLim  = FALSE;

     /* Output message initialized */
    CrC_stPanVer  = PANEL_NOTLRN;

     /* Output message initialized */
    CrC_stLrnFail =  FALSE ;

     /* Output message initialized */
    CrC_stTwoStep  = FALSE;

     /* Output message initialized */
    CrC_stStepBig  = 0;

     /* Output message initialized */
    CrC_stPAGPan  = FALSE;

     /* Output message initialized */
    CrC_stMnSwtInit  = FALSE;

     /* Output message initialized */
    CrC_stMnSwtEEP  = FALSE;

    /* measuring point initialized */
    CrC_stPan_mp = 0 ;

    /* measuring point initialized */
    CrC_stPanVer_mp =  PANEL_NOTLRN ;

    /* measuring point initialized */
    CrC_stErr_mp =  0 ;

    /* measuring point initialized */
    CrC_stSpdLim_mp =  FALSE ;

    /* measuring point initialized */
    CrC_stPanAdd_mp = 0 ;

    /* measuring point initialized */
    CrC_stPanPlausChk_mp = 0 ;

    /* measuring point initialized */
    CrC_stPausTmpNoPAG_mp = FALSE;

    /* measuring point initialized */
    CrC_stPausTmpPAG_mp = FALSE;

    /* measuring point initialized */
    CrC_stPausTmpOne_mp = FALSE;

    /* measuring point initialized */
    CrC_stPausTmpZer_mp = FALSE;

    /* measuring point initialized */
    CrC_stPausTmpcmb_mp = FALSE;

    /* measuring point initialized */
    CrC_stPausTmp_mp = FALSE;

    /* measuring point initialized */
    CrC_stMainSwtCANDeb_mp = FALSE;

    /* measuring point initialized */
    CrC_stMainSwtHWDeb_mp = FALSE;

    /* measuring point initialized */
    CrC_stRdyOff_mp = FALSE;

    /* measuring point initialized */
    CrC_stRdyOn_mp = FALSE;

    /* measuring point initialized */
    CrC_stMnSwtDiff_mp = FALSE;

    /* measuring point initialized */
    CrC_stMainSwtCAN_mp = FALSE;

    /* measuring point initialized */
    CrC_stMainSwtHW_mp = FALSE;

    /* measuring point initialized */
    CrC_stCrCPanTmp_mp = 0;

    /* measuring point initialized */
    CrC_cntCrCLrn_mp = 0;

    /* measuring point initialized */
    CrC_stPanLrn_mp = FALSE;

    /* measuring point initialized */
    CrC_stPanVerOk_mp = FALSE;

    /* measuring point initialized */
    CrC_stPanVerBuffer_mp = PANEL_NOTLRN;

    /* measuring point initialized */
    CrC_stCANFailFinal_mp = FALSE;

    /* measuring point initialized */
    CrC_stPreLim_mp = FALSE;
    /* variable to hold state machine Tip Down state initialized */
    stTipDownState = 0 ;

    /* variable to hold state machine Tip Up state initialized */
    stTipUpState = 0 ;

    /* Variable to hold no tip up flag initialised */
    stNoTipUpFlg = 0 ;

    /* Variable to hold no tip down flag initialised */
    stNoTipDownFlg = 0 ;

    /* static variable to hold state machine state initialized */
    stMnButton = 0 ;

    /* variable used in state machine to hold main switch status initialized */
    stMnSwt = FALSE ;

    /* status  of main switch ready off initialized */
    stRdyOff = FALSE ;

    /* status  of main switch ready on initialized */
    stRdyOn = FALSE ;

    /* status  of main switch information read from EEPROM initialized */
    stMnSwtEEP = FALSE ;

    /* status of CAN and HW main switch are different or Not initialized  */
    stMnSwtDiff = FALSE ;

    /* variable to hold panel failure due to main swich difference initialized */
    stPanFailMnDiff = FALSE ;

    /* variable to hold panel key info */
    stCrCPan = 0 ;

    /* panel learning staus updated */
    stPanLrn = FALSE ;

    /* CAN final failure initialized */
    stCANFailFinal = FALSE ;


    /* Panel version type buffer to hold previous value initialized */
    stPanVerBuffer = PANEL_NOTLRN;

    /* Panel version initialized as not learned */
    stPanVerLrn = PANEL_NOTLRN;

    /* local variable holding the status panel version learning  initialized */
    stPanVerOk   = FALSE ;

    /* variable holding the status of panel failure initialized */
    stPanChanged = FALSE ;

    stCntChkOld = FALSE ;

    /* counter for panel learing intialized */
    cntCrCLrn = 0 ;

    /* varible to hold panel info plausible value initialized */
    stCrCPanPlaus = 0;

    /* variable to hold status key info initialised*/
    stCrCkey = 1;

    /* memory element to hold status key info initialised*/
    stCrCkeyOld = 1;

    /* initializing plausibilty status  */
    stCrCPanNonPlaus = FALSE ;

    /*Initialisation of Local variables */
    stEepRead = FALSE;

    /*Initialisation of Local variables */
    stEepRead1 = FALSE;

    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stMnHWCrCDeb , FALSE, 0) ;

    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stMnCANCrCDeb , FALSE, 0) ;

    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stMnSwtCrCDeb , FALSE , 0) ;



    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stSpdLimCrCDeb , FALSE, 0) ;

    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stPanNonPlausDeb , FALSE, 0) ;


    /* initializing the state variable for debounce function*/
    SrvX_DebounceInit( &stPanFailCANDeb , FALSE, 0) ;


    /*variable to store debounced panel error initialized */
    stCrCPanFailCAN = FALSE ;

    /* read stored value from EEP-mirror */
    stEepRead = Eep_ReadRam(EEP_CRCDATA_EEPMNSWT_U8, &CrC_EEPMnSwt);

    /* If the read from EEP RAM was not successful */
    if ( stEepRead != EEP_READRAM_I_SUCCEEDED)
    {
        /* Assign "FALSE" to the mainswitch status read from EEPROM */
        CrC_EEPMnSwt = FALSE;
    }

    /* read stored value from EEP-mirror */
    stEepRead1 = Eep_ReadRam(EEP_CRCDATA_EEPMNSWTKOMP_U8, &CrC_EEPMnSwtKomp);

    /* If the read from EEP RAM was not successful */
    if ( stEepRead1 != EEP_READRAM_I_SUCCEEDED)
    {
        /* Assign "TRUE" to the complement of mainswitch status read from EEPROM */
        CrC_EEPMnSwtKomp = TRUE;
    }

}

/**************************************************************************************************/
/* Function Name        : CrC_VD_Proc()                                                           */
/* Function description : This process performs the following actions                             */
/*                                                                                                */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/**************************************************************************************************/

void CrC_VD_Proc(void)
{

    /* Debounce parameter for panel error from CAN info */
    SrvX_DebounceParam_t tiPanFailCANDeb;

    /* Debounce parameter for Non Plausibility */
    SrvX_DebounceParam_t tiPanNonDeb;

    /* Debounce parameter for for Limiter */
    SrvX_DebounceParam_t tiSpdLimDeb;

    /* Debounce time parameter for HW main switch raising and falling */
    SrvX_DebounceParam_t tiMnHWCrCDeb;

    /* Debounce time parameter for CAN main switch raising and falling */
    SrvX_DebounceParam_t tiMnCANCrCDeb;

    /* Timer for evaluation of main switch */
    static SrvB_SWTmrS16   TmrMnSwtDiff;

    /* Timer for wait_enable_1 */
    static SrvB_SWTmrS16   TmrMnSwtOff;

    /* Timer for main switch different fault */
    static SrvB_SWTmrS16   TmrDiffFault;

    /* Timer for HS_Hold_Fault */
    static SrvB_SWTmrS16   TmrHldFault;

    /* Timer for wait_enable_2 */
    static SrvB_SWTmrS16   TmrMnSwtOn;

    /* Timer for wait_enable_3 */
    static SrvB_SWTmrS16   TmrHwMnSwtOff;

    /* Local variable to updated CAN information */
    uint16                 stComCrCtlPan ;

    /* temporay variable to hold masked panel info */
    uint16                 stTmpMsk;

    /* local variable to hold key info*/
    uint16                 stCrCPanPlausTmp ;

    /*local variable to hold masked key info  value */
    uint16                 stCrCPanPlausChk ;

    /*Local variable to hold Panel info from CAN */
    uint16                 stCrCPanTmp;

    /*Local variable to hold Panel info from CAN and evaluated info acceleration & deceleration   */
    uint16                 stCrCPanAdd;


    /* Local variable to hold decelration and accelerate information*/
    uint16                 stDeclAcc ;

    /* Local variable to update message */
    uint16                 stCrCkeyAft;

    /* Local variable to hold main switch information */
    uint16                 stPanMainSwt ;

    /* Local variable to hold status of Two step Key debounce */
    uint16                 stKeyTwoStpDeb ;

    /* Local variable to hold status of long tip detection */
    uint16                 stKeyStp ;

    /* Local variable to hold status of key debounce */
    uint16                 stKeyDeb ;

    /* Local variable to hold status if differnce in panel learned */
    uint8                  stPanVerDiff ;


    /* local variable to hold panel version type */
    uint8                  stPanVer ;

    /* local variable to panel type  */
    uint8                  stSixPos ;

    /*local variable to hold limiter information  */
    uint8                  stSpdLim ;

    /*local variable to hold deceleration  */
    uint8                  stDecl;

    /* Local variable to hold acceleration  */
    uint8                  stAcc ;

    /* status variable for wait_enable_3  */
    uint8                  stMnHWNotActv ;

    /* status variable for wait_enable_2  */
    uint8                  stMnMinActv ;

    /* status variable for wait_enable_1  */
    uint8                  stMnMinNotActv ;

    /* status variable for HS_Hold_Fault */
    uint8                  stMnMaxActv ;

    /* status variable for HS_Diff_Fault */
    uint8                  stFailMnDiff ;

    /* status variable for HS_Rising_Edge */
    uint8                  stMainPos ;

    /* status variable for HS_Falling_Edge */
    uint8                  stMnNeg ;

    /* variable to hold debounced main switch info from CAN */
    uint8                  stMainSwtCANDeb ;

    /* variable to hold debounced main switch info from HW */
    uint8                  stMainSwtHWDeb ;

    /* Variable to hold the status of digital switch */
    uint8                  stMainSwtHW ;

    /* Variable to hold the status of digital switch */
    uint8                  stMainSwtCAN ;

    /* local variable to hold learned panel version */
    uint8                  stPanVersion;

    /* Local variable to hold the status of counter */
    uint8                  stCnt ;

    /* Local variable to reset counter */
    uint8                  stTmp ;

    /* Local variable to updated CAN information */
    uint8                  stComCodSnd   ;


    /* Local variable used update state of cruise Control */
    uint8                  stGraOrAccEnabled ;

    /* Local varaible to hold preliminary CAN error */
    uint8                  stPrelim;


    /* temporay variable to hold masked panel version info */
    uint8                  stTmpPanVerMsk ;

    /* temporay variable to plausibilty status */
    uint8                  stPausTmp;

    /* temporay variable to plausibilty status paven version 1 and 3 */
    uint8                  stPausTmpcmb;

    /* temporay variable to plausibilty status paven version 0 */
    uint8                  stPausTmpZer;

    /* temporay variable to plausibilty status paven version 1 */
    uint8                  stPausTmpOne;

    /* temporay variable to plausibilty status for PAG */
    uint8                  stPausTmpPAG;

    /* temporay variable to hold plausibilty status when PAG is not enabled */
    uint8                  stPausTmpNoPAG;

    /*Local variable to hold the bit coding of panel error*/
    uint8                  stCrCPanError;


    /* local variable to diagnostic information */
    uint8                  stKeySig;

    /* local variable to updated bit info of diagnostic information */
    uint8                  stKeySigTmp ;


    /* Local variabe to hold  panel error */
    uint8                  stCrCErr ;

    /* Local variabe to hold  main switch status */
    uint8                  stMainSwt ;

    /* local variable to hold error status of main switch */
    uint8                  stCrCMnSwtDef ;

    /* local variable to hold status of panel info plausible   */
    uint8                  stCrCPlaus ;

    /* local variable to hold status of panel plausibility info to avoid double fault entry   */
    uint8                  stCrCPlausNew ;

    /* local variable to hold panel Defect   */
    uint8                  stCrCPanSig ;

    /* local variable to hold twostep panel position */
    uint8                  stTwoStep ;

    /* local variable to hold staus of big steps */
    uint8                  stStepBig ;

    /* local variable to hold staus of step1 tip down */
    uint8                  stInStepDown ;

    /* local variable to hold debounced step1 tip down status */
    uint8                  stTipDownDeb1 ;

    /* local variable to hold debounced step2 tip down status */
    uint8                  stTipDownDeb2 ;

    /* local variable to hold status of step2 */
    uint8                  stInStepTwo ;

    /* local variable to hold staus of step1 tip up */
    uint8                  stInStepUp ;

    /* local variable to hold debounced step1 tip up status */
    uint8                  stTipUpDeb1 ;

    /* local variable to hold debounced step2 tip up status */
    uint8                  stTipUpDeb2 ;

    /* local variable to hold main switch initial value read from EEPROM */
    uint8                  stMnSwtInit;

    /* local variable to hold calibration parameter value */
    uint8                  swtPAGPan;

#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* At Master / Slave System, the CrC will only be calculated on Master */
    if (HESrv_stMSid == HESRV_SLAVE)
    {
        return;
    }
#endif

    /* difference in panel learned updated */
    stPanVerDiff  = TRUE ;

    /* Panel version type initialized */
    stPanVer = 0 ;

    /*local variable to hold limiter information initialized */
    stSpdLim = FALSE ;

    /*local varable to hold deceleration initialized */
    stDecl = FALSE ;

    /* Local variable to hold acceleration initialized */
    stAcc = FALSE ;

    /*local variable to hold masked key info  value initialized */
    stCrCPanPlausChk = 0 ;


    /* status variable for wait_enable_3 initialized  */
    stMnHWNotActv = FALSE ;

    /* status variable for HS_Falling_Edge initialized */
    stMnNeg = FALSE ;

    /* status variable for HS_Rising_Edge initialized */
    stMainPos  = FALSE ;

    /* status variable for wait_enable_2 initialized */
    stMnMinActv  = FALSE;

    /* status variable for wait_enable_1 initialized */
    stMnMinNotActv  = FALSE ;

    /* status variable for HS_Hold_Fault initialized */
    stMnMaxActv = FALSE ;

    /* status variable for HS_Diff_Fault initialized */
    stFailMnDiff = FALSE ;


    /* variable to hold debounced main switch info from CAN initialized */
    stMainSwtCANDeb = 0 ;

    /* variable to hold debounced main switch info from HW initialized */
    stMainSwtHWDeb = 0 ;


    /* Variable to hold the status of digital switch initialized */
    stMainSwtHW = FALSE ;

    /* Variable to hold the status of digital switch info from CAN initialized */
    stMainSwtCAN = FALSE ;

    /* Local variable hold panel version  initialized as not learned */
    stPanVersion = PANEL_NOTLRN ;

    /* Local variable initialized */
    stSixPos = 0 ;

    /* Local variable initialized */
    stTmp = 0 ;
    /* Local variable initialized */
    stCnt = FALSE ;

    /* Local variable initialized */
    stComCodSnd = 0 ;

    /* Local variable initialized */
    stComCrCtlPan = 0 ;

    /* local variable to hold key info initialized */
    stCrCPanPlausTmp = 0 ;


    /*Local variable to hold the bit coding of panel error initialized*/
    stCrCPanError = 0 ;

    /* Local variabe to hold  panel error initialized */
    stCrCErr = 0;

    /*Local variable to hold Panel info from CAN initialized */
    stCrCPanTmp = 0 ;

    /* Local variable to hold decelaration and accelerate information initialized */
    stDeclAcc = 0 ;

    /* Local variabe to hold  main switch status initialized */
    stMainSwt = 0 ;

    /* temporay variable to plausibilty status initialized */
    stPausTmp = 0;

    /* temporay variable to plausibilty status paven version 1 and 3  initialized */
    stPausTmpcmb = 0;

    /* temporay variable to plausibilty status paven version 0 initialized */
    stPausTmpZer = 0 ;

    /* temporay variable to plausibilty status paven version 1 initialized */
    stPausTmpOne = 0;

    /* temporay variable to plausibilty status for PAG initialised */
    stPausTmpPAG = 0;

    /* temporay variable to plausibilty status initialized */
    stPausTmpNoPAG = 0;

    /* Local variable initialized */
    stCrCPanAdd = 0 ;

    /* Local variable initialized */
    stGraOrAccEnabled = 0 ;

    /* Local variable initialized */
    stTmpMsk = 0 ;

    /* Local variable initialized */
    stTmpPanVerMsk = 0 ;


    /* Local variable initialized */
    stKeySig = 0;

    /* Local variable initialized */
    stKeySigTmp = 0;

    /* Local variable initialized */
    stTwoStep = FALSE;

    /* Local variable initialized */
    stStepBig = 0;

    /* Local variable initialized */
    stPanMainSwt = 0;

    /* Local variable initialized */
    stKeyTwoStpDeb = 0;

    /* Local variable initialized */
    stKeyStp = 0;

    /* Local variable initialized */
    stKeyDeb = 0;

    /* Local variable initialized */
    stInStepDown = 0;

    /* Local variable initialized */
    stTipDownDeb1 = 0;

    /* Local variable initialized */
    stTipDownDeb2 = 0;

    /* Local variable initialized */
    stInStepTwo = 0;

    /* Local variable initialized */
    stInStepUp = 0;

    /* Local variable initialized */
    stTipUpDeb1 = 0;

    /* Local variable initialized */
    stTipUpDeb2 = 0;

    /* Local variable initialized */
    stMnSwtInit = FALSE;

    /* copy the caliberation value to the local variable */
    swtPAGPan = CrC_swtPAGPan_C;

    /* seting of debounce slope */
    SrvX_DebounceSetparam(&tiPanFailCANDeb, 0 , CrC_tiPanFailCAN_C);


    /* seting of debounce slope */
    SrvX_DebounceSetparam(&tiPanNonDeb, 0 , CrC_tiPanNonPlaus_C);


    /* seting of debounce slope */
    SrvX_DebounceSetparam(&tiSpdLimDeb, 0, CrC_tiDebSpdLim_C );


    /* seting of debounce slope */
    SrvX_DebounceSetparam(&tiMnHWCrCDeb,CrC_tiDebMnSwtHW_C, CrC_tiDebMnSwtHW_C);

    /* seting of debounce slope */
    SrvX_DebounceSetparam(&tiMnCANCrCDeb,CrC_tiDebMnSwtCAN_C, CrC_tiDebMnSwtCAN_C);

    /*************************************************************************************/
    if( (CoVMD_swtCCSel == COVMD_CRCTL) || (CoVMD_swtCCSel == COVMD_ACCI) )
    {
        /* state of cruise control updated  */
        stGraOrAccEnabled = TRUE ;
    }
    else
    {
        /* state of cruise control updated  */
        stGraOrAccEnabled = FALSE ;
    }

    /************************  Message Error *********************************************/

    /* checking for Preliminary Time out */
    stPrelim = (DSM_GetDscPermission(FId_CrCCANTOut) == FALSE);

    if((DSM_GetDscPermission(FId_CrCCANBusOff) == FALSE) ||
                                             (DSM_GetDscPermission(FId_CrCCAN) == FALSE))
    {
        /* checking for the errors in the CAN communication */
        stCANFailFinal = TRUE ;
    }

    /*****************  Message  Error End     *****************************************/


    /*******************************  Learn panel **************************************/

    /* Panel type information updated from CAN  to local variable */
    stComCodSnd = Com_stCrCtlCodSnd;

    /* Panel key information updated from CAN  to local variable */
    stComCrCtlPan  = Com_stCrCtlPan;

    /* measuring point updated */
    CrC_stPan_mp = stComCrCtlPan ;

    /* updating the bit information for reading the panel version type */
    SrvB_PutBit(stPanVer, PANCOD_ONE, SrvB_GetBit(stComCodSnd , PANCOD_ONE));

    /* updating the bit information for reading the panel version type */
    SrvB_PutBit(stPanVer, PANCOD_TWO ,SrvB_GetBit(stComCodSnd , PANCOD_TWO));

    /* updating the bit information for reading the panel version type */
    SrvB_PutBit(stPanVer, PANCOD_THREE , SrvB_GetBit(stComCrCtlPan , COM_STCRCTL_TMN_BP ));

    /* updating the bit information for reading the panel version type: CrC_4.eps */
    SrvB_PutBit(stPanVer, PANCOD_FOUR , SrvB_GetBit(stComCrCtlPan , COM_STCRCTL_2STPPANPRS_BP));

    /* measuring point updated */
    CrC_stPanVer_mp = stPanVer ;

    if( stPanVer != stPanVerBuffer)
    {
        stPanVerDiff = TRUE ;
    }
    else
    {
        stPanVerDiff = FALSE ;
    }

    /* panel version learned updated to panel version buffer */
    stPanVerBuffer = stPanVer ;

    if( (stPanVerBuffer != stPanVerLrn) && stPanVerOk )
    {
        /* Panel learn failure updated */
        stPanChanged = TRUE ;
    }
    else
    {

    }
    /* check for number of task execution required to learn panel  */
    stCnt = (cntCrCLrn > CrC_cntPanLrn_C) ;

    if( (stCnt != FALSE) )
    {
        /* panel learning status updated */
        stPanLrn = TRUE ;
    }
    else
    {

    }
    /* condition for counter to continue or stop updated */
    stTmp = !(stPanLrn || stPrelim || stCANFailFinal);
    if( (stTmp != FALSE) )
    {
        /* counter incremented */
        ++cntCrCLrn;
    }
    else
    {

    }
    if(stTmp & stPanVerDiff )
    {
        /* counter Reset */
        cntCrCLrn = 0;
    }

    if( SrvB_EdgeRising( stCnt, &stCntChkOld)  )
    {
        /* panel version learned updated from buffer */
        stPanVerLrn = stPanVerBuffer;

        /* learn  successful */
        stPanVerOk  = TRUE;

    }
    else
    {

    }

    if( (stPanVerOk != FALSE))
    {
        /* Learned panel version update: CrC_3.eps */
        stPanVersion = (stPanVerLrn & PANEL_LRNMSK);
    }
    else
    {
        /* panel version not learned */
        stPanVersion = PANEL_NOTLRN;
    }

    /* checking for panel type is six postion and updating the status  */
    stSixPos = ((stPanVersion == SIXPOS_ONE) || (stPanVersion == SIXPOS_FIVE));

    /* Checking for two stage pannel presence: CrC_3.eps */
    if( (stPanVerOk != FALSE))
    {
        stTwoStep = SrvB_GetBit(stPanVerLrn,PANEL_TWOSTP);
    }
    else
    {
        stTwoStep = FALSE;
    }

    /********************************* Learn panel ***************************************/

    /********************************** Evaluation ***************************************/
    /* Check for either of the Preliminary or Definite error: CrC_6.eps */
    if(!(stPrelim && (!(stCANFailFinal))))
    {
        /* Key info updated from using the info from CAN */
        stCrCPan = stComCrCtlPan ;
    }
    else
    {

    }

    if((stPanVerOk != FALSE ))
    {
        /* debounce the OFF switch status */
        /* Debounced main switch info updated */
        stMainSwtHW = SrvX_Debounce(Dio_Get(CRCMNSWT_I_D), &stMnSwtCrCDeb, &CrC_MnSwtDeb, DT);

        /* temporary variable to hold key info updated */
        stCrCPanTmp  =  stCrCPan ;
    }
    else
    {
        /*  value for main switch updated */
        stMainSwtHW = SrvX_Debounce(FALSE, &stMnSwtCrCDeb, &CrC_MnSwtDeb, DT);

        /* temporary variable to hold key info updated with default learning not done */
        stCrCPanTmp  =  0 ;
    }

    if( ( stPrelim || stCANFailFinal ) && (CrC_swtMainSwtHWEna_C == TRUE ))
    {
        /* Main switch info updated from HW in case of preliminary time out or in case final failure of CAN  */
        stMainSwtCAN = stMainSwtHW ;
    }
    else
    {
        /* Main switch info updated from CAN info */
        stMainSwtCAN = SrvB_GetBit( stCrCPanTmp , 0 );

    }

    // In case HW-signal of main-switch is not available the HW-signal is updated with CAN-signal of main-switch
    if(CrC_swtMainSwtHWEna_C == FALSE)
    {
        stMainSwtHW = stMainSwtCAN;
    }

    /*****************************Debounce Raising and falling*************************/

    /* Debouncing of raising  and falling of Main switch from CAN signal */
    stMainSwtCANDeb = SrvX_Debounce(stMainSwtCAN, &stMnCANCrCDeb, &tiMnCANCrCDeb, DT);

    /* Debouncing of raising  and falling of Main switch from HW */
    stMainSwtHWDeb  = SrvX_Debounce(stMainSwtHW, &stMnHWCrCDeb, &tiMnHWCrCDeb, DT);

    /***********************************************************************************/

    /************************* Evaluation main switch **********************************/

    /* signals from CAN and HW differs and timer not running */
    if( (stMainSwtCANDeb != stMainSwtHWDeb) &&  SrvB_TestSWTmrS16(&TmrMnSwtDiff))
    {
        /* start timer */
        SrvB_StartSWTmrS16(&TmrMnSwtDiff);
    }
    /* signals from CAN and HW became same or time has elapsed */
    /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
    else if( (stMainSwtCANDeb == stMainSwtHWDeb) ||
                              ( SrvB_DiffSWTmrS16( &TmrMnSwtDiff ) > CrC_tiMnSwt_C) )
    {
        /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
        if((!SrvB_TestSWTmrS16(&TmrMnSwtDiff)) &&
                                  (SrvB_DiffSWTmrS16(&TmrMnSwtDiff) > CrC_tiMnSwt_C) )
        {
            /*panel failure due to main switch difference detcted */
            stPanFailMnDiff = TRUE ;
        }
        else
        {
            /* To avoid MISRA warning*/
        }
        /* stop timer */
        SrvB_StopSWTmrS16(&TmrMnSwtDiff) ;

    }
    else
    {
        /* To avoid MISRA warning*/
    }

    /* main switch info evaluted  */
    stMainSwt = stMainSwtCANDeb && stMainSwtHWDeb ;

    /**************************Evaluation main switch*************************************/

    /* Calculate the main switch initialisation value */
    stMnSwtInit = (CrC_swtMnSwtEEPEna_C && CrC_EEPMnSwt && (!(CrC_EEPMnSwtKomp)));

    /**************************Evaluation main button*************************************/
    if(SrvB_GetBit( stPanVersion , 2 ))
    {
        switch (stMnButton)
        {
            case  WAIT_ENABLE_ON:

            /********** MainSwtEEP_Init *****************************/

            /* Initialise the status of main switch */
            stMnSwtEEP = stMnSwtInit;

            /********************************************************/

            /********** wait enable 1 *****************************/

            /* Message updated */
            CrC_stMnSwtHold     = FALSE ;

            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            if( ( (stMainSwtCANDeb == FALSE) && (stMainSwtHWDeb == FALSE) ) &&
                                                 SrvB_TestSWTmrS16(&TmrMnSwtOff))
            {
                /* start timer */
                SrvB_StartSWTmrS16(&TmrMnSwtOff);

                /* status of state updated */
                stMnMinNotActv = FALSE ;

            }

            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( (stMainSwtCANDeb != FALSE)|| (stMainSwtHWDeb != FALSE)
                        || (SrvB_DiffSWTmrS16(&TmrMnSwtOff) > CrC_tiMinNotActv_C) )
            {
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if( (!SrvB_TestSWTmrS16(&TmrMnSwtOff)) &&
                           (SrvB_DiffSWTmrS16(&TmrMnSwtOff) > CrC_tiMinNotActv_C) )
                {
                    /* status of state updated */
                    stMnMinNotActv = TRUE ;
                }
                else
                {
                    /* status of state updated */
                    stMnMinNotActv = FALSE ;

                }
                /* Stop timer */
                SrvB_StopSWTmrS16(&TmrMnSwtOff) ;
            }
            else
            {
                /* status of state updated */
                stMnMinNotActv = FALSE ;

            }


            /**********************************************************/


            /**********HS_Hold_Fault********************/

            if( (stMainSwtCANDeb && stMainSwtHWDeb ) && SrvB_TestSWTmrS16(&TmrHldFault) )
            {
                /* start timer */
                SrvB_StartSWTmrS16(&TmrHldFault);

                /* status of state updated */
                stMnMaxActv = FALSE ;

            }
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( ((stMainSwtCANDeb == FALSE) || (stMainSwtHWDeb == FALSE)) ||
                     (SrvB_DiffSWTmrS16(&TmrHldFault) > CrC_tiMaxActv_C))
            {
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if((!SrvB_TestSWTmrS16(&TmrHldFault) )&&
                             (SrvB_DiffSWTmrS16(&TmrHldFault) > CrC_tiMaxActv_C) )
                {
                    /* status of state updated */
                    stMnMaxActv = TRUE ;
                }
                else
                {
                    /* status of state updated */
                    stMnMaxActv = FALSE ;
                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHldFault) ;
            }
            else
            {
                /* status of state updated */
                stMnMaxActv = FALSE ;

            }

            /*********************************/

            /**************** HS_diff_fault  ******************************/

            /* main switch HW not equal to CAN info and timer not running */
            if( ( stMainSwtCANDeb != stMainSwtHWDeb ) && SrvB_TestSWTmrS16(&TmrDiffFault) )
            {
                /* start Timer */
                SrvB_StartSWTmrS16(&TmrDiffFault);

                /* status of state updated */
                stFailMnDiff = FALSE ;

            }
            /* signals from CAN and HW became same or time has elapsed */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( (stMainSwtCANDeb == stMainSwtHWDeb) ||
                                       (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C ))
            {
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if((!SrvB_TestSWTmrS16(&TmrDiffFault))&&
                                       (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C) )
                {

                    /* status of state updated */
                    stFailMnDiff = TRUE ;
                }
                else
                {
                    /* status of state updated */
                    stFailMnDiff = FALSE ;

                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
            }
            else
            {
                /* status of state updated */
                stFailMnDiff = FALSE ;

            }

            /*******************************/


            if(( stMnMinNotActv != FALSE ) )
            {
                stMnButton = SET_ENABLE_ON ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHldFault) ;
            }
            if( (stMnMaxActv != FALSE))
            {
                stMnButton = SET_HS_HOLD_FAULT ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrMnSwtOff) ;

            }
            if((stFailMnDiff != FALSE))
            {
                stMnButton = SET_FAILURE ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHldFault) ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrMnSwtOff) ;

            }
            /* status updations for state wait enable on */
            stMnSwt     = FALSE ;
            stRdyOff    = FALSE ;
            stRdyOn     = FALSE ;
            stMnSwtDiff = FALSE ;
            /* status updations for state wait enable on */
            break;


            case  SET_ENABLE_ON:

            /**********HS_Rising_Edge*************************/
            if( stMainSwtCANDeb || stMainSwtHWDeb )
            {
                /* status  of state updated */
                stMainPos = TRUE ;
            }
            else
            {
                /* status  of state updated */
                stMainPos = FALSE ;
            }
            /*******************************************/



            if((stMainPos != FALSE))
            {
                stMnButton = WAIT_MNSWT_ON ;
            }

            /**********MainSwtEEPTrue*************************/

            if (stMnSwtEEP != FALSE)
            {
                stMnButton = SET_ENABLE_OFF;
            }

            /*************************************************/

            /* status updations for state set enable on */
            stMnSwt     = FALSE ;
            stRdyOff    = FALSE ;
            stRdyOn     = TRUE ;
            /* status updations for state set enable on */
            break;

            case WAIT_MNSWT_ON:

            /************Wait_Enable_2*****************************/

            if( ( stMainSwtCANDeb && stMainSwtHWDeb  ) &&  SrvB_TestSWTmrS16(&TmrMnSwtOn))
            {
                /* start Timer */
                SrvB_StartSWTmrS16(&TmrMnSwtOn);

                /* status of state Wait_Enable_2 updated */
                stMnMinActv = FALSE ;

            }
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( (stMainSwtCANDeb == FALSE)|| (stMainSwtHWDeb == FALSE) ||
                                       (SrvB_DiffSWTmrS16(&TmrMnSwtOn) > CrC_tiMinActv_C) )
            {

                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if((!SrvB_TestSWTmrS16(&TmrMnSwtOn) ) &&
                                       (SrvB_DiffSWTmrS16(&TmrMnSwtOn) > CrC_tiMinActv_C) )
                {
                    /* status of state Wait_Enable_2 updated */
                    stMnMinActv = TRUE ;
                }
                else
                {
                    /* status of state Wait_Enable_2 updated */
                    stMnMinActv = FALSE ;

                }
                /* stop timer*/
                SrvB_StopSWTmrS16(&TmrMnSwtOn) ;

            }
            else
            {
                /* status of state Wait_Enable_2 updated */
                stMnMinActv = FALSE ;

            }

            /************************************************/

            /**************** HS_diff_fault  ******************************/

            /* main switch HW not equal to CAN info and timer not running */
            if( ( stMainSwtCANDeb != stMainSwtHWDeb ) && SrvB_TestSWTmrS16(&TmrDiffFault) )
            {
                /* start Timer */
                SrvB_StartSWTmrS16(&TmrDiffFault);

                /* status of state HS_diff_fault updated */
                stFailMnDiff = FALSE ;

            }
            /* signals from CAN and HW became same or time has elapsed */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( (stMainSwtCANDeb == stMainSwtHWDeb) ||
                                    (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C ))
            {

                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if((!SrvB_TestSWTmrS16(&TmrDiffFault))&&
                                     (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C))
                {

                    /* status of state HS_diff_fault updated */
                    stFailMnDiff = TRUE ;
                }
                else
                {
                    /* status of state HS_diff_fault updated */
                    stFailMnDiff = FALSE ;

                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
            }
            else
            {
                /* status of state HS_diff_fault updated */
                stFailMnDiff = FALSE ;

            }

            /*******************************/

            if((stMnMinActv != FALSE))
            {
                stMnButton = SET_MNSWT ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
            }
            if((stFailMnDiff != FALSE))
            {
                stMnButton = SET_FAILURE ;
                /* stop timer*/
                SrvB_StopSWTmrS16(&TmrMnSwtOn) ;
            }
            /* status updations for state main switch on */
            stMnSwt     = FALSE ;
            stRdyOff    = FALSE ;
            stRdyOn     = TRUE ;
            /* status updations for state main switch on */
            break;

            case SET_FAILURE :

            stRdyOff    = FALSE ;
            stRdyOn     = FALSE ;
            stMnSwtDiff = TRUE ;
            break;

            case SET_MNSWT :
            /************************HS HW falling ****************************/

            /* status of  state HS HW falling updated */
            stMnNeg = !stMainSwtHWDeb ;

            /*****************************************************/


            /**********HS_Hold_Fault********************/

            if( (stMainSwtCANDeb && stMainSwtHWDeb ) && SrvB_TestSWTmrS16(&TmrHldFault) )
            {
                /* start timer */
                SrvB_StartSWTmrS16(&TmrHldFault);

                /* status of  state HS_Hold_Fault updated */
                stMnMaxActv = FALSE ;

            }
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( ((stMainSwtCANDeb == FALSE) || (stMainSwtHWDeb == FALSE)) ||
                     (SrvB_DiffSWTmrS16(&TmrHldFault) > CrC_tiMaxActv_C))
            {

                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */    
                if((!SrvB_TestSWTmrS16(&TmrHldFault))&&
                                    (SrvB_DiffSWTmrS16(&TmrHldFault) > CrC_tiMaxActv_C) )
                {
                    /* status of state HS_Hold_Fault updated */
                    stMnMaxActv = TRUE ;
                }
                else
                {
                    /* status of state HS_Hold_Fault updated */
                    stMnMaxActv = FALSE ;
                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHldFault) ;
            }
            else
            {
                /* status of state HS_Hold_Fault updated */
                stMnMaxActv = FALSE ;

            }

            /*********************************/


            if((stMnNeg != FALSE))
            {
                stMnButton = WAIT_ENABLE_OFF ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHldFault) ;
            }
            if((stMnMaxActv != FALSE))
            {
                stMnButton = SET_HS_HOLD_FAULT ;
            }
            /* status updations for state set main switch */
            stMnSwt     = TRUE ;
            stRdyOff    = FALSE ;
            stRdyOn     = FALSE ;
            /* status updations for state set main switch */
            break;


            case SET_HS_HOLD_FAULT:

            /* status updations for state SET_HS_HOLD_FAULT */
            stRdyOff    = FALSE ;
            stRdyOn     = FALSE ;
            stMnSwt     = FALSE ;

            /* Message updated */
            CrC_stMnSwtHold     = TRUE ;

            /* status updations for state SET_HS_HOLD_FAULT */
            /************************HS HW falling ****************************/

            /* status of  state HS HW falling updated */
            stMnNeg = !stMainSwtHWDeb ;

            if((stMnNeg != FALSE))
            {
                stMnButton = WAIT_ENABLE_ON ;
            }
            break;

            case WAIT_ENABLE_OFF:

            /**********************wait enable 3 ********************************/
            if( (!stMainSwtHWDeb) && SrvB_TestSWTmrS16(&TmrHwMnSwtOff) )
            {
                /* start timer */
                SrvB_StartSWTmrS16(&TmrHwMnSwtOff);

                /* status of state wait enable 3 updated */
                stMnHWNotActv = FALSE ;

            }
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( stMainSwtHWDeb ||
                               (SrvB_DiffSWTmrS16(&TmrHwMnSwtOff) > CrC_tiMinHWNotActv_C) )
            {

                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if( (!SrvB_TestSWTmrS16(&TmrHwMnSwtOff)) &&
                                (SrvB_DiffSWTmrS16(&TmrHwMnSwtOff) > CrC_tiMinHWNotActv_C) )
                {
                    /* status of state wait enable 3 updated */
                    stMnHWNotActv = TRUE ;
                }
                else
                {
                    /* status of state wait enable 3 updated */
                    stMnHWNotActv = FALSE ;

                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrHwMnSwtOff) ;
            }
            else
            {
                /* status of state wait enable 3 updated */
                stMnHWNotActv = FALSE ;
            }

            /**********************************************************************/

            if((stMnHWNotActv != FALSE))
            {
                stMnButton = SET_ENABLE_OFF ;
            }
            /* status updations for state WAIT_ENABLE_OFF */
            stMnSwt     = TRUE ;
            stRdyOff    = FALSE ;
            stRdyOn     = FALSE ;
            /* status updations for state WAIT_ENABLE_OFF */

            break;

            case SET_ENABLE_OFF:
            /**********HS_Rising_Edge*************************/
            if( stMainSwtCANDeb || stMainSwtHWDeb )
            {
                /* status  of state updated */
                stMainPos =TRUE ;
            }
            else
            {
                /* status  of state updated */
                stMainPos =FALSE ;
            }
            /*******************************************/
            /**************** HS_diff_fault  ******************************/

            /* main switch HW not equal to CAN info and timer not running */
            if( ( stMainSwtCANDeb != stMainSwtHWDeb ) && SrvB_TestSWTmrS16(&TmrDiffFault) )
            {
                /* start Timer */
                SrvB_StartSWTmrS16(&TmrDiffFault);

                /* status of state HS_diff_fault updated */
                stFailMnDiff = FALSE ;

            }
            /* signals from CAN and HW became same or time has elapsed */
            /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
            else if( (stMainSwtCANDeb == stMainSwtHWDeb) ||
                            (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C ))
            {

                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects */ 
                if((!SrvB_TestSWTmrS16(&TmrDiffFault))&&
                            (SrvB_DiffSWTmrS16(&TmrDiffFault) > CrC_tiMnSwt_C) )
                {

                    /* status of state HS_diff_fault updated */
                    stFailMnDiff = TRUE ;
                }
                else
                {
                    /* status of state HS_diff_fault updated */
                    stFailMnDiff = FALSE ;

                }
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
            }
            else
            {
                /* status of state HS_diff_fault updated */
                stFailMnDiff = FALSE ;

            }

            /*******************************/

            if((stMainPos != FALSE))
            {
                stMnButton = WAIT_ENABLE_ON ;
                /* stop timer */
                SrvB_StopSWTmrS16(&TmrDiffFault) ;
            }
            if((stFailMnDiff != FALSE))
            {
                stMnButton = SET_FAILURE ;
            }
            /* status updations for state SET_ENABLE_OFF */
            stMnSwt     = TRUE ;
            stRdyOff    = TRUE ;
            stRdyOn     = FALSE ;
            stMnSwtEEP  = FALSE ;
            /* status updations for state SET_ENABLE_OFF */
            break;

            default:
            break;
        }


    }

    /* Update the message with main switch information */
    CrC_EEPMnSwt = stMnSwt;

    /* Update the message with the complement of main switch information */
    CrC_EEPMnSwtKomp = (!(stMnSwt));

    /* Write plausibilised value of main switch to EEPROM mirror */
    (void)Eep_WriteRam(EEP_CRCDATA_EEPMNSWT_U8 ,&CrC_EEPMnSwt);
    
    /* Write plausibilised value of main switch to EEPROM mirror */
    (void)Eep_WriteRam(EEP_CRCDATA_EEPMNSWTKOMP_U8 ,&CrC_EEPMnSwtKomp);

    /* status panel failure due to main switch difference between CAN and HW updated  */
    stPanFailMnDiff = ( stPanFailMnDiff ||  stMnSwtDiff) ;

    /* Reading panel error information from CAN */
    /* Bit 2 */
    if(SrvB_GetBit(stComCrCtlPan , COM_STCRCTL_PANERR_BP))
    {
        SrvB_SetBit(stCrCErr, CRC_PANERR_BP);
    }

    /* measuring point updated */
    CrC_stErr_mp = stCrCErr ;

    /* Debouncing of speed limiter information obatined from CAN */
    stSpdLim = SrvX_Debounce(  SrvB_GetBit(stComCrCtlPan , COM_STCRCTL_LMTRON_BP ),
                                                                &stSpdLimCrCDeb, &tiSpdLimDeb, DT);

    /* measuring point updated */
    CrC_stSpdLim_mp = stSpdLim ;

    if(SrvB_GetBit( stPanVersion , 2 ))
    {
        /* Main switch information from state machine: CrC_6.eps */
        SrvB_PutBit(stPanMainSwt ,0, stMnSwt);
    }
    else
    {
        /* Main switch information from evaluation Main switch: CrC_6.eps */
        SrvB_PutBit(stPanMainSwt ,0, stMainSwt );
    }

    /* key info updated: CrC_6.eps  */
    stCrCPanAdd =  ( stCrCPanTmp & CrC_stPanMsk_C  ) | stPanMainSwt ;

    /* measuring point updated */
    CrC_stPanAdd_mp = stCrCPanAdd ;

    /**********************************plausiblity *******************************************/



    /* Masking of main switch information */
    stTmpMsk =  (stCrCPanAdd & CrC_stPanPlausMsk_C) ;

    if(SrvB_GetBit( stPanVersion , 2 ))
    {

        /* panel info for plausiblity test */

        /* setting of main switch info */
        SrvB_PutBit(stCrCPanPlausChk ,0,TRUE);

    }
    else
    {
        /* panel info for plausiblity test */
        stCrCPanPlausChk =  stTmpMsk ;

    }
    /* masking the main switch type information */
    stTmpPanVerMsk  = stPanVersion & PANEL_MSK ;

    /* measuring point updated */
    CrC_stPanPlausChk_mp = stCrCPanPlausChk ;

    /* plausibilty checked  */
    stPausTmp = (uint8)((stCrCPanPlausChk == 1)|| (stCrCPanPlausChk == 3) || (stCrCPanPlausChk == 5)
                ||(stCrCPanPlausChk == 21) || (stCrCPanPlausChk == 41));

    /* plausibilty checked */
    stPausTmpcmb = (uint8)( (stCrCPanPlausChk == 0) && ((stTmpPanVerMsk == 3) || (stTmpPanVerMsk ==1)) ) ;

    /* plausibilty checked */
    stPausTmpZer = (uint8)((stTmpPanVerMsk == 0) &&((stCrCPanPlausChk == 2) ||(stCrCPanPlausChk == 7)
              || (stCrCPanPlausChk == 11)||(stCrCPanPlausChk == 23) || (stCrCPanPlausChk == 43))) ;

    /* plausibilty checked: CrC_15.eps */
    stPausTmpOne = (uint8)((stTmpPanVerMsk == 1) && (swtPAGPan == FALSE) 
                   && ((stCrCPanPlausChk == 65)||(stCrCPanPlausChk == 129)
                   ||((((stCrCPanPlausChk == 2053)||(stCrCPanPlausChk == 2057)) && stTwoStep))));

    /* plausibilty checked */
    stPausTmpPAG = (uint8)((swtPAGPan != FALSE) && ((stCrCPanPlausChk == 73)
                   ||(stCrCPanPlausChk == 129)));

    /* plausibilty checked */
    stPausTmpNoPAG = (uint8)((swtPAGPan == FALSE) && (stCrCPanPlausChk == 9));

    if( stPausTmp|| stPausTmpcmb || stPausTmpZer || stPausTmpOne || (stPanVersion == PANEL_NOTLRN)
        || stPausTmpPAG ||  stPausTmpNoPAG )
    {
        stCrCPanPlaus = stTmpMsk ;
    }

    if( CoVMD_swtCCSel == COVMD_CRCTL ) 
    {
     /*Non plausibility variable updated */
       stCrCPanNonPlaus = SrvX_Debounce( !(stPausTmp|| stPausTmpcmb || stPausTmpZer || stPausTmpOne 
                                         || (stPanVersion == PANEL_NOTLRN) || stPausTmpPAG 
                                         ||  stPausTmpNoPAG) , &stPanNonPlausDeb, &tiPanNonDeb, DT);
    }
    else
    {
    stCrCPanNonPlaus = FALSE;
    }

    if(SrvX_Debounce( SrvB_GetBit( stCrCErr , CRC_PANERR_BP ), &stPanFailCANDeb, &tiPanFailCANDeb, DT))
    {
        stCrCPanFailCAN  = TRUE ;
    }
    else
    {

    }

    /*panel error bit updated */
    SrvB_PutBit(stCrCPanError, 0, stCrCPanFailCAN);

    /*Main switch CAN and HW not plausible error bit updated*/
    SrvB_PutBit(stCrCPanError, 1, stPanFailMnDiff);

    /* learn error error bit updated */
    SrvB_PutBit(stCrCPanError, 3, stPanChanged);

    /* plausibility error panel bit updated*/
    SrvB_PutBit(stCrCPanError, 4, stCrCPanNonPlaus);


    if(stCrCPanNonPlaus ||stPanChanged ||stPanFailMnDiff )
    {
        /* irreversible error bit Set =>Bit 3 */
        SrvB_PutBit(stCrCErr,CRC_PANPLSERR_BP , TRUE);
    }
    else
    {
        /* irreversible error bit reset =>Bit 3 */
        SrvB_PutBit(stCrCErr,CRC_PANPLSERR_BP , FALSE);

    }

    /* Updation of CrC_stErr bitwise      */
    /* CheckSum error           => Bit 0  */
    SrvB_PutBit(stCrCErr, CRC_CSERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCCSErr)));
    /* Counter error            => Bit 1  */
    SrvB_PutBit(stCrCErr, CRC_CNTERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCCNTErr)));
    /* CAN Device error         => Bit 4  */
    SrvB_PutBit(stCrCErr, CRC_HWERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCHWErr)));
    /* TimeOut error            => Bit 5  */
    SrvB_PutBit(stCrCErr, CRC_TOERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCCANTOut)));
    /* Frame not received error => Bit 6  */
    SrvB_PutBit(stCrCErr, CRC_RXERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCRxErr)));
    /* Frame error (All)        => Bit 7  */
    SrvB_PutBit(stCrCErr, CRC_MSGERR_BP, (bool)(!DSM_GetDscPermission(FId_CrCFrmErr)));

    if(!(stGraOrAccEnabled))
    {
        stCrCPanPlausTmp =  0;
        /* if GRA not enabled, set panel error to status to zero */
        stCrCErr = 0;
        /* if GRA not enabled, set bit coding of panel error to zero */
        stCrCPanError = 0;
    }
    else
    {
        stCrCPanPlausTmp = stCrCPanPlaus;
    }

    /* measuring point updated */
    CrC_stCrCPanError_mp = stCrCPanError;

    /* measuring point updated */
    CrC_stCrCPanPlaus_mp = stCrCPanPlaus;

    /* update status key only if neutral is recognised */
    if( (stCrCkey != 0) && (stCrCkeyOld == 1) )
    {
        stCrCkeyAft = 1;
    }
    else
    {
        /* neutral is recognised, allow status key update */
        stCrCkeyAft = stCrCkey;

        /* old key status update */
        stCrCkeyOld = stCrCkey;
    }

    /*****************************************************************************************/

    /****************************************Debounce*****************************************/
    /* CrC_201.eps */

    stInStepDown = SrvB_GetBit(stCrCPanPlausTmp,2);
    stInStepTwo = SrvB_GetBit(stCrCPanPlausTmp,11);

    /* CrC_202.eps */

    stTipDownDeb1 = (uint8)SrvX_TrnOnDly( (stInStepDown && (!(stInStepTwo))), 
                                                                 &tiDebStpOne,
                SrvB_MulDiv32(CrC_tiDebStpOne_C, NORM_SEC_US, TIME_S_RES_REV),
                                                                      DT );

    stTipDownDeb2 = (uint8)SrvX_TrnOnDly( (stInStepDown && (!(stInStepTwo))), 
                                                                 &tiDebStpTwo,
                SrvB_MulDiv32(CrC_tiDebStpTwo_C, NORM_SEC_US, TIME_S_RES_REV),
                                                                         DT );


    /****************************** begin of code for Tip Down STM1 ***************************/
    /* CrC_203.eps */

    switch ( stTipDownState )
    {
        
        case NO_TIP:
            /*
             * Condition (transition from state "NoTip" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepDown && stInStepTwo && stNoTipDownFlg )                              
            {                                                                                         
                /*                                                                                    
                 * Switch to state "Step2"                                                            
                 */                                                                                   
                stTipDownState = STPTWO;                                                              
                break;
            } /* end if */                                                                            
            /*
             * Condition (transition from state "NoTip" to state "Deb_Step1" with prio 1): line #1    
             */                                                                                       
            if ( stInStepDown && stNoTipDownFlg )                                      
            {                                                                                         
                /*                                                                                    
                 * Switch to state "Deb_Step1"                                                        
                 */                                                                                   
                stTipDownState = DEB_STPONE;
                /*
                 * Entry (state "Deb_Step1"): line #1  
                 */
                stTipDown = FALSE;
                /*
                 * Entry (state "Deb_Step1"): line #2  
                 */
                stTipDownStpSize = FALSE;
                break;
            } /* end if */
            /*
             * Static (state "NoTip"): line #1  
             */
            stTipDown = FALSE;
            /*
             * Static (state "NoTip"): line #2  
             */
            stTipDownStpSize = FALSE;
            /*
             * Static (state "NoTip"): line #3  
             */
            stNoTipDownFlg = TRUE;
            break;

        case DEB_STPONE:
            /*
             * Condition (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #1  
             */
            if ( stInStepDown == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipDownState = NO_TIP;
                /*
                 * Action (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #1  
                 */
                stTipDown = TRUE;
                /*
                 * Action (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #2  
                 */
                stTipDownStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipDownFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step1" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepDown && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipDownState = STPTWO;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step1" to state "Step1" with prio 1): line #1  
             */
            if ( stTipDownDeb1 == TRUE )
            {
                /*
                 * Switch to state "Step1"  
                 */
                stTipDownState = STPONE;
                /*
                 * Entry (state "Step1"): line #1  
                 */
                stTipDown = TRUE;
                /*
                 * Entry (state "Step1"): line #2  
                 */
                stTipDownStpSize = FALSE;
                break;
            } /* end if */
            break;

        case DEB_STPTWO_STPONE:
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "NoTip" with prio 3): line #1  
             */
            if ( stInStepDown == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipDownState = NO_TIP;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipDownFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepDown && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipDownState = STPTWO;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "Step1" with prio 1): line #1  
             */
            if ( stTipDownDeb2 ==TRUE )
            {
                /*
                 * Switch to state "Step1"  
                 */
                stTipDownState = STPONE;
                /*
                 * Entry (state "Step1"): line #1  
                 */
                stTipDown = TRUE;
                /*
                 * Entry (state "Step1"): line #2  
                 */
                stTipDownStpSize = FALSE;
                break;
            } /* end if */
            break;

        case STPONE:
            /*
             * Condition (transition from state "Step1" to state "NoTip" with prio 2): line #1  
             */
            if ( stInStepDown == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipDownState = NO_TIP;
                /*
                 * Action (transition from state "Step1" to state "NoTip" with prio 2): line #1  
                 */
                stTipDown = FALSE;
                /*
                 * Action (transition from state "Step1" to state "NoTip" with prio 2): line #2  
                 */
                stTipDownStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipDownFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Step1" to state "Step2" with prio 1): line #1  
             */
            if ( stInStepDown && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipDownState = STPTWO;
                /*
                 * Action (transition from state "Step1" to state "Step2" with prio 1): line #1  
                 */
                stTipDown = FALSE;
                /*
                 * Action (transition from state "Step1" to state "Step2" with prio 1): line #2  
                 */
                stTipDownStpSize = FALSE;
                break;
            } /* end if */
            break;

        case STPTWO:
            /*
             * Condition (transition from state "Step2" to state "NoTip" with prio 2): line #1  
             */
            if ( stInStepDown == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipDownState = NO_TIP;
                /*
                 * Action (transition from state "Step2" to state "NoTip" with prio 2): line #1  
                 */
                stTipDown = FALSE;
                /*
                 * Action (transition from state "Step2" to state "NoTip" with prio 2): line #2  
                 */
                stTipDownStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipDownFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Step2" to state "Deb_Step2_Step1" with prio 1): line #1  
             */
            if ( stInStepTwo == FALSE )
            {
                /*
                 * Switch to state "Deb_Step2_Step1"  
                 */
                stTipDownState = DEB_STPTWO_STPONE;
                /*
                 * Entry (state "Deb_Step2_Step1"): line #1  
                 */
                stTipDown = FALSE;
                /*
                 * Entry (state "Deb_Step2_Step1"): line #2  
                 */
                stTipDownStpSize = FALSE;
                break;
            } /* end if */
            /*
             * Static (state "Step2"): line #1  
             */
            stTipDown = TRUE;
            /*
             * Static (state "Step2"): line #2  
             */
            stTipDownStpSize = TRUE;
            break;

            default:
            break;
    } /* end switch */

    /******************************** End of code for TipDown STM1 ***************************/
    /* CrC_201.eps */

    stInStepUp = SrvB_GetBit(stCrCPanPlausTmp,3);

    /* CrC_202.eps */

    stTipUpDeb1 = (uint8)SrvX_TrnOnDly( (stInStepUp && (!(stInStepTwo))), 
                                                          &tiDebStpUpOne,
           SrvB_MulDiv32(CrC_tiDebStpOne_C, NORM_SEC_US, TIME_S_RES_REV), 
                                                                 DT );

    stTipUpDeb2 = (uint8)SrvX_TrnOnDly( (stInStepUp && (!(stInStepTwo))), 
                                                          &tiDebStpUpTwo,
           SrvB_MulDiv32(CrC_tiDebStpTwo_C, NORM_SEC_US, TIME_S_RES_REV), 
                                                                    DT );

    /***************************** begin of code for TipUp STM2 *****************************/
    /* CrC_204.eps */


    switch ( stTipUpState )
    {
        
        case NO_TIP:
            /*
             * Condition (transition from state "NoTip" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepUp && stInStepTwo && stNoTipUpFlg )                              
            {                                                                                         
                /*                                                                                    
                 * Switch to state "Step2"                                                            
                 */                                                                                   
                stTipUpState = STPTWO;                                                              
                break;
            } /* end if */                                                                            
            /*
             * Condition (transition from state "NoTip" to state "Deb_Step1" with prio 1): line #1    
             */                                                                                       
            if ( stInStepUp && stNoTipUpFlg )                                      
            {                                                                                         
                /*                                                                                    
                 * Switch to state "Deb_Step1"                                                        
                 */                                                                                   
                stTipUpState = DEB_STPONE;
                /*
                 * Entry (state "Deb_Step1"): line #1  
                 */
                stTipUp = FALSE;
                /*
                 * Entry (state "Deb_Step1"): line #2  
                 */
                stTipUpStpSize = FALSE;
                break;
            } /* end if */
            /*
             * Static (state "NoTip"): line #1  
             */
            stTipUp = FALSE;
            /*
             * Static (state "NoTip"): line #2  
             */
            stTipUpStpSize = FALSE;
            /*
             * Static (state "NoTip"): line #3  
             */
            stNoTipUpFlg = TRUE;
            break;

        case DEB_STPONE:
            /*
             * Condition (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #1  
             */
            if ( stInStepUp == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipUpState = NO_TIP;
                /*
                 * Action (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #1  
                 */
                stTipUp = TRUE;
                /*
                 * Action (transition from state "Deb_Step1" to state "NoTip" with prio 3): line #2  
                 */
                stTipUpStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipUpFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step1" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepUp && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipUpState = STPTWO;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step1" to state "Step1" with prio 1): line #1  
             */
            if ( stTipUpDeb1 == TRUE )
            {
                /*
                 * Switch to state "Step1"  
                 */
                stTipUpState = STPONE;
                /*
                 * Entry (state "Step1"): line #1  
                 */
                stTipUp = TRUE;
                /*
                 * Entry (state "Step1"): line #2  
                 */
                stTipUpStpSize = FALSE;
                break;
            } /* end if */
            break;

        case DEB_STPTWO_STPONE:
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "NoTip" with prio 3): line #1  
             */
            if ( stInStepUp == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipUpState = NO_TIP;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipUpFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "Step2" with prio 2): line #1  
             */
            if ( stInStepUp && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipUpState = STPTWO;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Deb_Step2_Step1" to state "Step1" with prio 1): line #1  
             */
            if ( stTipUpDeb2 ==TRUE )
            {
                /*
                 * Switch to state "Step1"  
                 */
                stTipUpState = STPONE;
                /*
                 * Entry (state "Step1"): line #1  
                 */
                stTipUp = TRUE;
                /*
                 * Entry (state "Step1"): line #2  
                 */
                stTipUpStpSize = FALSE;
                break;
            } /* end if */
            break;

        case STPONE:
            /*
             * Condition (transition from state "Step1" to state "NoTip" with prio 2): line #1  
             */
            if ( stInStepUp == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipUpState = NO_TIP;
                /*
                 * Action (transition from state "Step1" to state "NoTip" with prio 2): line #1  
                 */
                stTipUp = FALSE;
                /*
                 * Action (transition from state "Step1" to state "NoTip" with prio 2): line #2  
                 */
                stTipUpStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipUpFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Step1" to state "Step2" with prio 1): line #1  
             */
            if ( stInStepUp && stInStepTwo )
            {
                /*
                 * Switch to state "Step2"  
                 */
                stTipUpState = STPTWO;
                /*
                 * Action (transition from state "Step1" to state "Step2" with prio 1): line #1  
                 */
                stTipUp = FALSE;
                /*
                 * Action (transition from state "Step1" to state "Step2" with prio 1): line #2  
                 */
                stTipUpStpSize = FALSE;
                break;
            } /* end if */
            break;

        case STPTWO:
            /*
             * Condition (transition from state "Step2" to state "NoTip" with prio 2): line #1  
             */
            if ( stInStepUp == FALSE )
            {
                /*
                 * Switch to state "NoTip"  
                 */
                stTipUpState = NO_TIP;
                /*
                 * Action (transition from state "Step2" to state "NoTip" with prio 2): line #1  
                 */
                stTipUp = FALSE;
                /*
                 * Action (transition from state "Step2" to state "NoTip" with prio 2): line #2  
                 */
                stTipUpStpSize = FALSE;
                /*
                 * Entry (state "NoTip"): line #1  
                 */
                stNoTipUpFlg = FALSE;
                break;
            } /* end if */
            /*
             * Condition (transition from state "Step2" to state "Deb_Step2_Step1" with prio 1): line #1  
             */
            if ( stInStepTwo == FALSE )
            {
                /*
                 * Switch to state "Deb_Step2_Step1"  
                 */
                stTipUpState = DEB_STPTWO_STPONE;
                /*
                 * Entry (state "Deb_Step2_Step1"): line #1  
                 */
                stTipUp = FALSE;
                /*
                 * Entry (state "Deb_Step2_Step1"): line #2  
                 */
                stTipUpStpSize = FALSE;
                break;
            } /* end if */
            /*
             * Static (state "Step2"): line #1  
             */
            stTipUp = TRUE;
            /*
             * Static (state "Step2"): line #2  
             */
            stTipUpStpSize = TRUE;
            break;

            default:
            break;
            
    } /* end switch */

    /***************************** End of code for TipUp STM2 *****************************/

     /* Calculate Status of big steps: CrC_201.eps */
    stStepBig = (stTipDownStpSize || stTipUpStpSize);

    /* Calculate the step size when Level2 tip down is detected: CrC_201.eps */
    if ( stTipDown == TRUE )
    {
        stKeyTwoStpDeb = TIPDOWN_STEPSIZE;
    }
    /* Calculate the step size when Level2 tip up is detected : CrC_201.eps */
    else  if ( stTipUp == TRUE )
    {
        stKeyTwoStpDeb = TIPUP_STEPSIZE;       
    }
    /* Calculate the step size when both Level2 tip up and Level2 tip down is not detected : CrC_201.eps */
    else
    {
        stKeyTwoStpDeb = (stCrCPanPlausTmp & CrC_stMskTwoStp_C);
    }

    /* Calculate the step size in case of TwoStep Tip: CrC_200.eps */
    if( stTwoStep != FALSE )
    {
        stKeyStp = stKeyTwoStpDeb;
    }
    /* Calculate the step size in case of Single Step Tip: CrC_200.eps */
    else
    {
        stKeyStp = stCrCPanPlausTmp;
    }

    /* Update the Step size to the measuring point: CrC_200.eps */
    CrC_stKeyTwoStpDeb_mp = stKeyStp;

    /* Debouncing of long Tip down information read from CAN: CrC_200.eps */
    stDecl =  (uint8)SrvX_TrnOnDly(  SrvB_GetBit( stKeyStp , 2 ) , 
                                                            &tiDeclDeb,
        SrvB_MulDiv32(CrC_tiDebDeclAcc_C, NORM_SEC_US, TIME_S_RES_REV),
                                                                   DT);

    /* deceleration information updated: CrC_200.eps  */
    SrvB_PutBit(stDeclAcc, 4, stDecl);

    /* Debouncing of long Tip Up information read from CAN: CrC_200.eps */
    stAcc  =  (uint8)SrvX_TrnOnDly(  SrvB_GetBit( stKeyStp , 3 ) , 
                                                             &tiAccDeb, 
        SrvB_MulDiv32(CrC_tiDebDeclAcc_C, NORM_SEC_US, TIME_S_RES_REV),
                                                                   DT);

    /* acceleration inforamtion updated: CrC_200.eps */
    SrvB_PutBit(stDeclAcc, 5, stAcc);

    if(CrC_swtLngTipDet_C == FALSE)
    {
        stKeyDeb = stKeyStp;
    }
    else
    {
        stKeyDeb = SrvB_AddU16((stKeyStp & CrC_stMskLngTipDet_C) , (sint32)stDeclAcc);
    }

    /*****************************************End of Debounce ********************************/

    /********************interface************************************************************/

    switch(stKeyDeb)
    {
        case 0:
        stCrCkey = 1 ;
        break;

        case 1:
        stCrCkey = 0 ;
        break;
        case 2:
        stCrCkey = 1 ;
        break;

        case  3:
        stCrCkey = 2 ;
        break;
        case 5:
        {
            if( stCrCkeyOld == 0)
            {
                if( (!stSixPos) && ((CrCtl_st == 1)||(CrCtl_st == 8)||(CrCtl_st == 13)) )
                {
                    stCrCkey = 3;
                }
                else
                {
                    stCrCkey = 4;
                }
            }
            else
            {
                stCrCkey = stCrCkeyOld;
            }
        break;
        }
        case 7:
        stCrCkey = 2;
        break;

        case 9:
        {
            if( stCrCkeyOld == 0)
            {
                if( (!stSixPos) && (CrCtl_st == 1) )
                {
                    stCrCkey = 6;
                }
                else
                {
                    stCrCkey = 7;
                }
            }
            else
            {
                stCrCkey = stCrCkeyOld;
            }
        break;
        }
        case 11:
        stCrCkey = 2;
        break;

        case 21:
        stCrCkey = 5;
        break;

        case 23:
        stCrCkey = 2;
        break;

        case 41:
        stCrCkey = 8;
        break;

        case 43:
        stCrCkey = 2;
        break;

        case 65:
        stCrCkey = 3;
        break;

        case 73:
        stCrCkey = 3;
        break;

        case 105:
        stCrCkey = 8;
        break;

        case 129:
        stCrCkey = 6;
        break;


        default:
        stCrCkey = 1;
        break;
    }
    /* measuring point updated */
    CrC_stCrCkey_mp = stCrCkey;

    /******************************************************************/


    /*************************diagonostic***********************************/

    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 0) ;

    /* bit position 0 for tester diagnostic updated */
    SrvB_PutBit(stKeySig, 0, stKeySigTmp );


    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 1) ;

    /* bit position 1 for tester diagnostic updated */
    SrvB_PutBit(stKeySig , 1 , stKeySigTmp);


    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 2) ;

    /* bit position 2 for tester diagnostic updated */
    SrvB_PutBit(stKeySig ,2, stKeySigTmp );

    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 3) ;

    /* bit position 3 for tester diagnostic updated */
    SrvB_PutBit(stKeySig ,3, stKeySigTmp );


    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 6) ;

    /* bit position 4 for tester diagnostic updated */
    SrvB_PutBit(stKeySig ,4, stKeySigTmp);


    /* bit information updated */
    stKeySigTmp = SrvB_GetBit(stCrCPanPlausTmp , 7) ;

    /* bit position 5 for tester diagnostic updated */
    SrvB_PutBit(stKeySig ,5, stKeySigTmp);


    /* bit information updated */
    if((stCrCPanError !=0))
    {
        stKeySigTmp = TRUE ;
    }
    else
    {
        stKeySigTmp = FALSE ;
    }

    /* bit position 6 for tester diagnostic updated */
    SrvB_PutBit( stKeySig , 6 , stKeySigTmp );


    /* bit position 7 for tester diagnostic updated */
    SrvB_PutBit(stKeySig ,7, stMainSwtHW );


    stCrCMnSwtDef  = ( SrvB_GetBit(stCrCPanError , 1) );

    stCrCPlaus  = ( ( SrvB_GetBit(stCrCPanError , 3) ) || (SrvB_GetBit(stCrCPanError , 4) ) );

    stCrCPanSig  =   SrvB_GetBit(stCrCPanError , 0) ;
    /*to reset the panel plausibility DFC when there is CAN timeout or DPRAM error or message error */
    stCrCPlausNew = stCrCPlaus && (!(stPrelim || stCANFailFinal) );


    /* Main switch error reported */
    /* MISRA RULE 16.10 VIOLATION: Return value not required */
    DSM_DebRepCheck(DFC_CrCMnSwtPlaus
                  , (stCrCMnSwtDef != FALSE) ?
                    DSM_FAULT_PERCENT_100
                  : DSM_FAULT_PERCENT_00
                  , 0
                  ,(uint32)DT
                   );


    /* Panel plausiblty */
    /* MISRA RULE 16.10 VIOLATION: Return value not required */
    DSM_DebRepCheck(DFC_CrCPanPlaus
                  , (stCrCPlausNew !=FALSE) ?
                    DSM_FAULT_PERCENT_100
                  : DSM_FAULT_PERCENT_00
                  , 0
                  ,(uint32)DT
                   );

    /* Panel signal error */
    /* MISRA RULE 16.10 VIOLATION: Return value not required */
    DSM_DebRepCheck( DFC_CrCPanSig
                  , (stCrCPanSig != FALSE) ?
                    DSM_FAULT_PERCENT_100
                  : DSM_FAULT_PERCENT_00
                  , 0
                  ,(uint32)DT
                   );



    /***********************************************************************/
    CrC_stPausTmpNoPAG_mp = stPausTmpNoPAG;

    CrC_stPausTmpPAG_mp = stPausTmpPAG;

    CrC_stPausTmpOne_mp = stPausTmpOne;

    CrC_stPausTmpZer_mp = stPausTmpZer;

    CrC_stPausTmpcmb_mp = stPausTmpcmb;

    CrC_stPausTmp_mp = stPausTmp;

    CrC_stMainSwtCANDeb_mp = stMainSwtCANDeb;

    CrC_stMainSwtHWDeb_mp = stMainSwtHWDeb;

    CrC_stRdyOff_mp = stRdyOff;

    CrC_stRdyOn_mp = stRdyOn;

    CrC_stMnSwtDiff_mp = stMnSwtDiff;

    CrC_stMainSwtCAN_mp = stMainSwtCAN;

    CrC_stMainSwtHW_mp = stMainSwtHW;

    CrC_stCrCPanTmp_mp = stCrCPanTmp;

    CrC_cntCrCLrn_mp = cntCrCLrn;

    CrC_stPanLrn_mp = stPanLrn;

    CrC_stPanVerOk_mp = stPanVerOk;

    CrC_stPanVerBuffer_mp = stPanVerBuffer;

    CrC_stCANFailFinal_mp = stCANFailFinal;

    CrC_stPreLim_mp = stPrelim;

    CrC_stMnButton_mp  = stMnButton ;

    /* Message updated */
    CrC_stKey =  stCrCkeyAft ;

    /* Memory element updated */
    CrC_stCrCkeyOld_mp = stCrCkeyAft;

    /* Message updated */
    CrC_stErr     =  stCrCErr ;

    /* Message updated */
    CrC_stKeySig  =  stKeySig ;

    /* Message updated */
    CrC_stSpdLim  =  stSpdLim ;

    /* Message updated */
    CrC_stPanVer  = stPanVersion ;

    /* Message updated */
    CrC_stLrnFail =  stPanChanged ;

    /* Message updated */
    CrC_stSixPos  =   stSixPos ;

    /* Message updated, with the SMLS information */
    CrC_stCodSMLS = Com_stCrCtlPanCod;

    /* Message updated */
    CrC_stTwoStep  =   stTwoStep ;

    /* Message updated */
    CrC_stStepBig  =   stStepBig ;

    /* Message updated */
    CrC_stKeyDeb  =   stKeyDeb ;

    /* Message updated */
    CrC_stPAGPan  =   swtPAGPan;

    /* Message updated */
    CrC_stMnSwtEEP =  stMnSwtEEP;

    /* Message updated */
    CrC_stMnSwtInit =  stMnSwtInit;

    /* Measuring point updated */
    CrC_stTipDownState_mp  =   stTipDownState ;

    /* Measuring point updated */
    CrC_stTipUpState_mp  =   stTipUpState ;


#if defined(CRC_END_BYP)
CRC_END_BYP
#endif

}
