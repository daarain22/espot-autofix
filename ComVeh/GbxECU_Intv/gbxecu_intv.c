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

/* global types */
#include "common.h"
/* private module interface */
#include "gbxecu_intv_inf.h"
#include "gbxecu_intv_priv.h"

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */

/* For hybridsystems a different Losstorqueinterface is used for changing
   between inner torque and clthtorque */
#if (HEVTYP_SY > 0)
    #define TRQLOSS Com_trqFrc
#else
    #define TRQLOSS RngMod_trqClthMin
#endif

/*
***************************************************************************************************
* Variables
***************************************************************************************************
*/

/*
***************************************************************************************************
* Function Name        : GbxECU_Intv_Proc_Ini
* Function description : Init process.
*
* Input messages       : Name                 Description
*                        none                 -
*
* Output messages      : Name                 Description
*                        Gbx_bTSCIntv         Initialize TSC Intervention demand status
*                        Gbx_trqTSCDes        Initialize Gearbox Absolute Inner Intervention Torque
*
* Return value         : Name                 Description
*                        void                 -
***************************************************************************************************
*/
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GbxECU_Intv_Proc_Ini(void)
{
    /* initialize Gearbox Protection messages */
    /* Gbx_bPrt = FALSE; */
    /* Gbx_bGbxIntv = FALSE; */
    initValueRAM((sint16)TRQ_MAX, &Gbx_trqPrt);
    initValueRAM((uint8)0, &Com_stGbxPrtRedTrq);

    /* initialize TSC intervention messages */
    /* Gbx_bTSCIntv = FALSE; */
    /* Gbx_bTSCNeutr = FALSE; */
    /* Gbx_bLimp = FALSE; */
    initValueRAM((sint16)TRQ_MAX, &Gbx_trqTSCDes);
    initValueRAM((sint16)TRQ_MAX, &Gbx_trqInrTSCIntv);
    initValueRAM((sint16)TRQ_MAX, &Gbx_trqTSCLead);
    initValueRAM((sint16)TIME_MS_ZERO, &Gbx_tiTSCLead);
    /* Gbx_bTSCLeadIntv  = FALSE; */
    /* Gbx_bTSCLeadNeutr = FALSE; */

    /* initialize TrqAdv intervention messages */
    /* Gbx_bTrqAdv      = FALSE; */
    /* Gbx_bTrqAdvNeutr = FALSE; */
    initValueRAM((sint16)TRQ_ZERO, &Gbx_trqAdv);

    /* initialize TII intervention messages */
    /* Gbx_bTIIIntv = FALSE; */
    /* Gbx_bTIINeutr = FALSE; */
    initValueRAM((sint16)TRQ_MIN, &Gbx_trqTIIDes);
    initValueRAM((sint16)TRQ_MIN, &Gbx_trqTIILead);
    initValueRAM((sint16)TIME_MS_ZERO, &Gbx_tiTIILead);
    /* Gbx_bTIILeadIntv  =  FALSE; */
    /* Gbx_bTIILeadNeutr = FALSE; */

    /* initialize AST intervention messages */
    /* Gbx_bASTIntv  = FALSE; */
    /* Gbx_bASTNeutr = FALSE; */
    initValueRAM((sint16)EPM_N_ZERO, &Gbx_nASTDes);
    initValueRAM((sint16)MAXSINT16, &Gbx_tiASTDes);
    initValueRAM((sint16)GRADTRQ_ZERO, &Gbx_dtrqTSCLim);
    /* Torque filter demand. It is an inverted logic */
    Gbx_bTraFltDem = TRUE;

    /* these messages are not available, set to default value */
    /* Gbx_rFanClgDem = 0; */
    /* Gbx_tClntDes = 0; */

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_GbxPrt);
    ComCIL_InitSignalQuality(DSQ_GbxTSCIntv);
    ComCIL_InitSignalQuality(DSQ_GbxLimp);
    ComCIL_InitSignalQuality(DSQ_GbxTSCLead);
    ComCIL_InitSignalQuality(DSQ_GbxTrqAdv);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
