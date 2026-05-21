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

/* module interface */
#include "engecu_enghyb_inf.h"
#include "engecu_enghyb_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__comcil__10ms__RAM__s32__START
#if (HEVTYP_SY > 0)
static SrvB_SWTmrS16 tmrEngHybBMSInfoVld; /* Timer for error in BMS3 or BM6 message on Hybrid CAN */
static sint32 tmrHybTxt;               /* Timer for delay, Hybrid text */
#endif
__PRAGMA_USE__comcil__10ms__RAM__s32__END

__PRAGMA_USE__comcil__10ms__RAM__x8__START
#if (HEVTYP_SY > 0)
static bool   stNCmbEng;                /* Hysteresis status of Epm_nEng */
#endif
__PRAGMA_USE__comcil__10ms__RAM__x8__END

/**
 ***************************************************************************************************
 * EngECU_EngHyb_Proc_Ini.
 *
 * Initialisation of all the EngECU messages which are sent from ENGHYB1 and ENG10 CAN frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_EngHyb_Proc_Ini(void)
{
    /* compiler switch to select Hybrid electrical vehicle */
    #if(HEVTYP_SY > 0 )
    /*Relative Inner torque without External intervention */
    initValueRAM(RTRQ_ZERO  ,&Com_rtrqClthCmbEngNoExtDem);
    initValueRAM(0  ,&Com_stCmbEngActv);    /* Status of Internal-combustion engine */
    initValueRAM(EPM_N_ZERO ,&Com_nCmbEng); /* Engine speed information */
    initValueRAM(FALSE      ,&stNCmbEng);   /* Initialise hysteresis status of Epm_nEng */
    initValueRAM(0  ,&Com_stHEV);           /* Status of Hybrid Vehicle */
    initValueRAM(TIME_US_ZERO  ,&tmrHybTxt);          /*Timer initialization*/
    #endif
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_EngHyb_Proc
 *
 * This is a 10msec process, which updates the ENGHYB1 frame messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_EngHyb_Proc(void)
{
/* compiler switch to select Hybrid electrical vehicle */
#if(HEVTYP_SY > 0 )

    /* Get Info about Relative Inner torque without External intervention */
    Com_rtrqClthCmbEngNoExtDem = EngECU_EngHyb_trqClthCmbEngNoExtDem_inl();

    /* Get Info about Status of Internal-combustion engine */
    Com_stCmbEngActv = EngECU_EngHyb_CmbEngActv_inl();

    /* Calculation of Hybrid Status */
    EngECU_EngHyb_stHEV_inl();

    /* Calculation of Hybrid Text */
    EngECU_EngHyb_stHybTxt_inl();

    /* Calculation of Electric Motor status */
    Com_stElmActv = EngECU_EngHyb_stElmActv_inl();

    /* Calculation of  Clutch Status*/
    EngECU_EngHyb_stECl_inl();

    /* Calculation of combustion engine speed */
    EngECU_EngHyb_nCmbEng_inl();

    /* Calculation of e-drive acknowledgement status */
    EngECU_EngHyb_stExtdElecDrvStgy_inl();

    /* Calculation of error state of BMS3 and BMS6 on Hybrid-CAN */
    EngECU_EngHyb_stBMSInfoVld_inl();

#endif
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_EngHyb_trqClthCmbEngNoExtDem_inl
 *
 * This function evaluates Relative Inner torque without External intervention to be sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Relative Inner torque without External intervention information
 * \seealso SrvB_Sub16
 ***************************************************************************************************
 */

#if(HEVTYP_SY > 0 )

static inline sint16 EngECU_EngHyb_trqClthCmbEngNoExtDem_inl(void)
{
    sint16 trqNoExt; /* Local variable for Inner torque without External intervention information */
    sint16 rtrqNoExt;  /*Local variable for relative Inner torque without External intervention   */

    /* Updating the local variable for Inner torque without External intervention information */
    trqNoExt  = SrvB_Sub16 (PTODi_trqClthDesDrv ,PTODi_trqElMTgt);

    /*Updating the measuring Point */
    Com_trqClthCmbEngNoExtDem = trqNoExt;

    /* Converting to relative torque for CAN */
    rtrqNoExt = (sint16)(SrvB_MulDiv16( trqNoExt
                                            ,NORM_TRQ2PRC_CAN_LOW
                                            , Com_trqMaxNorm_C
                                            )
                              );


    /* Return the relative Inner torque without External intervention information */
    return (rtrqNoExt);
}

#endif

/**
 ***************************************************************************************************
 * EngECU_EngHyb_CmbEngActv_inl
 *
 * This function updates the Status of Internal-combustion engine.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Status of Internal-combustion engine
 * \seealso SrvB_RSFF
 ***************************************************************************************************
 */

#if(HEVTYP_SY > 0 )

static inline uint8 EngECU_EngHyb_CmbEngActv_inl(void)
{
    uint8 stCmbEngActv; /* Local variable used for Status of Internal-combustion engine */
    bool bRSFFState;
    static bool stRSFFCmbEng; /* Local variable used to store RSFF status */

    bRSFFState = SrvB_RSFF(CoVeh_stEngStopOrd, CoVeh_stEngStrtOrd, &stRSFFCmbEng);

    if ((bRSFFState != FALSE) && (CoEng_st == COENG_RUNNING))
    {
        stCmbEngActv = COM_CMBENG_ACTV;
    }
    else
    {
        stCmbEngActv = COM_CMBENG_NOTACTV;
    }

    return (stCmbEngActv);

}

#endif /* HEVTYP_SY */


/**
 ***************************************************************************************************
 * EngECU_EngHyb_stHEV_inl
 *
 * Calculation of Hybrid Status
 *
 * \param   void
 * \param
 * \return  uint8
 * \retval  Hybrid Status
 * \retval
 * \seealso SrvB_PutBit
 * \usedresources
 ***************************************************************************************************
 */

#if (HEVTYP_SY > 0)

static inline void EngECU_EngHyb_stHEV_inl(void)
{
    /* Hybrid vehicle is present */
    SrvB_PutBit(Com_stHEV, COM_STHEVAVL, (bool) TRUE);

    /* Hybrid error lamp */
    SrvB_PutBit(Com_stHEV, COM_STHEVERRLMP, DSM_GetDscPermission(FId_ComHEVErrLmp) == FALSE);

    /* Hybrid warning lamp */
    SrvB_PutBit(Com_stHEV, COM_STHEVWARNLMP, !(DSM_GetDscPermission(FId_ComHEVWarnLmp)));

    /* Hybrid High Voltage error */
    SrvB_PutBit(Com_stHEV, COM_STHEVERRHV, !(DSM_GetDscPermission(FId_ComHEVErrHighVltg)) ||
                                           VDDC_bPrfLim);
}

#endif /* HEVTYP_SY */


/**
 ***************************************************************************************************
 * EngECU_EngHyb_stHybTxt_inl
 *
 * Calculation of Hybrid Text
 *
 * \param   void
 * \param
 * \return  uint8
 * \retval  Hybrid Text
 * \retval
 * \seealso SrvB_PutBit
 * \usedresources
 ***************************************************************************************************
 */

#if (HEVTYP_SY > 0)

static inline void EngECU_EngHyb_stHybTxt_inl(void)
{
    uint8 stHybTxt = 0;
    uint8 array_pos;
    uint32 stStopEna;          /*Local variable to hold intermediate result*/
    bool stTrnDly;           /*Local variable to hold intermediate result*/

    /* Bit 0: Hybrid error lamp */
    SrvB_PutBit(stHybTxt, 0, !(DSM_GetDscPermission(FId_ComHEVErrLmp)));

    /* Bit 1: Hybrid warning lamp */
    SrvB_PutBit(stHybTxt, 1, !(DSM_GetDscPermission(FId_ComHEVWarnLmp)));

    /* Bit 2: engine restart */
    SrvB_PutBit(stHybTxt, COM_STHYBTXTENGRSTRT_BP, CoPOM_bIMMODisbl);

    /* Bit 3: free */
    /* CoPOM_bHybText1 not available at the moment, shall be used later */
    /* SrvB_PutBit(stHybTxt, 3, CoPOM_bHybText1); */

    /* Bit 4: Hybrid not available */
    stStopEna = (CoPOM_stStopEna ^ Com_stStopEnaInvMsk_C);
    stTrnDly  = SrvX_TrnOnDly( (bool)(((stStopEna & Com_stStopEnaMsk_C) > 0) && 
                                      ((stStopEna & Com_stStopEnaDisblMsk_C)==0)
                                      && (SrvB_GetBit(CoPOM_stMnStExtd, COPOM_BPOSHYB))),
                                      &tmrHybTxt,
                                      Com_tiHybTxtNoStopEna_C,
                                      (DT/TIME_DT_10MS)
                              );

    SrvB_PutBit(stHybTxt, COM_STHYBTXTNOHYBFUNC_BP, stTrnDly);

    /* Bit 5: extended drive not available */
    SrvB_PutBit(stHybTxt, 5, (CoPOM_stExtdElecDrvStgyDispl && SrvB_GetBit(CoPOM_stMnStExtd, COPOM_HYBDRVRDN_BP)));

    /* Bit 6: engine restart */
    SrvB_PutBit(stHybTxt, 6, (HVB_rRelSOC <= 0) && (SrvB_GetBit(CoPOM_stMnStExtd, COPOM_BPOSHYB)));

    /* Bit 7: free */
    /* CoPOM_bHybText2 not available at the moment, shall be used later */
    /* SrvB_PutBit(stHybTxt, 7, CoPOM_bHybText2); */

    /* update measurement point */
    Com_stHybTxtUnMsk_mp = stHybTxt;

    /* get priority */
    for (array_pos = 0; array_pos <= 7; array_pos++)
    {
        if (SrvB_GetBit(stHybTxt, array_pos))
        {
            stHybTxt = SrvB_Sub8((sint32)stHybTxt,
                                 (sint32)(stHybTxt & Com_stHybTxtDisblMsk_C[array_pos]));
        }
    }

    /* set hybrid text */
    Com_stHybTxt = stHybTxt;

}

#endif /* HEVTYP_SY */


/**
 ***************************************************************************************************
 * EngECU_EngHyb_stElmActv_inl
 * Calculation of Electric Motor status
 *
 * \param   void
 * \param
 * \return  uint8
 * \retval  Electric Motor Status
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


#if (HEVTYP_SY > 0)

static inline uint8 EngECU_EngHyb_stElmActv_inl(void)
{

    uint8 stElmActv; /* Local variable used for Electric Motor status */

    /* Status of electric motor */
    stElmActv = (uint8) ((CoPOM_stM == 12) || (CoPOM_stM == 15));

    return (stElmActv);

}

