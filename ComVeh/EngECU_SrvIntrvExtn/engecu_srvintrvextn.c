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
#include "engecu_srvintrvextn_inf.h"
#include "engecu_srvintrvextn_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__comcil__50ms_1s__RAM__x32__START
static sint32 dSotLdWIV2Itg;           /* Soot Index integrator value */
__PRAGMA_USE__comcil__50ms_1s__RAM__x32__END

__PRAGMA_USE__comcil__50ms_1s__RAM__x8__START
static uint8  lSrvIntrvMin;            /* Interval Wmin information */
static uint8  lSrvIntrvMax;            /* Interval Wmax information */
static uint8  tiSrvIntrvMin;           /* Minimum Time Interval before Service information */
static uint8  tiSrvIntrvMax;           /* Maximum Time Interval before Service information */
static uint8  cntSotIdx;               /* counter for soot load correction */
static bool   bEquivAvlSot;            /* To check the availability of new soot info  */
static bool   bEquivAvlWearCons;       /* To check the availability of new wear info  */
static bool   bOilLvlCntAvl;           /* To check the availability of new dCAN and zCAN */
static bool   bTOSSensWrn;             /* To check the availability of new Sensor Warning */
__PRAGMA_USE__comcil__50ms_1s__RAM__x8__END
/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_Proc_ini
 * Function description : Init process for the messages
 *
 * Input messages       : Name                     Description
 *                        none                     -
 *
 * Output messages      : Name                     Description
 *                        Com_dSotIdx              Soot index information
 *                        Com_dWearIdx             Wear index information
 *                        Com_lOilLvl              Oil level threshold information
 *                        Com_lOilLvlSig           Oil level threshold information for tester
 *                        Com_volNrmConsCyl        Normalised fuel consumption per cylinder
 *                        Com_facWearIdx           Weighting factor of wear index
 *                        Com_facSotTrb            Weighting factor of soot or turbo
 *                        Com_dSlpFilgCrv          Slope of the filling curve information
 *                        Com_dSotEquiv            Index soot load
 *                        Com_dWearConsEquiv       Index oil load
 *                        Com_dOilShrtTAvrg        Short Time Mean Value
 *                        Com_dOilLvlCnt           Oil Level Counter
 *                        Com_stTOSSensWrn         TOS Sensor Warning
 *                        Com_dAvrgOilLvl          Number of oil level mean value
 *                        Com_volOilOfsMax         Oil level maximum offset
 *                        Com_volOilOvrFlwHys      Oil overflow threshold hysteresis
 *                        Com_volOilWarnThresOfs   Oil Warning Threshold Offset
 *                        Com_volOilWarnThresTolc  Oil Warning Threshold Tolerance
 *                        Com_lSrvIntrvMin         Interval Wmin
 *                        Com_stOilOvrFlwDet       Overflow detection active
 *                        Com_lSrvIntrvMax         Interval Wmax
 *                        Com_volOilLvlMax         Threshold for maximum oil level
 *                        Com_dMinOilLvlDiff       Number of Averaging
 *                        Com_tiSrvIntrvMin        Minimum Time Interval before Service
 *                        Com_tiSrvIntrvMax        Maximum Time Interval before Service
 *                        Com_dOilEvalMin          Averaged Distance
 *
 * Return value         : Name                     Description
 *                        void                     -
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_Proc_ini(void)
{
    /* Check if WIV is deactivated by functioncoding */
    if(SrvB_GetBit(BasSvrAppl_stFCodPresent,BASSVRAPPL_STPOS_SLMPCTL_BP)
        &&((BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_HW)
        ||(BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_CAN)))
    {
        lSrvIntrvMin  = Com_lSrvIntrvMinNoWIV_C;
        lSrvIntrvMax  = Com_lSrvIntrvMaxNoWIV_C;
        tiSrvIntrvMin = Com_tiSrvIntrvMinNoWIV_C;
        tiSrvIntrvMax = Com_tiSrvIntrvMaxNoWIV_C;
    }
    else
    {
        lSrvIntrvMin  = Com_lSrvIntrvMin_C;
        lSrvIntrvMax  = Com_lSrvIntrvMax_C;
        tiSrvIntrvMin = Com_tiSrvIntrvMin_C;
        tiSrvIntrvMax = Com_tiSrvIntrvMax_C;
    }

    /* init send messages */
    initValueRAM(0  ,&Com_dSotIdx);
    initValueRAM(0  ,&Com_dWearIdx);
    initValueRAM(0  ,&Com_lOilLvl);
    initValueRAM(0  ,&Com_lOilLvlSig);
    Com_volNrmConsCyl       = Com_volNrmConsCyl_C;
    Com_facWearIdx          = Com_facWearIdx_C ;
    Com_facSotTrb           = Com_facSotTrb_C;
    Com_dSlpFilgCrv         = Com_dSlpFilgCrv_C;
    initValueRAM(0  ,&Com_dSotEquiv);
    initValueRAM(0  ,&Com_dWearConsEquiv);
    initValueRAM(0  ,&Com_dOilShrtTAvrg);
    initValueRAM(0  ,&Com_dOilLvlCnt);
    initValueRAM(FALSE  ,&Com_stTOSSensWrn);
    Com_dAvrgOilLvl         = Com_dAvrgOilLvl_C;
    Com_volOilOfsMax        = Com_volOilOfsMax_C;
    Com_volOilOvrFlwHys     = Com_volOilOvrFlwHys_C;
    Com_volOilWarnThresOfs  =  Com_volOilWarnThresOfs_C;
    Com_volOilWarnThresTolc = Com_volOilWarnThresTolc_C;
    Com_lSrvIntrvMin        = lSrvIntrvMin;
    Com_stOilOvrFlwDet      = Com_stOilOvrFlwDet_C;
    Com_lSrvIntrvMax        = lSrvIntrvMax;
    Com_volOilLvlMax        = Com_volOilLvlMax_C;
    initValueRAM(0  ,&Com_dMinOilLvlDiff);
    Com_tiSrvIntrvMin       = tiSrvIntrvMin;
    Com_tiSrvIntrvMax       = tiSrvIntrvMax;
    initValueRAM(0  ,&Com_dOilEvalMin);

    /* Static Variables */
    bEquivAvlSot      = SLmpCtl_bEquivAvl;
    bEquivAvlWearCons = SLmpCtl_bEquivAvl;
    bOilLvlCntAvl     = SLmpCtl_bOilLvlCntAvl;
    initValueRAM(FALSE  ,&bTOSSensWrn);
    /* Read the status of the EEPROM block */
    if((Eep_ReadBlockStatus(EEP_ENGECU) & EEP_STAT_INI_ORGVAL_MSK) > 0)
    {
        /* Read the Soot Load integrator value from EEPROM */
        (void)Eep_ReadRam(EEP_ENGECU_SOTLOAD_S32, &dSotLdWIV2Itg);
    }
    else
    {
        /* If reading has Error, Soot Load integrator is reset to zero */
        dSotLdWIV2Itg =0;
    }

    /* Initialize the measuing point with the Soot Load integrator value from EEPROM */
    Com_dSotLdItg_mp = dSotLdWIV2Itg;

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_Proc
 * Function description : Engine Flexia process implementation
 *
 * Input messages       : Name                    Description
 *                        none                        -
 *
 * Output messages      : Name                     Description
 *                        Com_dSotIdx              Soot index information
 *                        Com_dWearIdx             Wear index information
 *                        Com_lOilLvl              Oil level threshold information
 *                        Com_lOilLvlSig           Oil level threshold information for tester
 *                        Com_volNrmConsCyl        Normalised fuel consumption per cylinder
 *                        Com_facWearIdx           Weighting factor of wear index
 *                        Com_facSotTrb            Weighting factor of soot or turbo
 *                        Com_dSlpFilgCrv          Slope of the filling curve information
 *                        Com_dSotEquiv            Index soot load
 *                        Com_dWearConsEquiv       Index oil load
 *                        Com_dOilShrtTAvrg        Short Time Mean Value
 *                        Com_dOilLvlCnt           Oil Level Counter
 *                        Com_stTOSSensWrn         TOS Sensor Warning
 *                        Com_dAvrgOilLvl          Number of oil level mean value
 *                        Com_volOilOfsMax         Oil level maximum offset
 *                        Com_volOilOvrFlwHys      Oil overflow threshold hysteresis
 *                        Com_volOilWarnThresOfs   Oil Warning Threshold Offset
 *                        Com_volOilWarnThresTolc  Oil Warning Threshold Tolerance
 *                        Com_lSrvIntrvMin         Interval Wmin
 *                        Com_stOilOvrFlwDet       Overflow detection active
 *                        Com_lSrvIntrvMax         Interval Wmax
 *                        Com_volOilLvlMax         Threshold for maximum oil level
 *                        Com_dMinOilLvlDiff       Number of Averaging
 *                        Com_tiSrvIntrvMin        Minimum Time Interval before Service
 *                        Com_tiSrvIntrvMax        Maximum Time Interval before Service
 *                        Com_dOilEvalMin          Averaged Distance
 *
 * Return value         : Name                     Description
 *                        void                        -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_Proc(void)
{

    /* check if ENGFLX or WIV01 frame is enabled */
    if ( EngECU_EngflxWIV01_IsFrmEna_inl() != FALSE )
    {
        /* Check if the WIV2 CAN versions are selected using WIV mask */
        if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV2)
        {
            /* Get the soot index information */
            Com_dSotIdx = EngECU_SrvIntrvExtn_SotIdx_inl();

            /* Get the wear index information*/
            Com_dWearIdx = EngECU_SrvIntrvExtn_WearIdx_inl();

            /* Get oil level threshold information */
            Com_lOilLvl = EngECU_SrvIntrvExtn_OilLvl_inl();

            /* Due to message multiplexing, Com_lOilLvl will be toggling. In order to facilitate
               a constant value for the tester, this message is written on a additional interface */
            Com_lOilLvlSig = Com_lOilLvl;

            /* The normalised fuel consumption per cylinder */
            Com_volNrmConsCyl = EngECU_SrvIntrvExtn_NrmConsCyl_inl();

            /* Get the weighting factor of wear index */
            Com_facWearIdx = EngECU_SrvIntrvExtn_WgtWearIdx_inl();

            /* Get the weighting factor of soot(for diesel engines) or turbo(for gasoline engines)*/
            Com_facSotTrb =  EngECU_SrvIntrvExtn_WgtSotTrb_inl();

            /* Get the slope of the filling curve information */
            Com_dSlpFilgCrv = EngECU_SrvIntrvExtn_SlpFilgCrv_inl();
        }

        /* Check if the WIV3 CAN versions are selected using WIV mask */
        else if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV3 )
        {
            /* Get the Index soot load */
            Com_dSotEquiv = EngECU_SrvIntrvExtn_SotEquiv_inl();

            /* Get the Index oil load */
            Com_dWearConsEquiv = EngECU_SrvIntrvExtn_WearCons_inl();

            /* Get the Short Time Mean Value */
            Com_dOilShrtTAvrg = EngECU_SrvIntrvExtn_ShrtTAvrg_inl();

            /* Get the Oil Level Counter */
            Com_dOilLvlCnt = EngECU_SrvIntrvExtn_OilLvlCnt_inl();

            /* Get the TOS Sensor warning information */
            EngECU_SrvIntrvExtn_TOSSensWrn_inl();

            /* Get the Number of oil level mean value */
            Com_dAvrgOilLvl = EngECU_SrvIntrvExtn_AvrgOilLvl_inl();

            /* Get the Oil level maximum offset */
            Com_volOilOfsMax = EngECU_SrvIntrvExtn_OilOfsMax_inl();

            /* Get the Oil overflow threshold hysteresis */
            Com_volOilOvrFlwHys = EngECU_SrvIntrvExtn_OvrFlwHys_inl();

            /* Get the Oil Warning Threshold Offset */
            Com_volOilWarnThresOfs = EngECU_SrvIntrvExtn_ThresOfs_inl();

            /* Get the Oil Warning Threshold Tolerance */
            Com_volOilWarnThresTolc = EngECU_SrvIntrvExtn_ThresTolc_inl();

            /* Get the Overflow detection active */
            Com_stOilOvrFlwDet = EngECU_SrvIntrvExtn_OvrFlwDet_inl();

            /* Get the Interval Wmin */
            Com_lSrvIntrvMin = EngECU_SrvIntrvExtn_lIntrvMin_inl();

            /* Get the Interval Wmax */
            Com_lSrvIntrvMax = EngECU_SrvIntrvExtn_lIntrvMax_inl();

            /* Get the Threshold for maximum oil level */
            Com_volOilLvlMax = EngECU_SrvIntrvExtn_OilLvlMax_inl();

            /* Get the Number of Averaging */
            Com_dMinOilLvlDiff = EngECU_SrvIntrvExtn_LvlDiff_inl();

            /* Get the Minimum Time Interval before Service */
            Com_tiSrvIntrvMin = EngECU_SrvIntrvExtn_tiIntrvMin_inl();

            /* Get the Maximum Time Interval before Service */
            Com_tiSrvIntrvMax = EngECU_SrvIntrvExtn_tiIntrvMax_inl();

            /* Get the Averaged Distance */
            Com_dOilEvalMin = EngECU_SrvIntrvExtn_EvalMin_inl();
        }
        else if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4 )
        {
            /* Get the Index soot load */
            Com_dSotEquiv = EngECU_SrvIntrvExtn_SotEquiv_inl();

            /* Get the Index oil load */
            Com_dWearConsEquiv = EngECU_SrvIntrvExtn_WearCons_inl();

            /* Get the Interval Wmin */
            Com_lSrvIntrvMin = EngECU_SrvIntrvExtn_lIntrvMin_inl();

            /* Get the Interval Wmax */
            Com_lSrvIntrvMax = EngECU_SrvIntrvExtn_lIntrvMax_inl();

            /* Get the Minimum Time Interval before Service */
            Com_tiSrvIntrvMin = EngECU_SrvIntrvExtn_tiIntrvMin_inl();

            /* Get the Maximum Time Interval before Service */
            Com_tiSrvIntrvMax = EngECU_SrvIntrvExtn_tiIntrvMax_inl();

        }
        else
        {
           /* No Code at the moment */
        }

    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_EngflxWIV01_IsFrmEna_inl
 * Function description : Checks if ENGFLX or WIV01 frame is enabled.
 *
 * Input messages       : Name                    Description
 *                        Com_stFrmTxEna          bit mask of enabled TX messages
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        bool                    TRUE if ENGFLX or WIV01 frame is enabled,
 *                                                FALSE otherwise
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline bool EngECU_EngflxWIV01_IsFrmEna_inl(void)
{
    return ( (ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGFLX_BP) != FALSE ) ||
             (ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_WIV01_BP) != FALSE )
           );
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_SotIdx_inl
 * Function description : The soot index value over ENGFLX frame corresponds to information about
 *                        formation of the soot index obtained from service lamp control module.
 *
 * Input messages       : Name                 Description
 *                        SLmpCtl_swtTyp       Selection switch for WIV
 *                        SLmpCtl_swtEna       WIV activation status
 *                        SLmpCtl_dSotIdx      Soot index information valid for WIV2
 *
 * Return value         : Name                 Description
 *                        dSotIdx              soot index information.
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_SotIdx_inl(void)
{
    uint16 dSotIdx;     /* Local variable for soot index */
    sint16 dSotLdtmp;   /* Local variable to hold the difference between input value and max val */
    uint16 dSotIdx_val; /* Local variable for soot index */

    /* Check if WIV2 is selected */
    if ((SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV2) &&
        (SLmpCtl_swtEna != FALSE))
    {
        /* Check if Soot Index is greater than maximum value OR integrator value is greater than
           the maximum value when T15 is on */
        if( (SLmpCtl_dSotIdx >= Com_dSotLdWIV2Max_C) ||
            (T15_st && (dSotLdWIV2Itg >= Com_dSotLdWIV2Max_C)) )
        {
            dSotLdtmp   =  SrvB_Sub16(SLmpCtl_dSotIdx, Com_dSotLdWIV2Max_C);

            /* Calculate the integrator only every Com_cntSotIdx_C times because of difference
               between process repetition time and message updation time */
            if(cntSotIdx >= (Com_cntSotIdx_C-1))
            {
                dSotLdWIV2Itg = SrvB_Limit( (SrvB_Add32(dSotLdWIV2Itg, (sint32)dSotLdtmp)),
                                            0,
                                            MAXSINT32 );
                cntSotIdx     = 0;

            }
            else
            {
                cntSotIdx++;
            }

            /* Update the integrator value to an mp for measurements */
            Com_dSotLdItg_mp =  dSotLdWIV2Itg;

            /* Soot index value is updated with the calibrated max value */
            dSotIdx_val      =  Com_dSotLdWIV2Max_C;

            /* Write the integrator value to the EEPROM */
            (void)Eep_WriteRam(EEP_ENGECU_SOTLOAD_S32, &dSotLdWIV2Itg);
        }
        else
        {
            /* Soot index value is updated with the calculated value */
            dSotIdx_val = SLmpCtl_dSotIdx;
        }

        /* Convert the soot index value to the CAN value */
        dSotIdx = (uint16)Frm_PhyConvINT2CAN((sint32)dSotIdx_val,
                                             Frm_0x01_cs32,
                                             Frm_0x00_cs32,
                                             FACTOR_ONE,
                                             FACTOR_ONE);
    }
    else
    {
        /* For Gasoline System if WIV is not selected */
        dSotIdx = 0;
    }

    /* Return the calculated soot index value to be sent over CAN */
    return ((uint8)dSotIdx);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_WearIdx_inl
 * Function description : The wear index value over ENGFLX frame corresponds to information about
 *                        formation of the wear index obtained from service lamp control module.
 *
 * Input messages       : Name                     Description
 *                        SLmpCtl_swtTyp           Selection switch for WIV
 *                        SLmpCtl_swtEna           WIV activation status
 *                        SLmpCtl_dWearIdx         Wear index information valid for WIV2
 *
 * Return value         : Name                     Description
 *                        dWearIdx                 wear index information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_WearIdx_inl(void)
{
    uint16 dWearIdx;    /* Local variable for wear index */

    /* Check if WIV - type WIV2 is selcted and if the selected WIV is activated */
    if ((SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV2) &&
        (SLmpCtl_swtEna != FALSE))
    {
       /* return the calculated wear index value */
       dWearIdx = (uint16)Frm_PhyConvINT2CAN(SLmpCtl_dWearIdx,
                                             Frm_0x01_cs32,
                                             Frm_0x00_cs32,
                                             FACTOR_ONE,
                                             FACTOR_ONE);
    }
    else
    {
       /* If WIV is not active; espially for gasoline systems */
        dWearIdx = 0;
    }

    return ((uint8)dWearIdx);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OilLvl_inl
 * Function description : The function provides the information about oil level threshold
 *
 *
 * Input messages       : Name                    Description
 *                        Epm_nEng                engine speed
 *                        Oil_tPULS               Swamp oil temperature
 *
 * Return value         : Name                    Description
 *                        Com_lOilLvl             Oil threshold information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_OilLvl_inl(void)
{
    /* Information about oil level threshold  */
    return (SrvX_IpoMapS16S16(Epm_nEng, Oil_tPULS, Com_lOilLvl_MAP));

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_NrmConsCyl_inl
 * Function description : The fuel consumption per cylinder is returned from this func.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_volNrmConsCyl_C     Fuel consumption per cylinder
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_NrmConsCyl_inl(void)
{
    /* The fuel consumption per cylinder  */
    return (Com_volNrmConsCyl_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_WgtWearIdx_inl
 * Function description : The weighting factor of the wear index is returned from this func.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_facWearIdx_C        Weighting factor of the wear index
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START


inline uint16 EngECU_SrvIntrvExtn_WgtWearIdx_inl(void)
{
    /* Weighting factor of the wear index  */
    return (Com_facWearIdx_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_WgtSotTrb_inl
 * Function description : The weighting factor of soot (for diesel engines) or turbo
 *                        (for gasoline engines) is returned from this func.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_facSotTrb_C         Weighting factor of soot or turbo
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_WgtSotTrb_inl(void)
{
    /* Weighting factor of soot or turbo  */
    return (Com_facSotTrb_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_SlpFilgCrv_inl
 * Function description : The slope of the filling curve information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_dSlpFilgCrv_C       Slope of the filling curve information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_SlpFilgCrv_inl(void)
{
    /* Slope of the filling curve information */
    return (Com_dSlpFilgCrv_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_SotEquiv_inl
 * Function description : Index soot load information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        SLmpCtl_bEquivAvl       Availability status for soot/wear Equivalent
 *
 * Return value         : Name                    Description
 *                        dSotEquiv               Index soot load information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_SotEquiv_inl(void)
{
    uint32 dSotEquiv;

    /* Diesel */
    if (CMBTYP_SY == CMBTYP_DS)
    {

        /* Check if new soot index load information is available */
        if(bEquivAvlSot != SLmpCtl_bEquivAvl)
        {
            /* return the calculated soot index value */
            dSotEquiv = Frm_PhyConvINT2CAN(SLmpCtl_dSotEquiv,
                                           Frm_0x01_cs32,
                                           Frm_0x00_cs32,
                                           FAC_WEARSOTIDX_RES_REV,
                                           FAC_WEARSOTIDX_RES_REV);

            /* Limit the soot index between 0 and FFFE */
            dSotEquiv = SrvB_Limit(dSotEquiv, Frm_0x00_cu32, Frm_0xFFFE);

        }
        /* If no new index soot load information is available */
        else
        {
            dSotEquiv = 0;
        }

    }
    /* Gasoline */
    else
    {
        dSotEquiv = 0;
    }
    /* Index soot load information */
    return ((uint16)dSotEquiv);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_WearCons_inl
 * Function description : Index wear and consumption equivalent is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        SLmpCtl_dWearEquiv      Wear equivalent of the SLmpCtl module
 *                        SLmpCtl_dConsEquiv      Consumption equivalent of the SLmpCtl module
 *
 * Return value         : Name                    Description
 *                        dWearConsEquiv          Index wear and consumption equivalent information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_WearCons_inl(void)
{
    uint32 dWearConsEquiv;
    uint32 dWearConsEquivSLmp;


    /* Diesel */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
        dWearConsEquivSLmp = SLmpCtl_dWearEquiv;
    }
    /* Gasoline */
    #else
    {
        dWearConsEquivSLmp = SLmpCtl_dConsEquiv;
    }
    #endif

    /* Check if new wear and consumption equivalent index information is available */
    if(bEquivAvlWearCons != SLmpCtl_bEquivAvl)
    {
        /* return the calculated soot index value */
        dWearConsEquiv = Frm_PhyConvINT2CAN(dWearConsEquivSLmp,
                                            Frm_0x01_cs32,
                                            Frm_0x00_cs32,
                                            FAC_WEARSOTIDX_RES_REV,
                                            FAC_WEARSOTIDX_RES_REV);

        /* Limit the wear and consumption equivalent index between 0 and FFFE */
        dWearConsEquiv = SrvB_Limit(dWearConsEquiv, Frm_0x00_cu32, Frm_0xFFFE);

    }
    /* If no new wear and consumption equivalent index information is available */
    else
    {
        dWearConsEquiv = 0;
    }

    /* oil load index information */
    return ((uint16)dWearConsEquiv);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_ShrtTAvrg_inl
 * Function description : Short Time Mean Value information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        SLmpCtl_swtEna          WIV activation status
 *                        SLmpCtl_volOilShrtTAvrg Short time mean value
 *                        Com_stTOS               Status of TOG sensor
 *
 * Return value         : Name                    Description
 *                        dOilShrtTAvrg           Short Time Mean Value information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_ShrtTAvrg_inl(void)
{
    uint16 dOilShrtTAvrg;

    if (DSM_GetDscPermission(FId_ComOilShrtTAvrgErr) != FALSE)
    {
        /* Check for WIV selection and TOS frame Error */
        if ((SLmpCtl_swtEna == TRUE) &&
            ( DSM_GetDscPermission(FId_ComTOSErr) != FALSE))
        {
            /* Check is TOG sensor error is present */
            if (SrvB_GetBit(Com_stTOS, COM_STTOS_TOGSENSERR_BP) == FALSE  )
            {
                /* return the calculated Short Time Mean Value */
                dOilShrtTAvrg = (uint16)Frm_PhyConvINT2CAN(SLmpCtl_volOilShrtTAvrg,
                                                           Com_ConvVolOilTAvrg.rSlp_C,
                                                           Com_ConvVolOilTAvrg.volOfs_C,
                                                           FACT1_RES_REV,
                                                           VOL_FILGLVL_RES_REV);

                /* Limit the wear index between 1 and FE */
                dOilShrtTAvrg = SrvB_Limit(dOilShrtTAvrg, Frm_0x01, Frm_0xFE);

            }
            else
            {
                /* return error pattern in case TOG sensor error is present */
                dOilShrtTAvrg = (uint16)Frm_0xFF;
            }
        }
        /* If WIV is not selected or TOS frame error is present */
        else
        {
            dOilShrtTAvrg = 0;
        }
    }
    else
    {
       dOilShrtTAvrg = (uint16)Frm_0x00_cu32;
    }

    /* Short Time Mean Value information */
    return ((uint8)dOilShrtTAvrg);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OilLvlCnt_inl
 * Function description : Oil Level Counter information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        SLmpCtl_bOilLvlCntAvl   Availability status for STMV/oil count info
 *
 * Return value         : Name                    Description
 *                        dOilLvlCnt              Oil Level Counter information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_OilLvlCnt_inl(void)
{
    uint8 dOilLvlCnt;

    /* Check if TOG sensor error is present or a new dCAN and zCAN available */
    if((bOilLvlCntAvl != SLmpCtl_bOilLvlCntAvl) &&
       (SrvB_GetBit(Com_stTOS, COM_STTOS_TOGSENSERR_BP) == FALSE))
    {
        dOilLvlCnt    = SLmpCtl_dOilLvlCnt;
    }
    else
    {
        /* return 0 in case no new dCAN and zCAN available or in case of TOS sensor error */
        dOilLvlCnt = 0;
    }
    /* Oil Level Counter information */
    return (dOilLvlCnt);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_TOSSensWrn_inl
 * Function description : TOS Sensor warning information is returned from this function.
 *                        Inline function provides the information if at least one not plausible
 *                        value was received by the engine ECU within the last 4 seconds.
 *                        If bTOSSensWrn was set to TRUE since the last transmission of the ENGFLX
 *                        CAN frame Com_stTOSSensWrn will be overwritten with bTOSSensWrn every 100ms
 *                        till the ENGFLX is transmitted the next time.
 *
 *
 * Input messages       : Name                    Description
 *                        Com_stTOSSensWrn        sensor warning bit
 *
 * Return value         : Name                    Description
 *                        stTOSSensErr            TOS Sensor warning information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline void EngECU_SrvIntrvExtn_TOSSensWrn_inl(void)
{
    /* if no sensor warning was detected within the last 4 seconds */
    if (bTOSSensWrn == FALSE)
    {
        /* check if function identifier is inhibited by any DFC needed to build this signal */
        if (DSM_GetDscPermission(FId_ComTOSSensErr) == FALSE)
        {
            /* set interface to TRUE */
            Com_stTOSSensWrn = TRUE;

            /* static is set to true to freeze the information till the next transmission of the */
            /* ENGFLX frame */
            bTOSSensWrn = TRUE;
        }
        else
        {
            /* set interface to FALSE due to no detected error */
            Com_stTOSSensWrn = FALSE;
        }
    }
    else
    {
        /* update interface with the static due to the reason that the interface will be set to FALSE */
        /* by the Frm module to support the signal multiplexing in the CAN frame ENGFLX */
        Com_stTOSSensWrn = bTOSSensWrn;
    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_AvrgOilLvl_inl
 * Function description : Number of oil level mean value information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_dAvrgOilLvl_C       Number of oil level mean value
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_SrvIntrvExtn_AvrgOilLvl_inl(void)
{
    /* Number of oil level mean value information */
    return (Com_dAvrgOilLvl_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OilOfsMax_inl
 * Function description : Oil level maximum offset information is returned from this function.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_volOilOfsMax_C      Oil level maximum offset information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_OilOfsMax_inl(void)
{
    /* Oil level maximum offset information */
    return (Com_volOilOfsMax_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OvrFlwHys_inl
 * Function description : Oil overflow threshold hysteresis information is returned.
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_volOilOvrFlwHys_C   Oil overflow threshold hysteresis information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_OvrFlwHys_inl(void)
{
    /* Oil overflow threshold hysteresis information */
    return (Com_volOilOvrFlwHys_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_ThresOfs_inl
 * Function description : Oil Warning Threshold Offset information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        Com_volOilWarnThresOfs_C   Oil Warning Threshold Offset information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_ThresOfs_inl(void)
{
    /* Oil Warning Threshold Offset information */
    return (Com_volOilWarnThresOfs_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_ThresTolc_inl
 * Function description : Oil Warning Threshold Tolerance information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        Com_volOilWarnThresTolc_C  Oil Warning Threshold Tolerance information
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_ThresTolc_inl(void)
{
    /* Oil Warning Threshold Tolerance information */
    return (Com_volOilWarnThresTolc_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_lIntrvMin_inl
 * Function description : Interval Wmin information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        lSrvIntrvMin               Interval Wmin information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_lIntrvMin_inl(void)
{
    /* Interval Wmin information */
    return (lSrvIntrvMin);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OvrFlwDet_inl
 * Function description : Overflow detection active information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        Com_stOilOvrFlwDet_C       Overflow detection active information
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline bool EngECU_SrvIntrvExtn_OvrFlwDet_inl(void)
{
    /* Overflow detection active information */
    return (Com_stOilOvrFlwDet_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_lIntrvMax_inl
 * Function description : Interval Wmax information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        lSrvIntrvMax               Interval Wmax information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_lIntrvMax_inl(void)
{
    /* Interval Wmax information */
    return (lSrvIntrvMax);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_OilLvlMax_inl
 * Function description : Threshold for maximum oil level information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        Com_volOilLvlMax_C         Threshold for maximum oil level information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline sint16 EngECU_SrvIntrvExtn_OilLvlMax_inl(void)
{
    /* Threshold for maximum oil level information */
    return (Com_volOilLvlMax_C);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_LvlDiff_inl
 * Function description : Number of Averaging information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        dMinOilLvlDiff             Number of Averaging information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_LvlDiff_inl(void)
{
    uint16 dMinOilLvlDiff;

    /* CAN conversion for number of averaging information */
    dMinOilLvlDiff = (uint16)Frm_PhyConvINT2CAN(Com_dMinOilLvlDiff_C,
                                                Frm_0x01_cs32,
                                                Frm_0x00_cs32,
                                                FACTOR_ONE,
                                                FACT6_RES_REV);

    /* Limit the Averaging information within 1 and F */
    dMinOilLvlDiff = SrvB_Limit(dMinOilLvlDiff, Frm_0x01, Frm_0x0F);

    /* Number of Averaging information */
    return ((uint8)dMinOilLvlDiff);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_tiIntrvMin_inl
 * Function description : Minimum Time Interval before Service information is returned.
 *
 *
 * Input messages       : Name                      Description
 *                        None                      None
 *
 * Return value         : Name                      Description
 *                        tiSrvIntrvMin             Minimum Time Interval before Service information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_tiIntrvMin_inl(void)
{
    /* Minimum Time Interval before Service information */
    return (tiSrvIntrvMin);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_tiIntrvMax_inl
 * Function description : Maximum Time Interval before Service information is returned.
 *
 *
 * Input messages       : Name                      Description
 *                        None                      None
 *
 * Return value         : Name                      Description
 *                        tiSrvIntrvMax             Maximum Time Interval before Service information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_tiIntrvMax_inl(void)
{
    /* Maximum Time Interval before Service information */
    return (tiSrvIntrvMax);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_SrvIntrvExtn_EvalMin_inl
 * Function description : Averaged Distance information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        dOilEvalMin             Averaged Distance information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_SrvIntrvExtn_EvalMin_inl(void)
{
    uint16 dOilEvalMin;

    /* CAN conversion for Averaged Distance information */
    dOilEvalMin = (uint16)Frm_PhyConvINT2CAN(Com_lOilEvalMin_C,
                                             Frm_0x01_cs32,
                                             Frm_0x00_cs32,
                                             DST_RES_DIR,
                                             DST_RES_DIR);

    /* Limit the Averaged Distance information within 1 and F */
    dOilEvalMin = SrvB_Limit(dOilEvalMin, Frm_0x01, Frm_0x0F);

    /* Number of Averaged Distance */
    return ((uint8)dOilEvalMin);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_SrvIntrvExtn_SyncOilLvlCntAvl
 *
 * Availability status for STMV or oil count information is stored inorder to avoid sending of same
 * values. This function is called from the callback function FrmAppl_Std_Engflx_dMsgCntCallback.
 *
 *
 * Input messages       : Name                       Description
 *                        SLmpCtl_bOilLvlCntAvl      Availability status for STMV/oil count info
 *
 * Return value         : Name                       Description
 *                        None                       None
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_SyncOilLvlCntAvl(void)
{
    /* Update the static variable in order to avoid sending of same values */
    bOilLvlCntAvl = SLmpCtl_bOilLvlCntAvl;
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_SrvIntrvExtn_SyncEquivAvlWearCons
 *
 * Availability status for Wear Equivalent is stored inorder to avoid sending of same values.
 * This function is called from the callback function FrmAppl_Std_Engflx_dMsgCntCallback.
 *
 *
 * Input messages       : Name                       Description
 *                        SLmpCtl_bEquivAvl          Availability status for soot/wear Equivalent
 *
 * Return value         : Name                       Description
 *                        None                       None
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_SyncEquivAvlWearCons(void)
{
    /* Update the static variable inorder to avoid sending of same values */
    bEquivAvlWearCons = SLmpCtl_bEquivAvl;
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_SrvIntrvExtn_SyncEquivAvlSot
 *
 * Availability status for Soot Equivalent is stored inorder to avoid sending of same values.
 * This function is called from the callback function FrmAppl_Std_Engflx_dMsgCntCallback.
 *
 *
 * Input messages       : Name                       Description
 *                        SLmpCtl_bEquivAvl          Availability status for soot/wear Equivalent
 *
 * Return value         : Name                       Description
 *                        None                       None
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_SyncEquivAvlSot(void)
{
    /* Update the static variable inorder to avoid sending of same values */
    bEquivAvlSot = SLmpCtl_bEquivAvl;
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_SrvIntrvExtn_SyncTOSSensWrn
 *
 * Sending status of Com_stTOSSensWrn.
 * This function is called from the callback function FrmAppl_Std_Engflx_dMsgCntCallback.
 *
 *
 * Input messages       : Name                       Description
 *
 * Return value         : Name                       Description
 *                        None                       None
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_SrvIntrvExtn_SyncTOSSensWrn(void)
{
    /* Update the static variable in order to avoid sending of same values */
    bTOSSensWrn = 0;
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