***************************************************************************************************
* Function Name        : GbxECU_Intv_Proc
* Function description : Coordinator Process for Gearbox Intervention/Protection
*
* Input messages       : Name                    Description
*                        none                    -
*
* Output messages      : Name                    Description
*                        none                    -
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GbxECU_Intv_Proc(void)
{
    /* Gearbox Protection */
    #if (GBXPRTVAR_SY == 0)
    GbxECU_Prt_inl();
    #else
    GbxECU_TrqPrt_inl();
    #endif

    /* TSC intervention */
    GbxECU_TSCIntv_inl();

    /* TSC lead intervention */
    GbxECU_TSCLead_inl();

    /* TII intervention */
    GbxECU_TIIIntv_inl();

    /* TSC lead intervention */
    GbxECU_TIILead_inl();

    /* Torque info in advance */
    GbxECU_TrqAdv_inl();

    /* AST intervention */
    GbxECU_ASTIntv_inl();

    /* set the gearbox intervention based on TSC or TII interventions */
    Gbx_bGbxIntv = (Gbx_bTSCIntv || Gbx_bTIIIntv);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * GbxECU_Prt_inl
 *
 * The function implements the gearbox protection CAN interface.
 * NOTE: This function has to be used instead of GbxECU_TrqPrt_inl if PT package has NOT
 *       implemented C4227. So if PT package does NOT include C4227, GBXPRTVAR_SY needs to be
 *       set to 0.
 *
 * \param   None
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso GbxECU_Prt_inl
 ***************************************************************************************************
 */

#if (GBXPRTVAR_SY == 0)
static inline void GbxECU_Prt_inl(void)
{
    sint16 trqPrt;        /* Selected gearbox torque protection */
    uint8 stIntv;         /* Local message to get the status of GBX intervention */
    bool  bFrmEna;         /* CAN frame activation status */
    bool  bMsgEna;         /* Enable the updation of ASW messages */
    bool  bNoTmpCANErr;    /* Temporary CAN error status (FALSE: CAN error, TRUE: no CAN error) */
    bool  bNoFinalCANErr;  /* Final CAN error status (FALSE: CAN error, TRUE: no CAN error) */
    bool  bPrt;            /* gearbox protection status */
    bool  chkGbxPrt;       /* Gearbox protection status */

    /* Initialize all the local variable */
    bFrmEna = FALSE;
    bMsgEna = FALSE;
    /* Set default values for gearbox protection local variables */
    bPrt = FALSE;
    chkGbxPrt = FALSE;
    trqPrt = TRQ_MAX;
    stIntv = FALSE;

    /* This assingment is required to set the initial conditions for GBX01,GBX02,GBX03 frames */
    bNoTmpCANErr   = TRUE;
    bNoFinalCANErr = TRUE;


    /************************************************************************************
    The Frame check Sequence should not be changed. Please be careful while including any
    new frame checks here.
    **************************************************************************************/

    /* check if GBX01 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* Message updation is disabled  */
        /* bMsgEna =FALSE ;   */

        /* get Temporary CAN error status */
        bNoTmpCANErr   = (DSM_GetDscPermission(FId_ComGBX01DefTmp) && bNoTmpCANErr);

        /* get Final CAN error status */
        bNoFinalCANErr = (DSM_GetDscPermission(FId_ComGBX01Def) && bNoFinalCANErr);
    }
     /* check if GBX02 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX02_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* Message updation is disabled */
        /*bMsgEna =FALSE ;         */

        /* get Temporary CAN error status */
        bNoTmpCANErr   = (DSM_GetDscPermission(FId_ComGBX02DefTmp) && bNoTmpCANErr);

        /* get Final CAN error status */
        bNoFinalCANErr = (DSM_GetDscPermission(FId_ComGBX02Def) && bNoFinalCANErr);
    }
    /* check if GBX03 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* Message updation is enabled */
        bMsgEna =TRUE ;

        /* get Temporary CAN error status */
        bNoTmpCANErr    = (DSM_GetDscPermission(FId_ComGBX03DefTmp) && bNoTmpCANErr);

        /* get Final CAN error status */
        bNoFinalCANErr = (DSM_GetDscPermission(FId_ComGBX03Def) && bNoFinalCANErr);

        /* get gearbox protection status (inverted logic on CAN) */
        bPrt = SrvB_GetBit(Com_stTraPrt, COM_STGBX03_GBXPRT_BP);

        /* Get Gearbox protection torque */
        trqPrt = Com_trqPrt;

        /* Activate the Gearbox protection status check */
        chkGbxPrt = TRUE;
        stIntv = FALSE;
    }
    /* check if TSC3 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        bMsgEna =TRUE ;

        /* getTemporary CAN error status */
        bNoTmpCANErr = DSM_GetDscPermission(FId_ComTSC3DefTmp);

        /*DSQ_GbxPrt will set to DSM_QUAL_DEFAULT in case of Preliminary error */
        bNoFinalCANErr = bNoTmpCANErr ;

        /* get gearbox protection status (inverted logic on CAN) */
        bPrt = !SrvB_GetBit(Com_stTSC3, COM_STTSC3_GBXPRT_BP);

        /* Get Gearbox protection torque */
        trqPrt = Com_trqPrt;

        /* Activate the Gearbox protection status check */
        chkGbxPrt = TRUE;
        stIntv = FALSE;
    }
    /* Check if GME frame is activated only if TSC3 is not activated */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP) != FALSE )
    {
        /* Frame enabled */
        bFrmEna = TRUE;

        bMsgEna =TRUE ;

        /* Get Temporary CAN error status for GME frame */
        bNoTmpCANErr = DSM_GetDscPermission(FId_ComGMEDefTmp);

        /*DSQ_GbxPrt will set to DSM_QUAL_DEFAULT in case of Preliminary error */
        bNoFinalCANErr = bNoTmpCANErr ;


        /* Select the gearbox protection status */
        if (Com_swtGbxPrt_C == COM_GBXPRT_GBXINTV)
        {
            /* Select the gearbox protection signals from Gearbox intervention */
            stIntv = Com_stGbxIntv;
            trqPrt = Com_trqGbxIntv;
        }
        else
        {
            /* Select the gearbox protection signals from Lead intervention */
            stIntv = Com_stLeadIntv;
            trqPrt = Com_trqLead;
        }

        /* Get Gearbox Protection active status */
        bPrt = (stIntv == COM_GBXPRT_ACTV);
        chkGbxPrt = bPrt;
    }
    /* check if TSC1 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP) )
    {
        /* TSC3 frame enable is disabled */
        bFrmEna = FALSE;


        /* In case TSC3 frame is disabled and TSC1 frame is enabled, the DSQ is set depending on */
        /* the TSC1 CAN errors. This is necessary for the functionality "gearbox protection in */
        /* case of CAN error" */
        (void)ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_DEFAULT,
                                   &FId_ComTSC1DefTmp,
                                   &FId_ComTSC1Def,
                                   &DSQ_GbxPrt,
                                   FALSE,
                                   NULL);

        /* Gbx_bPrt and Gbx_trqPrt contain the initalisation values, nothing to do here */
    }
    /* When none of the frame is enabled */
    else
    {
        /* Do Nothing --All the local variables are already initialized */
    }
    /* check if TSC3 or GME or (GBX01 || GBX02 || GBX03) frame is enabled */
    if ( bFrmEna != FALSE )
    {
        /* in case of GBX01 ,GBX02 don't update the messages*/
        if (bMsgEna != FALSE )
        {
            /* check for  final error */
            if((bNoFinalCANErr != FALSE) )
            {
                /* check for Temporary error*/
                if ( (bNoTmpCANErr != FALSE) )
                {
                    if ((trqPrt != FRM_NEUTVAL_S16) && (trqPrt != FRM_ERRVAL_S16) && (stIntv != FRM_ERRVAL_U8))
                    {
                        /* Get gearbox protection status */
                        Gbx_bPrt = bPrt;

                        if (chkGbxPrt != FALSE)
                        {
                            /* Get gearbox protection clutch torque for ASW */
                            Gbx_trqPrt = ComCIL_TransCANTRQ2TRQ( trqPrt,
                                                                (uint8)COMCIL_INR2CLTH,
                                                                (uint16)Com_trqMaxNorm_C,
                                                                #if (TRQ_WOTRAINTV_SY == 0)
                                                                    CoETS_trqUnFltLtd,
                                                                #else
                                                                    TRQ_ZERO,
                                                                #endif
                                                                TRQLOSS,
                                                                TRQ_ZERO,
                                                                TRANS_R_ONE,
                                                                TRANS_R_ONE
                                                                );
                        }
                        else
                        {
                            /* Set default values for Gearbox Protection torque */
                            Gbx_trqPrt = TRQ_MAX;
                        }
                    }
                    else
                    {
                        /* Set default values for Gearbox Protection torque */
                        Gbx_trqPrt = TRQ_MAX;
                        Gbx_bPrt = FALSE;
                    }
                }
                /* Incase of Preliminary CAN error */
                else
                {
                    /* for GBX01 ,GBX02,GBX03 frame DSQ_GbxPrt  have PREMFROZEN state hence Freeze the
                       message */
                }
            }
            /* incase of final error */
            else
            {
                /* set default values */
                Gbx_trqPrt = TRQ_MAX;
                Gbx_bPrt = FALSE;
            }
        }
        else
        {
            /* Incase of GBX01 ,GBX02  frame enable ----do nothing */
        }
        /* report signal quality depending on CAN error or error pattern received for Com_trqPrt */
        (void)ComCIL_SetSignalQual2((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                  bNoTmpCANErr,
                                  bNoFinalCANErr,
                                  &DSQ_GbxPrt,
                                  (bool)((trqPrt == FRM_ERRVAL_S16) ||(stIntv == FRM_ERRVAL_U8)),
                                  NULL);
    }
    else
    {
        /* If gearbox protection is disabled, all interface Gbx_bPrt and Gbx_trqPrt */
        /* contain the initalisation values */
    }
}
#endif /* #if (GBXPRTVAR_SY == 0) */


/**
 ***************************************************************************************************
 * GbxECU_TrqPrt_inl
 *
 * The function implements the gearbox protection CAN interface.
 * NOTE: This function has to be used instead of GbxECU_Prt_inl if PT package has implemented
 *       C4227. So if PT package includes C4227, GBXPRTVAR_SY needs to be set to 1.
 *
 * \param   None
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso GbxECU_Prt_inl
 ***************************************************************************************************
 */

