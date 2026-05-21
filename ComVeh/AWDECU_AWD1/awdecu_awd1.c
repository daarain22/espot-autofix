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
#include "awdecu_awd1_inf.h"
#include "awdecu_awd1_priv.h"


__PRAGMA_USE__comcil__10ms__RAM__x8__START
static bool Dfftl_stLowRngSigQualDef;   /* Flag indicating a final defect for DSQ_DfftlLowRng */
__PRAGMA_USE__comcil__10ms__RAM__x8__END

/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_Proc_Ini
 * Function description : Init process. Initializes send messages.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Dfftl_bVelLimReq      Vehicle velocity limitation request
 *                        Dfftl_bLowRng         Status reduction gearbox
 *                        Dfftl_bLimIntv        Differential torque limitation request
 *                        Dfftl_trqLimDes       Differential limit-tourque
 *                        Dfftl_vLim            Maximum velocity
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void AWDECU_AWD1_Proc_Ini(void)
{
    /* Dfftl_bVelLimReq = 0;
       Dfftl_bLowRng = 0;
       Dfftl_bLimIntv = 0; */
    initValueRAM(TRQPRPHIGH_MAX, &Dfftl_trqLimDes);             /* Differential limit-tourque */
    initValueRAM(VEL_MAX, &Dfftl_vLim);                         /* Maximum velocity */
    initValueRAM(FALSE, &Dfftl_stLowRngSigQualDef);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_DfftlVLim);
    ComCIL_InitSignalQuality(DSQ_DfftlLowRng);

    /* Initialise the signal qualities to default state */
    DSM_RepSignalQuality(DSQ_DfftlLimIntv, DSM_QUAL_DEFAULT);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_Proc
 * Function description : AWD ComCIL process
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AWDECU_AWD1_Proc(void)
{
    

    AWDECU_AWD1_LowRng_inl();
    /* check if AWD1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD1_BP))
    {
        AWDECU_AWD1_VelLim(FId_ComAWD1DefTmp, FId_ComAWD1Def, COM_RXFRM_AWD1_BP);
        AWDECU_AWD1_stLimIntv(FId_ComAWD1DefTmp, FId_ComAWD1Def2, COM_RXFRM_AWD1_BP);
    }
    else
    {
       /*do nothing*/
    }

        /* check if AWD02 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD02_BP))
    {
        AWDECU_AWD1_VelLim(FId_ComAWD02DefTmp, FId_ComAWD02Def, COM_RXFRM_AWD02_BP);
        AWDECU_AWD1_stLimIntv(FId_ComAWD02DefTmp, FId_ComAWD02Def2, COM_RXFRM_AWD02_BP);
    }
    else
    {
        /* do nothing*/
    }
    /* if both AWD1 and AWD02 frames are disabled then set the tested flag for DFC_DfftlTrqLimDesSig*/
    if ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD1_BP)==FALSE)&&
        (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD02_BP)==FALSE))
    {
        /* Retain the initial value of DSQs */

        /*Set the tested flag for DFC_DfftlTrqLimDesSig */
        ComCIL_SetTstFlag(&DFC_DfftlTrqLimDesSig);
    }
    else
    {
        /*do nothing*/
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_TrqLim_Proc
 * Function description : Process for calculation limitation torque (a new process is needed,
 *                        because of the correct transmission ratio has to be calculated first)
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AWDECU_AWD1_TrqLim_Proc(void)
{
    bool bDfftlLimIntv;
    /* check if AWD1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD1_BP))
    {
        bDfftlLimIntv = (bool)((DSM_GetDscPermission(FId_DfftlLimIntv)) && Dfftl_bLimIntv);
        AWDECU_AWD1_trqLimIntv(bDfftlLimIntv ,COM_RXFRM_AWD1_BP);
    }
    else
    {
        /* Set the Dfftl_trqLimDes to init value */
    }

    /* check if AWD02 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD02_BP))
    {
        bDfftlLimIntv = (bool)((DSM_GetDscPermission(FId_DfftlLimIntv)) && (Dfftl_stLimIntv > 0));
        AWDECU_AWD1_trqLimIntv(bDfftlLimIntv ,COM_RXFRM_AWD02_BP );
    }
    else
    {
        /* Set the Dfftl_trqLimDes to init value */
    }

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_VelLim
 * Function description : Report state and value of vehicle velocity limitation
 *
 *
 * Input messages       : Name                 Description
 *                        Com_stLimAWD.0       Status of vehicle velocity limitation
 *                        Com_vLimAWD          Maximum velocity
 *
 * Output messages      : Name                 Description
 *                        Dfftl_bVelLimReq     Velocity limitation request
 *                        Dfftl_vLim           Maximum velocity
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AWDECU_AWD1_VelLim(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 dFrmId)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(dFrmId,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DfftlVLim,
                                        (bool)(Com_vLimAWD == FRM_ERRVAL_S16),
                                        NULL );

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status of vehicle velocity limitation */
            Dfftl_bVelLimReq = SrvB_GetBit(Com_stLimAWD, COM_STAWD_VLIM_BP);

            /* Check if AWD1 frame is Enabled */
            if (dFrmId == COM_RXFRM_AWD1_BP)
            {
                /* Maximum velocity */
                Dfftl_vLim = Com_vLimAWD;
            }
            else
            {
                /* Do Nothing */
            }
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Status of vehicle velocity limitation */
            Dfftl_bVelLimReq = 0;
            /* Maximum velocity */
            Dfftl_vLim = VEL_MAX;
            break;
        }

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_LowRng
 * Function description : Set coolant fan control information for ASW.
 *
 * Input messages       : Name                       Description
 *                        Com_stPNG                  Status of reduction gearbox
 *
 * Output messages      : Name                       Description
 *                        Dfftl_bLowRng              Status of reduction gearbox
 *
 * Return value         : Name                       Description
 *                        void                       -
 ***************************************************************************************************
 */

