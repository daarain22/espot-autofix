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

#ifndef DELIB_ELECACTRVDMONLIB_H
#define DELIB_ELECACTRVDMONLIB_H

/*Definitions for digital status line state bit positions*/
#define ACTR_STATUSLINE_READING_FIRST_VALUE         0x00
#define ACTR_STATUSLINE_WAITING_FOR_DEBOUNCE_TIMER  0x01
#define ACTR_STATUSLINE_WAITING_FOR_HIGH            0x02
#define ACTR_STATUSLINE_WAIT_FOR_END_OF_HIGH        0x03
#define ACTR_STATUSLINE_DEFECT                      0x04
#define ACTR_STATUSLINE_ACTUATOR_OK                 0x05
#define ACTR_STATUSLINE_ACTUATOR_DEFECT             0x06
#define ACTR_STATUSLINE_GOVDVT_DEFECT               0x07

#if (COL_ELECACTR_FEAT == 1)
  void ActrLib_VDMon( ActrLib_VDMON_msg                  *msg,
                    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                      DELib_ElecActr_MSErrCal_t           const *MSErrCal,
                    #endif
                      DELib_ElecActr_Cal_t         const *cal,
                      uint32                              swtConf_C,
                      uint32                    swtConf2_C,
                      ActrLib_VDMON_mp                   *mp,
                      ActrLib_VDMON_stat                 *stat,
                      DevLib_PWMOutPar_t           const *pwmout,
                    #if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
                      DELib_TempModelEEP_t               *TempModelEEP,
                    #endif
                      sint32 Dt);

#if (COL_ACTRTEMPMODELAVL_FEAT == 1)
void ActrLib_TempModel_Init( ActrLib_VDMON_msg *msg,
        const DELib_TempModelEEP_t *TempModelEEP,
        ActrLib_VDMON_stat *stat
);
#endif//COL_ACTRTEMPMODELAVL_FEAT == 1

#endif
#endif //DELIB_ELECACTRVDMONLIB_H