#if (GBXPRTVAR_SY != 0)
static inline void GbxECU_TrqPrt_inl(void)
{
    sint16 trqPrt = TRQ_MAX;
    bool bPrtIntv = FALSE;
    bool bPrtErr = FALSE;

    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    /* ----------------------------------------------------------------------------------------- */
    /*                      Gearbox torque protection for CAN version V6.x                       */
    /* ----------------------------------------------------------------------------------------- */

    /* gearbox torque protection via Getriebe_03 */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP) != FALSE)
    {
        /* check for valid intervention */
        bPrtIntv = (bool)( (DSM_GetDscPermission(FId_ComGBX03DefTmp) != FALSE) &&
                           (SrvB_GetBit(Com_stTraPrt, 1) != FALSE) &&
                           (Com_trqPrt != FRM_ERRVAL_S16) &&
                           (Com_trqPrt != FRM_NEUTVAL_S16) );

        /* if intervention is valid, set protection torque */
        trqPrt = (sint16)((bPrtIntv != FALSE) ? Com_trqPrt : TRQ_MAX);

        /* invalid gearbox protection request */
        bPrtErr = (bool)( (SrvB_GetBit(Com_stTraPrt, 1) != FALSE) &&
                          (Com_trqPrt == FRM_ERRVAL_S16) );
    }
    else
    {
        bPrtErr = FALSE;
        bPrtIntv = FALSE;
        trqPrt = TRQ_MAX;
    }

    #else
    /* ----------------------------------------------------------------------------------------- */
    /*                    Gearbox torque protection for CAN version V4.x/V5.x                    */
    /* ----------------------------------------------------------------------------------------- */

    bool bPrtTSC1 = FALSE;
    bool bPrtTSC3 = FALSE;
    bool bPrtGME = FALSE;
    bool bPrtTSC1Err = FALSE;
    bool bPrtTSC3Err = FALSE;
    bool bPrtGMEErr = FALSE;
    sint16 trqPrtTSC1 = TRQ_MAX;
    sint16 trqPrtTSC3 = TRQ_MAX;
    sint16 trqPrtGME = TRQ_MAX;

    /* gearbox torque protection via Getriebe_1 */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP) != FALSE)
    {
        /* check for valid intervention */
        bPrtTSC1 = (bool)( ( (SrvB_GetBit(Com_stTSC1, 1) != FALSE) &&
                             (SrvB_GetBit(Com_swtGbxPrtRedTrq_C, 0) != FALSE)
                           ) ||
                           ( (Com_stLnchCtlActv != FALSE) &&
                             (SrvB_GetBit(Com_swtGbxPrtRedTrq_C, 1) != FALSE)
                           ) );

        bPrtTSC1 = (bool)( (DSM_GetDscPermission(FId_ComTSC1DefTmp) != FALSE) &&
                           (bPrtTSC1 != FALSE) &&
                           (Com_rtrqInrTSC1 != FRM_ERRVAL_U8) &&
                           (Com_rtrqInrTSC1 != FRM_NEUTVAL_U8) );

        /* update status that decresing gearbox intervention torque is used as protection torque */
        Com_stGbxPrtRedTrq = bPrtTSC1;

        /* if intervention is valid, set protection torque */
        if (bPrtTSC1 != FALSE)
        {
            /* convert relative torque to inner torque */
            trqPrtTSC1 = ComCIL_TransCANTRQ2TRQ((sint16)Com_rtrqInrTSC1,
                                                (uint8)COMCIL_REL2INR,
                                                (uint16)Com_trqMaxNorm_C,
                                                TRQ_ZERO,
                                                TRQ_ZERO,
                                                TRQ_ZERO,
                                                TRANS_R_ONE,
                                                TRANS_R_ONE);
        }
        else
        {
            trqPrtTSC1 = TRQ_MAX;
        }

        /* no invalid gearbox protection request */
        bPrtTSC1Err = FALSE;
    }

    /* gearbox torque protection via Getriebe_3_Momente */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP) != FALSE)
    {
        /* check for valid intervention */
        bPrtTSC3 = (bool)( (DSM_GetDscPermission(FId_ComTSC3DefTmp) != FALSE) &&
                           (SrvB_GetBit(Com_stTSC3, 1) == FALSE) &&
                           (Com_trqPrt != FRM_ERRVAL_S16) &&
                           (Com_trqPrt != FRM_NEUTVAL_S16) );

        /* if intervention is valid, set protection torque */
        trqPrtTSC3 = (sint16)((bPrtTSC3 != FALSE) ? Com_trqPrt : TRQ_MAX);

        /* invalid gearbox protection request */
        bPrtTSC3Err = (bool)( (SrvB_GetBit(Com_stTSC3, 1) != FALSE) ||
                              (Com_trqPrt == FRM_ERRVAL_S16) );
    }

    /* gearbox torque protection via GME */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP) != FALSE )
    {
        /* select gearbox protection source */
        if (Com_swtGbxPrt_C == COM_GBXPRT_GBXINTV)
        {
            bPrtGME = (bool)(Com_stGbxIntv == COM_GBXPRT_ACTV);
            bPrtGMEErr = (bool)(Com_stGbxIntv == FRM_ERRVAL_U8);
            trqPrtGME = Com_trqGbxIntv;
        }
        else
        {
            bPrtGME = (bool)(Com_stLeadIntv == COM_GBXPRT_ACTV);
            bPrtGMEErr = (bool)(Com_stLeadIntv == FRM_ERRVAL_U8);
            trqPrtGME = Com_trqLead;
        }

        /* invalid gearbox protection request */
        bPrtGMEErr = (bool)( (bPrtGMEErr != FALSE) ||
                             (trqPrtGME == FRM_ERRVAL_S16) );

        /* check for valid intervention */
        bPrtGME = (bool)( (DSM_GetDscPermission(FId_ComGMEDefTmp) != FALSE) &&
                          (bPrtGME != FALSE) &&
                          (trqPrtGME != FRM_ERRVAL_S16) &&
                          (trqPrtGME != FRM_NEUTVAL_S16) );

        /* if intervention is valid, set protection torque */
        trqPrtGME = (sint16)((bPrtGME != FALSE) ? trqPrtGME : TRQ_MAX);
    }

    /* calculate gearbox protection status */
    bPrtIntv = (bool)(bPrtTSC1 || bPrtTSC3 || bPrtGME);
    bPrtErr = (bool)(bPrtTSC1Err || bPrtTSC3Err || bPrtGMEErr);

    /* calculate gearbox protection torque */
    trqPrt = SrvB_Min(trqPrtTSC1, trqPrtTSC3);
    trqPrt = SrvB_Min(trqPrt, trqPrtGME);

    #endif /* #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */


    /* ----------------------------------------------------------------------------------------- */
    /*           Common block for gearbox torque protection (CAN version independet)             */
    /* ----------------------------------------------------------------------------------------- */

    /* update intervention status */
    Gbx_bPrt = bPrtIntv;

    /* update gearbox protection torque */
    if (bPrtIntv != FALSE)
    {
        /* convert inner torque to clutch torque */
        Gbx_trqPrt = ComCIL_TransCANTRQ2TRQ( trqPrt,
                                            (uint8)COMCIL_INR2CLTH,
                                            (uint16)Com_trqMaxNorm_C,
                                            #if (TRQ_WOTRAINTV_SY == 0)
                                                CoETS_trqUnFltLtd,
                                            #else
                                                TRQ_ZERO,
                                            #endif
                                            TRQLOSS,
                                            TRQ_ZERO,
                                            TRANS_R_ONE,
                                            TRANS_R_ONE
                                            );
    }
    else
    {
        Gbx_trqPrt = TRQ_MAX;
    }


    /* gearbox protection in case of CAN error ("Autarker Getriebeschutz") */
    bPrtErr = ( (DSM_GetDscPermission(FId_ComGbxPrt) == FALSE) ||
                (bPrtErr != FALSE) );

    /* report signal quality depending on error state */
    DSM_RepSignalQuality(DSQ_GbxPrt, (bPrtErr != FALSE) ? COMCIL_QUAL_DEFAULT : COMCIL_QUAL_OK);
}
#endif /* #if (GBXPRTVAR_SY != 0) */


