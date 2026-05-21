/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 ***************************************************************************************************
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
 * $FDEF______:$
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef DELIB_ELECACTRVDPOSNGOVRINPLIB_H
#define DELIB_ELECACTRVDPOSNGOVRINPLIB_H

#if (COL_ELECACTR_FEAT == 1)

  void ActrLib_VDPosGov2(ActrLib_VDPOSGOV_msg            *msg,
                        ActrLib_VDPOSGOV2_msg           *msg2,
                        #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                        DELib_ElecActr_MSErrCal_t const *MSErrCal,
                        #endif
                        DELib_ElecActr_Cal_t      const *cal,
                        ActrLib_VDPOSGOV_mp             *mp,
                        ActrLib_VDPOSGOV_stat           *stat,
                        DevLib_TransStagePar      const *TransStage,
                        SrvX_RampParam_t          const *RmpSlp,
                        DevLib_PWMOutPar_t        const *pwmout,
                        uint32                           swtConf_C,
                        uint32                           swtConf2_C,
                        DELib_Eep_t                     *DELibEEP,
                        sint32                           Dt);



#endif













#endif //DELIB_ELECACTRVDPOSGOVRINPLIB_H