#endif /* HEVTYP_SY */


/**
 ***************************************************************************************************
 * EngECU_EngHyb_stECl_inl
 * This function calculates Clutch Status which is sent over CAN
 *
 * \param   void
 * \param
 * \return  uint8
 * \retval  Clutch Status
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)
static inline void EngECU_EngHyb_stECl_inl(void)
{
    /* Check if Clutch Error is present */
    if(ECl_bClthErr != FALSE)
    {
        Com_stECl = COM_ECL_CLTHERR;
    }
    /*check if Clutch is open */
    else if (ECl_bNoGrip != FALSE )
    {
        Com_stECl = COM_ECL_NOGRIP;
    }
    /*check if clutch is in transition */
    else if (ECl_bSlip != FALSE)
    {
        Com_stECl = COM_ECL_SLIP;
    }
    /* check if Clutch is closed */
    else if((ECl_bGrip != FALSE) && (ECl_trqAct > Com_trqEClGrip_C))
    {
        Com_stECl = COM_ECL_GRIP;
    }
    else
    {
        Com_stECl = 0;
    }
}

#endif /* HEVTYP_SY */


/**
 ***************************************************************************************************
 * EngECU_EngHyb_nCmbEng_inl
 * This function calculates combustion engine speed which is sent over CAN
 *
 * \param   void
 * \param
 * \return  void
 * \retval  None
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)
static inline void EngECU_EngHyb_nCmbEng_inl(void)
{
    if (!SrvB_HystLR(Epm_nEng, Com_nEngSwtLow_C, Com_nEngSwtHi_C, &stNCmbEng))
    {
        /* update engine speed information */
        Com_nCmbEng = Epm_nEngTooth10ms;
    }
    else
    {
        /* update engine speed information */
        Com_nCmbEng = Epm_nEng;
    }
}