/*
***************************************************************************************************
* Function Name        : GbxECU_TSCIntv_inl
* Function description : TSC intervention
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          bit mask of enabled RX frames
*                        Com_stTSC1              TSC - Requestbit
*                        Com_rtrqInrTSC1         Relative Inner Torque
*                        Com_stTSC3              Status bits received via TSC3 frame
*                        Com_stGbx.1             Desired Engine Torque release information
*                        Com_stGbxIntv           Status of gearbox torque demand
*                        Com_trqGbxIntv          Gearbox intervention torque
*                        CoETS_trqUnFltLtd       Low Idle Governor Torque
*                        RngMod_trqClthMin       Accessories- and Friction Troque
*
* Output messages      : Name                    Description
*                        Gbx_bTSCIntv            Decreasing intervention status
*                        Gbx_trqTSCDes           Gearbox Intervention (Cluth Troque)
*                        Gbx_trqInrTSCIntv       Gearbox Intervention (Inner Torque)
*                        Gbx_bTraFltDem          Transmission filter Demand
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/
static inline void GbxECU_TSCIntv_inl(void)
{
    sint16 trqTSCDes;     /* intervention torque from TSC1 message */
    sint16 trqInrTSCIntv; /* inner intervention torque from TSC1 message */
    uint8 FrmBitIdx;      /* enable bit position of CAN frame which supplys the CAN signal*/
    bool bTSCIntv;        /* TSC intervention status */
    bool bTSCNeutr;       /* TSC torque neutral value received */
    bool stErrPat;        /* error pattern received */
    bool bFrmEna;         /* CAN frame activation status */
    bool bNoCANErr;       /* CAN error status (FALSE: CAN error, TRUE: no CAN error) */


    /* check if TSC3 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP) )
    {
        FrmBitIdx = COM_RXFRM_TSC3_BP;
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* get CAN error status */
        bNoCANErr = DSM_GetDscPermission(FId_ComTSC3DefTmp);

        /* get TSC intervention demand status */
        bTSCIntv = (bool)((Com_stGbxIntv == COM_STGBXINTV_TSC) && bNoCANErr);

        /* check if additional release conditions shall be considered */
        if (Com_swtTSCRlsCond_C == FALSE)
        {
            /* check for gear shift active to release TSC intervention */
            bTSCIntv = (bool)(bTSCIntv && SrvB_GetBit(Com_stTSC3, COM_STTSC3_GEARSHFTACTV_BP));
        }
        else
        {
            /* nothing to do here */
        }
    }
    /* Check if GME frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP) != FALSE )
    {
        FrmBitIdx = COM_RXFRM_GME_BP;
        /* GME frame is enabled */
        bFrmEna = TRUE;

        /* Get CAN error status of GME frame */
        bNoCANErr = DSM_GetDscPermission(FId_ComGMEDefTmp);

        /* Get TSC intervention demand status */
        bTSCIntv = (bool)((Com_stGbxIntv == COM_STGBXINTV_TSC) && bNoCANErr);
    }
    /* check if GBX01 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP) )
    {
        FrmBitIdx = COM_RXFRM_GBX01_BP;
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* get CAN error status */
        bNoCANErr = DSM_GetDscPermission(FId_ComGBX01DefTmp);

        /* get TSC intervention demand status */
        bTSCIntv = (bool)( (Com_stGbxIntv == COM_STGBXINTV_TSC)  && bNoCANErr);

        /* check if additional release conditions shall be considered */
        if (Com_swtTSCRlsCond_C == FALSE)
        {
            /* check for gear shift active or slip start to release TSC intervention */
            bTSCIntv = bTSCIntv &&
                       ( SrvB_GetBit(Com_stGbx, COM_STGBX01_GEARSHFTACTV_BP) ||
                         SrvB_GetBit(Com_stSlipStrtSpdIntv, 0)
                       );
        }
        else
        {
            /* nothing to do here */
        }

        /* when no CAN error and Transmission filter demand is active */
        if ( (bNoCANErr != FALSE) && (Com_stGbxIntv == COM_STGBXINTV_TRAFLTDEM) )
        {
            Gbx_bTraFltDem = FALSE ;
        }
        else
        {
            Gbx_bTraFltDem = TRUE;
        }
    }
    else
    {
        /* TSC3, GME and GBX01 frames disabled */
        bFrmEna = FALSE;

        /* CAN error status for TSC3, GME and GBX01 */
        bNoCANErr = FALSE;

        /* Do not release TSC intervention for TSC3 or GME or GBX01 */
        bTSCIntv = FALSE;

        /* this variable is not used if bFrmEna = FALSE, but to avoid MISRA warning set it to 0 */
        FrmBitIdx = 0;
    }


    /* --- TSC intervention via TSC3 or GME or GBX01 ------------------------------------------- */
    /* If TSC3 (or GME) frame is enabled, TSC intervention is done via TSC3 (or GME), otherwise
       TSC1 frame is used */
    if (bFrmEna != FALSE)
    {
        /* check for temporary TSC3 or GME frame error */
        if (bNoCANErr != FALSE)
        {
            /* Get neutral value received status  */
            bTSCNeutr = (bool)(Com_trqGbxIntv == FRM_NEUTVAL_S16);

            /* Get TSC intervetion torque error pattern */
            stErrPat = (bool)(Com_trqGbxIntv == FRM_ERRVAL_S16);

            /* if neutral value is received or no intervention active or error pattern received */
            if ( bTSCNeutr || (!bTSCIntv) || stErrPat)
            {
                /* set default values */
                trqTSCDes = TRQ_MAX;
                trqInrTSCIntv = TRQ_MAX;
            }
            /* TCS intervention active */
            else
            {
                /* absolute inner torque */
                trqInrTSCIntv = Com_trqGbxIntv;
                /* convert to cluth torque */
                trqTSCDes = ComCIL_TransCANTRQ2TRQ( Com_trqGbxIntv,
                                                    (uint8)COMCIL_INR2CLTH,
                                                    (uint16)Com_trqMaxNorm_C,
                                                    #if (TRQ_WOTRAINTV_SY == 0)
                                                        CoETS_trqUnFltLtd,
                                                    #else
                                                        TRQ_ZERO,
                                                    #endif
                                                    TRQLOSS,
                                                    TRQ_ZERO,
                                                    TRANS_R_ONE,
                                                    TRANS_R_ONE );
            }
        }
        else
        {
            bTSCIntv = FALSE;
            bTSCNeutr = FALSE;
            trqTSCDes = TRQ_MAX;
            trqInrTSCIntv = TRQ_MAX;
        } /* END: check for TSC3 message error */

        /* update TSC interface messages */
        Gbx_bTSCIntv = bTSCIntv;
        Gbx_bTSCNeutr = bTSCNeutr;
        Gbx_trqTSCDes = trqTSCDes;
        Gbx_trqInrTSCIntv = trqInrTSCIntv;

        /* check if error value or error pattern has been received for Com_trqGbxIntv or */
        /* Com_stGbxIntv */
        stErrPat = (bool)( (Com_trqGbxIntv == FRM_ERRVAL_S16) ||
                           (Com_stGbxIntv == FRM_ERRVAL_U8) );

        /* report signal quality depending on CAN error status and error pattern received */
        (void) ComCIL_RepSignalQualityEx(FrmBitIdx,
                                         BusDiag_bTDiagStrt,
                                         bNoCANErr,
                                         bNoCANErr,
                                         &DSQ_GbxTSCIntv,
                                         stErrPat,
                                         NULL);
    }

    /* --- TSC intervention via TSC1 ----------------------------------------------------------- */
    /* if TSC1 frame is enabled and TSC3 frame is not enabled, TSC intervention is done via TSC1 */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP) )
    {
        /* Check for TSC1 message error */
        if (DSM_GetDscPermission(FId_ComTSC1DefTmp))
        {
            /* init neutral value status */
            bTSCNeutr = FALSE;

            /* Get TSC Intervention demand status */
            bTSCIntv = (bool)( (SrvB_GetBit(Com_stTSC1, COM_STTSC1_DEMBIT_BP) != FALSE) &&
                               (Com_stGbxPrtRedTrq == FALSE) );

            /* Check for the neutral value or error value recieved*/
            switch (Com_rtrqInrTSC1)
            {
                /* In case of neutral value received */
                case FRM_NEUTVAL_U8:
                {
                    trqTSCDes = TRQ_MAX;
                    trqInrTSCIntv = TRQ_MAX;
                    bTSCNeutr = TRUE;
                    break;
                }
                /* In case of error value received */
                case FRM_ERRVAL_U8:
                {
                    trqTSCDes = TRQ_MAX;
                    trqInrTSCIntv = TRQ_MAX;
                    break;
                }

                default:
                {
                    if (bTSCIntv != FALSE)
                    {
                        /* translate to Absolute Inner Torque */
                        trqInrTSCIntv = ComCIL_TransCANTRQ2TRQ( (sint16)Com_rtrqInrTSC1,
                                                                (uint8)COMCIL_REL2INR,
                                                                (uint16)Com_trqMaxNorm_C,
                                                                TRQ_ZERO,
                                                                TRQ_ZERO,
                                                                TRQ_ZERO,
                                                                TRANS_R_ONE,
                                                                TRANS_R_ONE
                                                               );
                        trqTSCDes = ComCIL_TransCANTRQ2TRQ( (sint16)Com_rtrqInrTSC1,
                                                            COMCIL_REL2CLTH,
                                                            Com_trqMaxNorm_C,
                                                            #if (TRQ_WOTRAINTV_SY == 0)
                                                                CoETS_trqUnFltLtd,
                                                            #else
                                                                TRQ_ZERO,
                                                            #endif
                                                            TRQLOSS,
                                                            TRQ_ZERO,
                                                            TRANS_R_ONE,
                                                            TRANS_R_ONE
                                                           );
                    }
                    else
                    {
                        /* intervention not active, use default values */
                        trqTSCDes = TRQ_MAX;
                        trqInrTSCIntv = TRQ_MAX;
                    }

                    break;
                }
            }
        }
        /* TSC1 message error */
        else
        {
            bTSCIntv = FALSE;
            bTSCNeutr = FALSE;
            trqTSCDes = TRQ_MAX;
            trqInrTSCIntv = TRQ_MAX;
        }

        /* update TSC interface messages */
        Gbx_bTSCIntv = bTSCIntv;
        Gbx_bTSCNeutr = bTSCNeutr;
        Gbx_trqTSCDes = trqTSCDes;
        Gbx_trqInrTSCIntv = trqInrTSCIntv;


        /* Examine if there is a preliminary CAN error or error pattern for Com_rtrqInrTSC1 received */
        (void) ComCIL_RepSignalQuality(COM_RXFRM_TSC1_BP,
                                       BusDiag_bTDiagStrt,
                                       &FId_ComTSC1DefTmp,
                                       &FId_ComTSC1Def,
                                       &DSQ_GbxTSCIntv,
                                       (bool)(Com_rtrqInrTSC1 == FRM_ERRVAL_U8),
                                       NULL);
    }
    else
    {

        /* If TSC intervention is disabled, all TSC interfaces Gbx_bTSCIntv, Gbx_trqTSCDes and */
        /* Gbx_trqInrTSCIntv contain the initalisation values */
    }


    /* --- TSC Limp Home ----------------------------------------------------------------------- */
    /* check if TSC1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC1_BP) )
    {
        /* Status from gearbox ecu in limp home mode */
        Gbx_bLimp = SrvB_GetBit(Com_stTSC1, COM_STTSC1_LMPHM_BP);

        /*check if TSC1 frame is in Preliminary  error */
        if (DSM_GetDscPermission(FId_ComTSC1DefTmp) != FALSE)
        {
            /* Report error pattern to DSM */
            (void)DSM_DebRepCheck( DFC_GbxLimp
                                 , (Gbx_bLimp != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                 , 0
                                 , (uint32)DT);
        }
        else
        {
            /* Reset the error debouncing of  DFC */
            DSM_ResetDebounce(DFC_GbxLimp);
        }
        /* Examine if there is a preliminary CAN error or error pattern for Com_rtrqInrTSC1 received */
        (void) ComCIL_RepSignalQuality(COM_RXFRM_TSC1_BP,
                                       BusDiag_bTDiagStrt,
                                       &FId_ComTSC1DefTmp,
                                       &FId_ComTSC1Def,
                                       &DSQ_GbxLimp,
                                       FALSE,
                                       NULL );
    }
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GBX03_BP) )
    {
        /* Status from gearbox ecu in limp home mode */
        Gbx_bLimp = SrvB_GetBit(Com_stTSC1, COM_STTSC1_LMPHM_BP);

        /*check if GBX03 frame is in Preliminary  error */
        if (DSM_GetDscPermission(FId_ComGBX03DefTmp) != FALSE)
        {
            /* Report error pattern to DSM */
            (void)DSM_DebRepCheck( DFC_GbxLimp
                                 , (Gbx_bLimp != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                 , 0
                                 , (uint32)DT);
        }
        else
        {
            /* Reset the error debouncing of  DFC */
            DSM_ResetDebounce(DFC_GbxLimp);
        }

        /* Examine if there is a preliminary CAN error or error pattern for Com_rtrqInrTSC1 received */
        (void) ComCIL_RepSignalQuality(COM_RXFRM_GBX03_BP,
                                       BusDiag_bTDiagStrt,
                                       &FId_ComGBX03DefTmp,
                                       &FId_ComGBX03Def,
                                       &DSQ_GbxLimp,
                                       FALSE,
                                       NULL );
    }
    else
    {
        /*Set the tested flag for DFC_GbxLimp */
        ComCIL_SetTstFlag(&DFC_GbxLimp);
    }
}
/*
***************************************************************************************************
* Function Name        : GbxECU_TSCLead_inl
* Function description : TSC Lead intervention
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          Bit mask of enabled RX frames
*                        Com_dTrqId              Torque Ident
*                        Com_trqLead             TSC / TII intervention lead torque
*                        Com_tiLead              TSC / TII intervention lead time
*
* Output messages      : Name                    Description
*                        Gbx_trqTSCLead          TSC intervention lead torque
*                        Gbx_tiTSCLead           TSC intervention lead time
*                        Gbx_bTSCLeadIntv        TSC Lead Intervention Status
*                        Gbx_bTSCLeadNeutr       eutral value status for TSC Lead intervention
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/
static inline void GbxECU_TSCLead_inl(void)
{
    sint16 trqTSCLead;
    sint16 tiTSCLead;
    bool bTSCLeadNeutr;     /* neutral value received status */
    bool stErrPat;          /* Error Pattern received status */

    /* check if TSC3 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC3_BP) )
    {
        /* Check if no CAN error is present AND NO error values present for the messages )  */
        if(DSM_GetDscPermission(FId_ComTSC3DefTmp) != FALSE)
        {
            /* Update TSC Lead Intervention Status  messages */
            Gbx_bTSCLeadIntv = (bool)((Com_dTrqId == COM_DTRQID_TSCLEAD) ||
                                      (Com_stGbxIntv == COM_STGBXINTV_TSC)) ;
            /* Get neutral value received status  */
            bTSCLeadNeutr = (bool)(Com_trqLead == FRM_NEUTVAL_S16);

            /*Get Error Value received status */
            stErrPat = (bool )(Com_dTrqId == FRM_ERRVAL_U8);
            /* Check if Lead intervention is not active or Neutral value received  or error value
               received */
            if ((!Gbx_bTSCLeadIntv ) || bTSCLeadNeutr || stErrPat )
            {
                /*update with Replacement value */
                trqTSCLead = TRQ_MAX ;
                tiTSCLead =  TIME_MS_ZERO;
            }
            else
            {
                /*Update with Com messages */
                tiTSCLead =  Com_tiLead;
                /* convert to cluth torque */
                trqTSCLead = ComCIL_TransCANTRQ2TRQ( Com_trqLead,
                                                    (uint8)COMCIL_INR2CLTH,
                                                    TRQ_ZERO,
                                                    #if (TRQ_WOTRAINTV_SY == 0)
                                                        CoETS_trqUnFltLtd,
                                                    #else
                                                        TRQ_ZERO,
                                                    #endif
                                                    TRQLOSS,
                                                    TRQ_ZERO,
                                                    TRANS_R_ONE,
                                                    TRANS_R_ONE );
            }
        }
        else
        {
            /* Update with Replacement value */
            bTSCLeadNeutr    = FALSE;
            trqTSCLead       = TRQ_MAX ;
            tiTSCLead        = TIME_MS_ZERO;
            Gbx_bTSCLeadIntv = FALSE;
        }
        /* Update ASW messages */
        Gbx_bTSCLeadNeutr = bTSCLeadNeutr;
        Gbx_trqTSCLead    = trqTSCLead ;
        Gbx_tiTSCLead     = tiTSCLead;

        /* Examine if there is a preliminary CAN error or error pattern for Com_rtrqInrTSC1 received */
        (void) ComCIL_RepSignalQuality(COM_RXFRM_TSC3_BP,
                                       BusDiag_bTDiagStrt,
                                       &FId_ComTSC3DefTmp,
                                       &FId_ComTSC3DefTmp,
                                       &DSQ_GbxTSCLead,
                                       (bool)((Com_dTrqId == FRM_ERRVAL_U8) ||
                                              (Com_stGbxIntv == FRM_ERRVAL_U8)),
                                       NULL);
    }
    else
    {

        /* If none of the frame is enabled , all interface Gbx_bTSCLeadIntv , Gbx_bTSCLeadNeutr ,
        Gbx_trqTSCLead , Gbx_tiTSCLead  contain the initalisation values */
    }
}
/*
***************************************************************************************************
* Function Name        : GbxECU_TIIIntv_inl
* Function description : TII intervention
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          Bit mask of enabled RX frames
*                        Com_stTSC3              Status bits received via TSC3 frame
*                        Com_stGbx.0             Gear shift Active Information
*                        Com_stGbxIntv           Status of gearbox torque demand
*                        Com_trqGbxIntv          Gearbox intervention torque
*
* Output messages      : Name                    Description
*                        Gbx_bTIIIntv            TII intervention demand bit
*                        Gbx_bTIINeutr           TII intervention neutral value received
*                        Gbx_trqTIIDes           TII intervention torque
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/

static inline void GbxECU_TIIIntv_inl(void)
{
    sint16 trqTIIDes;       /* TII clutch torque */
    bool bTIIIntv;          /* TII intervetion release flag */
    bool bTIINeutr;         /* neutral value for TII torque received */
    bool stErrPat;          /* error pattern received */
    bool bFrmEna;           /* CAN frame activation status */
    bool bNoCANErr;         /* CAN error status (FALSE: CAN error, TRUE: no CAN error) */


    /* check if TSC3 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* get CAN error status */
        bNoCANErr = DSM_GetDscPermission(FId_ComTSC3DefTmp);

        /* get TII intervention release flag */
        bTIIIntv = (bool)( (Com_stGbxIntv == COM_STGBXINTV_TII) && bNoCANErr );

        /* Com_stTSC3.0 can be activated or deactivated through the switch */
        if (Com_swtTIIRlsCond_C == FALSE)
        {
            /* For updation of TII intervention also consider "Gear Shift Active information " */
            bTIIIntv =  bTIIIntv && SrvB_GetBit(Com_stTSC3, COM_STTSC3_GEARSHFTACTV_BP);
        }
        else
        {
            /* Do Nothing */
        }

    }
    /* Check if GME frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP) != FALSE )
    {
        /* GME frame is enabled */
        bFrmEna = TRUE;

        /* Get CAN error status from GME frame */
        bNoCANErr = DSM_GetDscPermission(FId_ComGMEDefTmp);

        /* Get TII intervention release flag */
        bTIIIntv = (bool)((Com_stGbxIntv == COM_STGBXINTV_TII) && bNoCANErr);
    }
    /* check if GBX01 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP) )
    {
        /* frame enable is enabled */
        bFrmEna = TRUE;

        /* get CAN error status */
        bNoCANErr = DSM_GetDscPermission(FId_ComGBX01DefTmp);

        /* get TII intervention release flag */
        bTIIIntv = (bool)( (Com_stGbxIntv == COM_STGBXINTV_TII)  &&  bNoCANErr );


        /* Com_stGbx.0 can be activated or deactivated through the switch */
        if (Com_swtTIIRlsCond_C == FALSE)
        {
            /* For updation of TII intervention also consider "Gear Shift Active information " */
            bTIIIntv =  bTIIIntv && SrvB_GetBit(Com_stGbx, COM_STGBX01_GEARSHFTACTV_BP);
        }
        else
        {
            /* Do Nothing */
        }
    }
    else
    {
        /* frames disabled */
        bFrmEna = FALSE;

        /* CAN error status */
        bNoCANErr = FALSE;

        /* do not release TII intervention */
        bTIIIntv = FALSE;
    }


    /* check if CAN frame is enabled */
    if (bFrmEna != FALSE)
    {
        /* check for CAN frame error */
        if (bNoCANErr != FALSE)
        {
            /* get neutral value received status  */
            bTIINeutr = (bool)(Com_trqGbxIntv == FRM_NEUTVAL_S16);

            /* check if error pattern has been received */
            stErrPat = (bool)(Com_trqGbxIntv == FRM_ERRVAL_S16);

            /* if neutral value is received or no intervention active */
            if ( bTIINeutr || (!bTIIIntv) || stErrPat)
            {
                /* set default value */
                trqTIIDes = TRQ_MIN;
            }
            /* TII intervention active */
            else
            {
                /* calculate TII intervention clutch torque */
                trqTIIDes = ComCIL_TransCANTRQ2TRQ( Com_trqGbxIntv,
                                                    (uint8)COMCIL_INR2CLTH,
                                                    (uint16)Com_trqMaxNorm_C,
                                                    #if (TRQ_WOTRAINTV_SY == 0)
                                                        CoETS_trqUnFltLtd,
                                                    #else
                                                        TRQ_ZERO,
                                                    #endif
                                                    TRQLOSS,
                                                    TRQ_ZERO,
                                                    TRANS_R_ONE,
                                                    TRANS_R_ONE );

            }
        }
        /* CAN frame error */
        else
        {
            /* update with default values */
            bTIIIntv = FALSE;
            bTIINeutr = FALSE;
            trqTIIDes = TRQ_MIN;
        }

        /* update TII interface messages */
        Gbx_bTIIIntv = bTIIIntv;
        Gbx_bTIINeutr = bTIINeutr;
        Gbx_trqTIIDes = trqTIIDes;

        /* check if error pattern has been received for Com_trqGbxIntv or Com_stGbxIntv */
        stErrPat = (bool)( (Com_trqGbxIntv == FRM_ERRVAL_S16) ||
                           (Com_stGbxIntv == FRM_ERRVAL_U8) );

        /* report signal quality depending on CAN error status and error pattern received */
        (void)ComCIL_SetSignalQual2( (uint8)COMCIL_SWTDEF_DEFAULT,
                                     bNoCANErr,
                                     bNoCANErr,
                                     &DSQ_GbxTIIIntv,
                                     stErrPat,
                                     NULL );
    }
    else
    {
        /* report the signal status to DSM */
        DSM_RepSignalQuality(DSQ_GbxTIIIntv, DSM_QUAL_DEFAULT);

        /* If TSC intervention is disabled, all TII interfaces Gbx_bTIIIntv, Gbx_bTIINeutr, */
        /* Gbx_trqTIIDes, Gbx_trqTIILead and Gbx_tiTIILead contain the initalisation values */
    }
}
/*
***************************************************************************************************
* Function Name        : GbxECU_TIILead_inl
* Function description : TII Lead intervention
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          Bit mask of enabled RX frames
*                        Com_dTrqId              Torque Ident
*                        Com_trqLead             TSC / TII intervention lead torque
*                        Com_tiLead              TSC / TII intervention lead time
*                        Com_stGbx.1             Desired Engine Moment Released Information
* Output messages      : Name                    Description
*                        Gbx_trqTIILead          TII intervention lead torque
*                        Gbx_tiTIILead           TII intervention lead time
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/
static inline void GbxECU_TIILead_inl(void)
{
    sint16 trqTIILead;
    sint16 tiTIILead;
    bool bTIILeadNeutr;     /* neutral value received status */
    bool stErrPat;          /* Error Pattern received status */

    /* check if TSC3 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC3_BP) )
    {
        /* Check if no CAN error is present AND NO error values present for the messages )  */
        if(DSM_GetDscPermission(FId_ComTSC3DefTmp) != FALSE)
        {
            /* Update TII Lead Intervention Status  messages */
            Gbx_bTIILeadIntv = (bool)((Com_dTrqId == COM_DTRQID_TIILEAD) ||
                                      (Com_stGbxIntv == COM_STGBXINTV_TII)) ;
            /* Get neutral value received status  */
            bTIILeadNeutr = (bool)(Com_trqLead == FRM_NEUTVAL_S16);

            /*Get Error Value received status */
            stErrPat = (bool )(Com_dTrqId == FRM_ERRVAL_U8);
            /* Check if Lead intervention is not active or Neutral value received  or error value
               received */
            if ((!Gbx_bTIILeadIntv ) || bTIILeadNeutr || stErrPat )
            {
                /*update with Replacement value */
                trqTIILead = TRQ_MIN ;
                tiTIILead =  TIME_MS_ZERO;
            }
            else
            {
                /*Update with Com messages */
                tiTIILead =  Com_tiLead;
                /* convert to cluth torque */
                trqTIILead = ComCIL_TransCANTRQ2TRQ( Com_trqLead,
                                                    (uint8)COMCIL_INR2CLTH,
                                                    TRQ_ZERO,
                                                    #if (TRQ_WOTRAINTV_SY == 0)
                                                        CoETS_trqUnFltLtd,
                                                    #else
                                                        TRQ_ZERO,
                                                    #endif
                                                    TRQLOSS,
                                                    TRQ_ZERO,
                                                    TRANS_R_ONE,
                                                    TRANS_R_ONE );
            }
        }
        else
        {
            /* Update with Replacement value */
            bTIILeadNeutr    = FALSE;
            trqTIILead       = TRQ_MIN ;
            tiTIILead        = TIME_MS_ZERO;
            Gbx_bTIILeadIntv = FALSE;
        }
        /*Update ASW messages */
        Gbx_bTIILeadNeutr = bTIILeadNeutr;
        Gbx_trqTIILead    = trqTIILead ;
        Gbx_tiTIILead     = tiTIILead;

        /* report signal quality depending on CAN error status and error pattern received */
        (void)ComCIL_SetSignalQual((uint8) COMCIL_SWTDEF_DEFAULT,
                                   &FId_ComTSC3DefTmp,
                                   &FId_ComTSC3DefTmp,
                                   &DSQ_GbxTIILead,
                                   (bool)((Com_dTrqId == FRM_ERRVAL_U8) ||
                                          (Com_stGbxIntv == FRM_ERRVAL_U8)),
                                   NULL);
    }
    else
    {
        /* Report the signal status to DSM */
        DSM_RepSignalQuality(DSQ_GbxTIILead, DSM_QUAL_DEFAULT);

        /* If none of the frame is enabled , all interface Gbx_bTIILeadIntv , Gbx_bTIILeadNeutr ,
        Gbx_trqTIILead , Gbx_tiTIILead  contain the initalisation values */
    }
}