static inline void AWDECU_AWD1_LowRng_inl(void)
{
   
    uint8 stSigQual;
    bool bAWDDefLckCANErr;
    bool bFrmEna;          /* frame activation status */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    bool bAWD02Ena;         /* AWD02 CAN frame activation status */
    bool bCHRSM01Ena;       /* CHRSM01 CAN frame activation status */
    bool bESP07FREna;       /* ESP07 CAN frame activation status */
    bool  bNoTmpCANErr;    /* Temporary CAN error status (FALSE: CAN error, TRUE: no CAN error) */
    bool  bNoFinalCANErr;  /* Final CAN error status (FALSE: CAN error, TRUE: no CAN error) */
    bool stRxOnce_b;         /* status indicating that atleast one of AWD02 or CHRSM01 or ESP07_FR is enabled */
    bool bLowRng;            /* holds temporary inforamtion when AWD02 frame is enabled */   
    
    /* Initialize all the local variables */
    bAWD02Ena = FALSE;
    bCHRSM01Ena = FALSE;
    bESP07FREna = FALSE;
    bLowRng = FALSE;    
    /* This assingment is required to set the initial conditions for AWD02,CHRSM01,ESP07 frames */
    bNoTmpCANErr   = TRUE;
    bNoFinalCANErr = TRUE;        
    
    #endif
    
    bFrmEna = FALSE;
    bAWDDefLckCANErr = TRUE;

    if(!Dfftl_stLowRngSigQualDef)
    {
        #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
        /* check if AWD1 frame is enabled */
        if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD1_BP))
        {
            bAWDDefLckCANErr = DSM_GetDscPermission(FId_ComAWD1DefLck);
            /* Indicates if there are TimeOut errors for AWD1/AWD02 after the initialization */
        
            /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AWD1 frame */
            stSigQual = ComCIL_RepSignalQuality((uint8)COM_RXFRM_AWD1_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComAWD1DefTmp,
                                            &FId_ComAWD1Def,
                                            &DSQ_DfftlLowRng,
                                            (bool)(Com_stPNG == FRM_ERRVAL_U8),
                                            NULL);
            /* indicates whether AWD1 frame is enabled */
            bFrmEna = TRUE;
        }
        else
        {
            /* do nothing */ 
        }
        #endif 
        /* #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0) */
    
        #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
        /* check if AWD02 frame is enabled */
        if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD02_BP))
        {
            /* Indicates if there are TimeOut errors for AWD1/AWD02 after the initialization */
            bAWDDefLckCANErr = DSM_GetDscPermission(FId_ComAWD02DefLck);
            /* AWD02 frame enable status is enabled*/
            bAWD02Ena = TRUE;
            /* get Temporary CAN error status */
            bNoTmpCANErr = DSM_GetDscPermission(FId_ComAWD02DefTmp);
            /* get Final CAN error status */
            bNoFinalCANErr = DSM_GetDscPermission(FId_ComAWD02Def);
            /* update temporarily the information when AWD02 frame is enabled */
            bLowRng = ((Com_stPNG == COM_STPNG_LOW_UNLOCK) || (Com_stPNG == COM_STPNG_LOW_LOCK));
        }
        else
        {
            /* do nothing */
            /* TimeOut errors for AWD1/AWD02 is set to TRUE at the top of this function */
            /* AWD02 frame enable status is disabled by default at the top of this function*/
            /* Temporary and Final CAN error status is set to TRUE by deafult at the top of this function*/
        }

        /* check if CHRSM01 frame and application switch for Dfftl_bLowRng-enhancement are enabled */
        /* Com_swtOffrdMode_C Calibration Switch selects CHRSM01 or ESP07_FR*/
        if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_CHRSM01_BP) && (Com_swtOffrdLowRngEna_C > 0)
                             && !(Com_swtOffrdMode_C != 0))
        {
            /* CHRSM01 frame enable status is enabled*/
            bCHRSM01Ena = TRUE;
            /* get Temporary CAN error status of CHRSM01 and AWD02 */
            bNoTmpCANErr = DSM_GetDscPermission(FId_ComCHRSM01DefTmp) && bNoTmpCANErr;
            /* get Final CAN error status of CHRSM01 and AWD02 */
            bNoFinalCANErr = DSM_GetDscPermission(FId_ComCHRSM01Def) && bNoFinalCANErr;                        
            /* update temporarily the information of AWD02 and CHRSM01 */
            bLowRng = (((Com_numDrvPrgSwt == 4) || (Com_numDrvPrgSwt == 6) || (Com_numDrvPrgSwt == 7))
                       || (bLowRng));
        }
        else
        {
            /* do nothing */
            /* CHRSM01 frame enable status is disabled by default at the top of this function*/
            /* Temporary and Final CAN error status is set to TRUE by deafult at the top of this function*/
        }
     
        /* check if ESP07_FR frame and application switch for Dfftl_bLowRng-enhancement are enabled */
        /* Com_swtOffrdMode_C Calibration Switch selects CHRSM01 or ESP07_FR*/
        if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP07FR_BP) && (Com_swtOffrdMode_C != 0))
        {
            /* ESP07_FR frame enable status is enabled*/
            bESP07FREna = TRUE;
            /* get Temporary CAN error status of ESP07_FR and AWD02 */
            bNoTmpCANErr = DSM_GetDscPermission(FId_ComESP07FRDefTmp) && bNoTmpCANErr;
            /* get Final CAN error status of ESP07_FR and AWD02 */
            bNoFinalCANErr = DSM_GetDscPermission(FId_ComESP07FRDef) && bNoFinalCANErr;
            /* update temporarily the information of AWD02 and ESP07_FR */
            bLowRng = (Com_stESPOffrdMode != FALSE) || bLowRng;
        }
        else
        {
            /* do nothing */
            /* ESP07_FR frame enable status is disabled by default at the top of this function*/
            /* Temporary and Final CAN error status is set to TRUE by deafult at the top of this function*/
        }

        /* generic status of frame enable */
        bFrmEna = ((bAWD02Ena != FALSE) || (bCHRSM01Ena != FALSE) ||  (bESP07FREna != FALSE));
        /* check if any of the frames AWD02 or CHRSM01 or ESP07 is enabled at least once */
        stRxOnce_b = ComCIL_GetFrmRxOnce((uint8)COM_RXFRM_AWD02_BP) && bAWD02Ena;
        stRxOnce_b = (ComCIL_GetFrmRxOnce((uint8)COM_RXFRM_CHRSM01_BP) && bCHRSM01Ena) || stRxOnce_b;
        stRxOnce_b = (ComCIL_GetFrmRxOnce((uint8)COM_RXFRM_ESP07FR_BP) && bESP07FREna) || stRxOnce_b;
        
        /* frame never received AND TDiagStart active */
        if ( (stRxOnce_b == FALSE) && (BusDiag_bTDiagStrt != FALSE) )
        {
            stSigQual = COMCIL_QUAL_INIT;
            DSM_RepSignalQuality(DSQ_DfftlLowRng, stSigQual);
        }
        /* one of the frames AWD02 or CHRSM01 or ESP07 is/was atleast received once */
        else
        {
            /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AWD02
           or CHRSM01 or ESP07_FR frame */
            stSigQual = ComCIL_SetSignalQual2((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                              bNoTmpCANErr,
                                              bNoFinalCANErr,
                                              &DSQ_DfftlLowRng,
                                              (bool)(Com_stPNG == FRM_ERRVAL_U8),
                                               NULL);
            
            
        }
        #endif 
        /* end of #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */
     
        /* Set messages for ASW depending on signal quality */
        /* Check for at least one frame is enabled before using the Signal Quality and updating 
           the Application Software message */
        if (bFrmEna != FALSE)
        {
            switch(stSigQual)
            {
                /* signal quality is OK - update with COM messages */
                case COMCIL_QUAL_OK:
                {
                    /* AWD1 frame is selected via compiler switch */
                    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
                    Dfftl_bLowRng = ((Com_stPNG == COM_STPNG_LOW_UNLOCK) || (Com_stPNG == COM_STPNG_LOW_LOCK));
                    #endif

                    /* AWD02 or CHRSM01 or ESP07_FR is selected via compiler switch */
                    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
                    /* Update the temporarily calculated variable to final in case of no errors */
                    Dfftl_bLowRng = bLowRng; 
                    #endif
                    /* end of #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */
                    break;           
                }

                /* signal quality is preliminary frozen - freeze values */
                case COMCIL_QUAL_PREMFROZEN:
                {
                    break;
                }

                /* signal quality is defect or init - set Default values */
                case COMCIL_QUAL_INIT:
                case COMCIL_QUAL_DEFAULT:
                default:
                {
                    /* check if there are TimeOut errors for AWD1/AWD02 after the initialization */
                    if ( bAWDDefLckCANErr == FALSE )
                    {
                        /* Inhibit the elaboration of this process until the next T15 cycle */
                        Dfftl_stLowRngSigQualDef = TRUE;
                        /* Dfftl_bLowRng frozen */
                    }
                    else
                    {
                        /* Continue process elaboration */
                    }
                    break;
                }
            }
            /* end of switch statement */
        }
        /* end of if frame enable */
        else
        {
            /* do nothing */
        }
    } 
    /* end of  if(!Dfftl_stLowRngSigQualDef) */
    else
    {
        /* signal quality frozen - functionality Blocked */
    } 

    
}