#endif /* HEVTYP_SY */

/**
 ***************************************************************************************************
 * EngECU_EngHyb_stExtdElecDrvStgy_inl
 * This function acknowledges the e-drive-mode for sending over CAN
 *
 * \param   void
 * \param
 * \return  void
 * \retval  None
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)
static inline void EngECU_EngHyb_stExtdElecDrvStgy_inl(void)
{
    Com_stExtdElecDrvStgy = (uint8)CoPOM_bExtdElecDrvStgy;
}
#endif /* HEVTYP_SY */

/**
 ***************************************************************************************************
 * EngECU_EngHyb_stBMSInfoVld_inl
 * This function calculates the error state of BMS3 and BMS6 on Hybrid-CAN
 *
 * \param   void
 * \param
 * \return  void
 * \retval  None
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)
static inline void EngECU_EngHyb_stBMSInfoVld_inl(void)
{
    /* check error of BMS3 and BMS6 message on Hybrid-CAN */
    if (!DSM_GetDscPermission(FId_ComBMSInfoVld))
    {
        /* check if timer is not running */
        if ((SrvB_TestSWTmrS16 (&tmrEngHybBMSInfoVld)) != FALSE)
        {
            SrvB_StartSWTmrS16 (&tmrEngHybBMSInfoVld);
        }
        /* check if time elapsed */
        if ((SrvB_DiffSWTmrS16 (&tmrEngHybBMSInfoVld)) >= Com_tiBMSInfoVld_C)
        {
            /* set info message invalid */
            Com_stBMSInfoVld = (uint8)0;
        }
    }
    else
    {
        /* no error, stop timer, set info message valid */
        SrvB_StopSWTmrS16 (&tmrEngHybBMSInfoVld);
        Com_stBMSInfoVld = (uint8)1;
    }
}
#endif /* HEVTYP_SY */