/*
***************************************************************************************************
* Function Name        : GbxECU_TrqAdv_inl
* Function description : Torque intervention in advance
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          Bit mask of enabled RX frames
*                        Com_stGbxTrqAdv.0       Torque release info in advance
*                        Com_trqGbxAdv           Inner torque  over CAN
*
* Output messages      : Name                    Description
*                        Gbx_trqAdv              Inner torque value
*                        Gbx_bTrqAdv             Status of torque release info
*                        Gbx_bTrqAdvNeutr        Neutral value
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
*/
static inline void GbxECU_TrqAdv_inl(void)
{
    bool   bTrqAdv;           /* Intervention status */
    bool   bTrqAdvNeutr;      /* Neutral value received status */
    bool   bErrPat;           /* Error Pattern Received status */
    sint16 trqAdv;            /* Advanced torque */

    /* check if GBX01 frame is enabled  */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GBX01_BP) )
    {
        /* check for CAN errors */
        if (DSM_GetDscPermission(FId_ComGBX01DefTmp) != FALSE)
        {
            /* Get torque intervention status  */
            bTrqAdv = SrvB_GetBit(Com_stGbxTrqAdv, COM_STGBX_TRQADV_BP);
            /* Get neutral value received status  */
            bTrqAdvNeutr = (bool)(Com_trqGbxAdv == FRM_NEUTVAL_S16);
            /* Get the error pattern status */
            bErrPat  =   (bool)(Com_trqGbxAdv == FRM_ERRVAL_S16);
            /* if neutral value is received or no intervention active */
            if (bTrqAdvNeutr  || (!bTrqAdv) || bErrPat)
            {
                trqAdv = TRQ_ZERO;
            }
            else
            {
                /* convert from internal torque to cluth torque */
                trqAdv = ComCIL_TransCANTRQ2TRQ( Com_trqGbxAdv,
                                                 (uint8)COMCIL_INR2CLTH,
                                                 TRQ_ZERO,
                                                 #if (TRQ_WOTRAINTV_SY == 0)
                                                     CoETS_trqUnFltLtd,
                                                 #else
                                                     TRQ_ZERO,
                                                 #endif
                                                 TRQLOSS,
                                                 TRQ_ZERO,
                                                 TRANS_R_ONE,
                                                 TRANS_R_ONE );
            }
        }
        /* when CAN error is present */
        else
        {
            /* Update with Replacement value */
            bTrqAdv      = FALSE;
            bTrqAdvNeutr = FALSE;
            trqAdv       = TRQ_ZERO;
        }
        /*Update ASW-interface messages */
        Gbx_bTrqAdv      = bTrqAdv;
        Gbx_bTrqAdvNeutr = bTrqAdvNeutr;
        Gbx_trqAdv       = trqAdv;

        /* report signal quality depending on CAN error status and error pattern received */
        (void) ComCIL_RepSignalQuality(COM_RXFRM_GBX01_BP,
                                       BusDiag_bTDiagStrt,
                                       &FId_ComGBX01DefTmp,
                                       &FId_ComGBX01DefTmp,
                                       &DSQ_GbxTrqAdv,
                                       (bool)(Com_trqGbxAdv == FRM_ERRVAL_S16),
                                       NULL);
    }
    else
    {
        /* If GBX01 frame is not enabled , all interface Gbx_bTrqAdv, Gbx_bTrqAdvNeutr, Gbx_trqAdv
        retain the initalisation values */
    }
}
/*
***************************************************************************************************
* Function Name        : GbxECU_ASTIntv_inl
* Function description : AST intervention.
*
* Input messages       : Name                    Description
*                        Com_stFrmRxEna          bit mask of enabled RX frames
*                        Com_stAST               AST demand
*                        Com_stGbx.0             Gear shifting active status
*                        Com_nASTDes             Synchronized desired engine speed
*                        Com_dtrqTSCLim          Gradient limitation
*                        Com_nASTDesRaw          Synchronized raw desired engine speed
*                        Com_nASTDesRawInv       Inverted synchronized raw desired engine speed
*                        Com_tiASTDes            Synchronization time
*
* Output messages      : Name                    Description
*                        Gbx_dtrqTSCLim          Gradient limitation
*                        Gbx_nASTDes             Synchronized desire engine speed
*                        Gbx_bASTIntv            Status of AST intervention
*                        Gbx_bASTNeutr           Neutral value status for AST intervention
*                        Gbx_tiASTDes            Synchronization time
*
* Return value         : Name                    Description
*                        void                    -
***************************************************************************************************
 */