/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_stLimIntv
 * Function description : Set tourque limitation request
 *
 * Input messages       : Name                       Description
 *                        Com_stLimAWD               Differential torque limitation request
 *                        Com_rtrqLimAWD             Differential limitation torque
 *
 * Output messages      : Name                       DescriptCOMCIL_SWTDEF_DEFAULTion
 *                        Dfftl_bLimIntv             Differential torque limitation request
 *
 * Return value         : Name                       Description
 *                        void                       -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AWDECU_AWD1_stLimIntv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 dFrmId)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AWD1/AWD02 frame */
    stSigQual = ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                     &FIdDefTmp,
                                     &FIdDef,
                                     &DSQ_DfftlLimIntv,
                                     (dFrmId == COM_RXFRM_AWD1_BP) ? (Com_rtrqLimAWD == FRM_ERRVAL_U8)
                                     : (Com_trqLimAWD == FRM_ERRVAL_S16),
                                     &DFC_DfftlTrqLimDesSig);

    /* Set messages for ASW depending on signal quality */
    switch (stSigQual)
    {
        /* In case of OK */
        case DSM_QUAL_ALL_OK:
        {
            if (dFrmId == COM_RXFRM_AWD1_BP)
            {
                /* Set Differential torque limitation request */
                Dfftl_bLimIntv = SrvB_GetBit(Com_stLimAWD, COM_STAWD_TRQLIM_BP);
            }
            else if (dFrmId == COM_RXFRM_AWD02_BP)
            {
                /* Set Differential torque limitation request */
                Dfftl_stLimIntv = Com_stTrqLimAWD;
            }
            else
            {
                /* Do Nothing */
            }
            break;
        }

        /* In case of preliminary frozen */
        case DSM_QUAL_PREMFROZEN:
        {
            break;
        }

        /* In case of default */
        case DSM_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Dfftl_bLimIntv = FALSE;
            Dfftl_stLimIntv = FALSE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : AWDECU_AWD1_trqLimIntv
 * Function description : Calculates the Differential limitation tourque
 *
 * Input messages       : Name                 Description
 *                        Com_rtrqLimAWD       relative differential limitation torque from CAN
 *                        CoETS_trqUnFltLtd    low idle governor torque
 *                        RngMod_trqClthMin    friction torque + accessories torque
 *                        PT_trqLos            transmission torque loss
 *                        PT_rTrq              transmission ratio of power train
 *
 * Output messages      : Name                 Description
 *                        Dfftl_trqLimDes      Differential limitation tourque
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AWDECU_AWD1_trqLimIntv(bool bDfftlLimIntv,uint8 dFrmId )
{

    /*check if AWD1 frame is enabled */
    if (dFrmId == COM_RXFRM_AWD1_BP)
    {

        if (bDfftlLimIntv)
        {
            #if (HEVTYP_SY > 0)
            /* translate into high resolution wheel torque */
            Dfftl_trqLimDes = ComCIL_TransCANTRQ2TRQHIGH( (sint16)Com_rtrqLimAWD,
                                                          (uint8)COMCIL_REL2WHLHIGH,
                                                          (uint16)Com_trqMaxNorm_C,
                                                          TRQ_ZERO,
                                                          Com_trqFrc,
                                                          PT_trqLos,
                                                          PT_rTrq,
                                                          TRANS_R_ONE
                                                         );
            #else
            /* translate into high resolution wheel torque */
            Dfftl_trqLimDes = ComCIL_TransCANTRQ2TRQHIGH( (sint16)Com_rtrqLimAWD,
                                                          (uint8)COMCIL_REL2WHLHIGH,
                                                          (uint16)Com_trqMaxNorm_C,
                                                          CoETS_trqUnFltLtd,
                                                          RngMod_trqClthMin,
                                                          PT_trqLos,
                                                          PT_rTrq,
                                                          TRANS_R_ONE
                                                         );
            #endif
        }
        else
        {
            /* Set default value */
            Dfftl_trqLimDes = TRQPRPHIGH_MAX;
        }
    }
    /* check if AWD02 frame is enabled*/
    else if(dFrmId == COM_RXFRM_AWD02_BP)
    {
        if (bDfftlLimIntv && (Com_trqLimAWD !=  FRM_NEUTVAL_S16) )
        {
            #if (HEVTYP_SY > 0)
            /* translate into high resolution wheel torque */
            Dfftl_trqLimDes = ComCIL_TransCANTRQ2TRQHIGH( (sint16)Com_trqLimAWD,
                                                          (uint8)COMCIL_INR2WHLHIGH,
                                                          TRQ_ZERO,
                                                          TRQ_ZERO,
                                                          Com_trqFrc,
                                                          PT_trqLos,
                                                          PT_rTrq,
                                                          TRANS_R_ONE
                                                         );
            #else
            /* translate into high resolution wheel torque */
            Dfftl_trqLimDes = ComCIL_TransCANTRQ2TRQHIGH( (sint16)Com_trqLimAWD,
                                                          (uint8)COMCIL_INR2WHLHIGH,
                                                          TRQ_ZERO,
                                                          CoETS_trqUnFltLtd,
                                                          RngMod_trqClthMin,
                                                          PT_trqLos,
                                                          PT_rTrq,
                                                          TRANS_R_ONE
                                                         );
            #endif
        }
        else
        {
            /* Set default value */
            Dfftl_trqLimDes = TRQPRPHIGH_MAX;

        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