static inline void GbxECU_ASTIntv_inl(void)
{
    sint16 nASTDes;       /* Synchronized desire engine speed */
    sint16 nASTDesRaw ;   /* Read buffer for Synchronized desire engine speed*/
    sint16 tiASTDes;      /* Synchronization time */
    uint8  stSigQual;     /* Signal quality for gradient limitation torque */
    bool   bASTIntv;      /* status of AST intervention */
    bool   bASTNeutr;     /* Neutral value status for AST intervention */
    bool   bASTNpl;       /* AST NPL status  */
    bool   bASTEna;       /* Enable conditions for AST intervention(TSC1 & TSC2 OR GBX01 & GBX02)*/
    bool   bGearShftAct;  /* gear shifting active status */
    bool   bBitCplVld;    /* Bit complement of synchronized desire engine speed valid */
    bool   bFrmEna;       /* Frame enable status for TSC2 or GBX02 frames */
    bool   bNoCANTmpErr;  /* Temparory CAN error status for TSC2 or GBX02 frames */
    bool   bNoCANDefErr;  /* Final CAN error status for TSC2 or GBX02 frames */


/**************************************************************************************************/
/*                              AST intervention                                                  */
/**************************************************************************************************/

    /* init AST NPL measurement point with 0 */
    Gbx_stASTNpl_mp = 0;

    /* check if TSC1 and TSC2 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC1_BP) &&
         ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC2_BP) )
    {
        /* AST interventions enabled */
        bASTEna = TRUE;
        /* get gear shifting active status (always ture since not considered for AST via TSC2) */
        bGearShftAct = TRUE;

        /* check whether 8bit or 9bit desired engine speed is received via CAN */
        if (Com_swtASTDesExtn_C == 0)
        {
            /* 8 Bit desired engine speed is received via CAN. Check if bit complement is valid */
            bBitCplVld = (Com_nASTDesRaw & 0xFF) == (~Com_nASTDesRawInv & 0xFF);

            /* convert the synchronized desired engine from CAN to physical value */
            nASTDes = Frm_PhyConvCAN2INT(Com_nASTDesRaw,
                                         25,                /* slope */
                                         0,                 /* offset */
                                         1,                 /* slope resolution */
                                         EPM_N_RES_REV);    /* internal resolution */


            /* Check for the neutral value or error value received */
            switch (Com_nASTDesRaw)
            {
                case 0x00:
                {
                    /* neutral value received */
                    nASTDes = MINSINT16;
                }
                break;

                case 0xFF:
                {
                    /* if error value should be considered */
                    if (Com_swtASTDesErrEna_C != 0)
                    {
                        /* error value received */
                        nASTDes = MAXSINT16;
                    }
                }
                break;

                default:
                {
                }
                break;
            }
        }
        else
        {
            /* 9 Bit desired engine speed is received via CAN. Check if bit complement is valid
            considering the 9th bits of the raw value and that of the inverted raw value */
            bBitCplVld = ((Com_nASTDesRaw & 0xFF) == (~Com_nASTDesRawInv & 0xFF)) &&
                         ( SrvB_GetBit(Com_stASTDesExtn, 1) != SrvB_GetBit(Com_stASTDesExtn, 0));

            /* Read Com_nASTDesRaw into a temporary buffer */
            nASTDesRaw  = Com_nASTDesRaw;

            /* Extend the previous value by a 9th MSbit */
            SrvB_PutBit(nASTDesRaw ,
                        8,
                        SrvB_GetBit(Com_stASTDesExtn, 1));

            /* Check for the neutral Value */
            if (nASTDesRaw == 0x000 )
            {
                /* neutral value received */
                nASTDes = MINSINT16;
            }
            else
            {
                /* convert the synchronized desired engine from CAN to physical value */
                nASTDes = Frm_PhyConvCAN2INT(nASTDesRaw,
                                             25,                /* slope */
                                             0,                 /* offset */
                                             1,                 /* slope resolution */
                                             EPM_N_RES_REV);    /* internal resolution */
            }
        }
    }
    /* check if GBX01 and GBX02 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GBX01_BP) &&
              ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GBX02_BP) )
    {
        /* AST interventions enabled */
        bASTEna = TRUE;
        /* No bit complement for AST intervention via GBX02, set to valid */
        bBitCplVld = TRUE;

       /*Com_stGbx.0 can be selected through the switch(check with the new
         calibration switch (Com_swtASTRlsCond_C) can be removed in future)  */
        if (Com_swtASTRlsCond_C == FALSE)
        {
            /* get gear shifting active status */
            bGearShftAct = SrvB_GetBit(Com_stGbx, COM_STGBX01_GEARSHFTACTV_BP);
        }
        else
        {
            bGearShftAct = TRUE;
        }

        /* Read Com_nASTDes into a temporary buffer */
        nASTDes = Com_nASTDes;
    }
    else
    {
        /* AST interventions disabled */
        bASTEna = FALSE;
        /* Bit complement status */
        bBitCplVld = TRUE;
        /* gear shifting activ status */
        bGearShftAct = FALSE;
        nASTDes = EPM_N_ZERO;
    }

    /* check if AST interventions are enabled */
    if ( bASTEna != FALSE )
    {
        bASTIntv = FALSE;   /* Initialize to zero */
        bASTNeutr = FALSE;  /* Initialize to zero */

        /* Check if there is a preliminary error(TO,DLC,CNT,CS)of TSC1, TSC2, GBX01, GBX02 frame */
        if (DSM_GetDscPermission(FId_ComASTDefTmp) != FALSE)
        {
            /* get AST intervention status */
            bASTIntv = (bool)((Com_stAST && bGearShftAct) || Gbx_bSlipStrtSpdIntv);

             /* Check for the neutral value or error value received */
            switch (nASTDes)
            {
                /* In case of neutral value received */
                case FRM_NEUTVAL_S16:
                {
                    /* Write neutral values on messages */
                    bASTNeutr = TRUE;
                    nASTDes = EPM_N_ZERO;
                    break;
                }
                /* In case of error value received */
                case FRM_ERRVAL_S16:
                {
                    /* update measurement point */
                    SrvB_SetBit(Gbx_stASTNpl_mp, GBX_STASTNPL_NASTERR_BP);
                    /* set synchronized desired engine speed to replacement value */
                    nASTDes = EPM_N_ZERO;
                    break;
                }

                default:
                {
                    /* if AST intervention is active and bit complement is not valid */
                    if ((bASTIntv != FALSE) && (bBitCplVld == FALSE))
                    {
                        /* update measurement point */
                        SrvB_SetBit(Gbx_stASTNpl_mp, GBX_STASTNPL_BITCPLERR_BP);
                        /* set synchronized desired engine speed to replacement value */
                        nASTDes = EPM_N_ZERO;
                    }
                }
            }

            /* Check for error value of Com_tiASTDes */
            if ( Com_tiASTDes == FRM_ERRVAL_S16 )
            {
                /* Write error values on messages */
                tiASTDes = MAXSINT16;
                /* update measurement point */
                SrvB_SetBit(Gbx_stASTNpl_mp, GBX_STASTNPL_TIASTERR_BP);
            }
            else
            {
                /* Write synchronization time to tiASTDes */
                tiASTDes = Com_tiASTDes;
            }
        }
        else
        {
            /* Write error values on messages */
            bASTIntv   = FALSE;
            bASTNeutr  = FALSE;
            nASTDes    = EPM_N_ZERO;
            tiASTDes   = MAXSINT16;

            /* update measurement point */
            SrvB_SetBit(Gbx_stASTNpl_mp, GBX_STASTNPL_CANERR_BP);
        }

        /* Update the gearbox message */
        Gbx_bASTIntv   = bASTIntv;
        Gbx_bASTNeutr  = bASTNeutr;
        Gbx_nASTDes    = nASTDes;
        Gbx_tiASTDes   = tiASTDes;


        /* get AST non plausible status */
        /* NOTE: bit complement check is only done if intervention is active */
        bASTNpl = (nASTDes  == FRM_ERRVAL_S16) ||
                  (Com_tiASTDes == FRM_ERRVAL_S16) ||
                  ((bASTIntv != FALSE) && (bBitCplVld == FALSE));

        /* Examine if there is a CAN error (TO, DLC, CNT) for TSC1, TSC2, GBX01, GBX02 frame */
        (void)ComCIL_SetSignalQual(COMCIL_SWTDEF_DEFAULT,
                                   &FId_ComASTDefTmp,
                                   &FId_ComASTDefTmp,
                                   &DSQ_GbxASTIntv,
                                   bASTNpl,
                                   NULL );
    }
    else
    {
        /* report the signal status to DSM */
        DSM_RepSignalQuality(DSQ_GbxASTIntv, DSM_QUAL_DEFAULT);

        /* if AST intervention is disabled, all AST interfaces contain the initalisation values */
    }

/**************************************************************************************************/
/*                              Gradient Limitation torque (Gbx_dtrqTSCLim)                       */
/**************************************************************************************************/

    /* Check if TSC2 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_TSC2_BP) )
    {
        bFrmEna = TRUE;
        /* get temparory CAN error status */
        bNoCANTmpErr = DSM_GetDscPermission(FId_ComTSC2DefTmp);
        /* get final CAN error status */
        bNoCANDefErr = DSM_GetDscPermission(FId_ComTSC2Def);
    }
    /* Check if GBX02 frame is enabled */
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GBX02_BP))
    {
        bFrmEna = TRUE;
        /* get temparory CAN error status */
        bNoCANTmpErr = DSM_GetDscPermission(FId_ComGBX02DefTmp);
        /* get final CAN error status */
        bNoCANDefErr = DSM_GetDscPermission(FId_ComGBX02Def);
    }
    else
    {
        bFrmEna = FALSE;
        /* Temporary CAN error status */
        bNoCANTmpErr = FALSE;
        /* Final CAN error status */
        bNoCANDefErr = FALSE;
    }

    /* Check if the frames are enabled TSC2 or GBX02 */
    if (bFrmEna != FALSE)
    {
        stSigQual = ComCIL_SetSignalQual2(COMCIL_SWTDEF_PREMFROZEN,
                                         bNoCANTmpErr,
                                         bNoCANDefErr,
                                         &DSQ_GbxDTrqTSC,
                                         FALSE,
                                         NULL );

        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case DSM_SIGNAL_OK:
            {
                if (Com_dtrqTSCLim == FRM_NEUTVAL_S16)
                {
                    /* Replacement value if Neutral value is recieved for Gbx_dtrqTSCLim */
                    Gbx_dtrqTSCLim = GRADTRQ_ZERO;
                }
                else
                {
                    /* Writing gradient limitation to Gbx_dtrqTSCLim */
                    Gbx_dtrqTSCLim = Com_dtrqTSCLim;
                }

                break;
            }

            /* signal quality is preliminary frozen - freeze values */
            case DSM_QUAL_PREMFROZEN:
            {
                /* do nothing freeze values */
                break;
            }

            /* signal quality is defect - set defect values */
            case DSM_QUAL_DEFAULT:
            default:
            {
                /* Replacement value for Gbx_dtrqTSCLim in case of frame errors */
                Gbx_dtrqTSCLim = GRADTRQ_ZERO;
                break;
            }
        }
    }
    else
    {
        /* report the signal status to DSM */
        DSM_RepSignalQuality(DSQ_GbxDTrqTSC, DSM_QUAL_DEFAULT);
    }
}
